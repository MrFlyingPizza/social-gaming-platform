#include <algorithm>

#include "Parser/RuleParser.h"
#include "Utils/AttributeKeys.h"
namespace parser {

RuleParser::RuleParser(const Parse& owner, const ts::Node& ruleNode, Rule& outRule) noexcept
    : parser(owner), node(ruleNode), rule(outRule) {}

// Parse a block of statements recursively
std::vector<Rule> RuleParser::parseRuleBlock(const ts::Node& blockNode, const Parse& parser) {
    std::vector<Rule> out;
    const uint32_t childCount = blockNode.getNumChildren();
    for (uint32_t i = 0; i < childCount; ++i) {
        ts::Node child = blockNode.getChild(i);
        auto type = child.getType();
        std::string raw = parser.slice(child);

        if (!child.isNamed() || type == "comment" || raw == ";" || raw.empty())
            continue;

        if (type == "statement_list" || type == "block" || type == "body") {
            auto nested = parseRuleBlock(child, parser);
            out.insert(out.end(), std::make_move_iterator(nested.begin()),
                       std::make_move_iterator(nested.end()));
            continue;
        }

        if (type == "rule") {
            if (child.getNumNamedChildren() == 1) {
                Rule r;
                RuleParser(parser, child.getNamedChild(0), r).parse();
                if (!(r.kind == "unknown" && r.exprs.empty() && r.body.empty() && r.attrs.empty()))
                    out.push_back(std::move(r));
            } else {
                Rule r;
                RuleParser(parser, child, r).parse();
                if (!(r.kind == "unknown" && r.exprs.empty() && r.body.empty() && r.attrs.empty()))
                    out.push_back(std::move(r));
            }
            continue;
        }

        Rule r;
        RuleParser(parser, child, r).parse();
        if (!(r.kind == "unknown" && r.exprs.empty() && r.body.empty() && r.attrs.empty()))
            out.push_back(std::move(r));
    }
    return out;
}

// parallel_for / for Rule Parse
void RuleParser::parseFor(bool isParallel) {
    rule.kind = isParallel ? "parallel_for" : "for";
    //  for << fresh variable >> in << expression evaluating to a list >> {
    //    << statement list >>
    //  }
    for (uint32_t i = 0; i + 1 < node.getNumChildren(); ++i) {
        if (parser.slice(node.getChild(i)) == "in") {
            if (i > 0)
                rule.attrs["var"] = parser.parseExpression(node.getChild(i - 1));
            if (i + 1 < node.getNumChildren()) {
                rule.flattenedExprList = parser.parseRuleExpression(node.getChild(i + 1));
            }
            break;
        }
    }

    if (node.getNumNamedChildren() > 0)
        rule.body = parseRuleBlock(node.getNamedChild(node.getNumNamedChildren() - 1), parser);
}

// While loop Rule Parse
void RuleParser::parseWhile() {
    rule.kind = "while";

    //   while << boolean expression >> {
    //      << statement list >>
    //   }
    if (node.getNumNamedChildren() > 0) {
        rule.flattenedExprList = parser.parseRuleExpression(node.getNamedChild(0));
    }

    // Body is the last named child
    if (node.getNumNamedChildren() > 1) {
        rule.body = parseRuleBlock(node.getNamedChild(node.getNumNamedChildren() - 1), parser);
    }
}

// InParallel Rule Parse
void RuleParser::parseInParallel() {
    rule.kind = "in_parallel";

    // in parallel {
    //     << statement list >>
    // }
    if (node.getNumNamedChildren() > 0) {
        rule.body = parseRuleBlock(node.getNamedChild(node.getNumNamedChildren() - 1), parser);
    }
}

// Timer Rule Parse
void RuleParser::parseTimer() {
    rule.kind = "timer";

    // time for << integer expression >> [ << "at most" or "exactly"] [in << named variable ] {
    //  << statement list >>
    //}
    for (uint32_t i = 0; i < node.getNumChildren(); ++i) {
        auto child = node.getChild(i);
        std::string tok = parser.slice(child);

        if (tok == "for" && i + 1 < node.getNumChildren()) {
            // Skip "for", get the next named child for duration
            for (uint32_t j = i + 1; j < node.getNumChildren(); ++j) {
                auto next = node.getChild(j);
                if (next.isNamed()) {
                    rule.attrs["duration"] = parser.parseExpression(next);
                    break;
                }
            }
        } else if (tok == "at" && i + 1 < node.getNumChildren()) {
            auto next = parser.slice(node.getChild(i + 1));
            if (next == "most") {
                rule.attrs["mode"] = Value{"at_most"};
                ++i;  // Skip past "most" since we've processed it
            }
        } else if (tok == "exactly") {
            rule.attrs["mode"] = Value{"exactly"};
        } else if (tok == "at most") {
            // Handle case where "at most" is a single token
            rule.attrs["mode"] = Value{"at_most"};
        } else if (tok == "in" && i + 1 < node.getNumChildren()) {
            // Skip "in", get the next named child for variable
            for (uint32_t j = i + 1; j < node.getNumChildren(); ++j) {
                auto next = node.getChild(j);
                if (next.isNamed()) {
                    rule.flattenedExprList = parser.parseRuleExpression(next);
                    break;
                }
            }
        }
    }

    // Body is the last named child
    if (node.getNumNamedChildren() > 0) {
        rule.body = parseRuleBlock(node.getNamedChild(node.getNumNamedChildren() - 1), parser);
    }
}

// Input (choice/text/range/vote) Rule Parse
void RuleParser::parseInput() {
    rule.kind = "input";

    // Input choice
    //   input choice to << player >> {
    //     prompt: << prompt string >>
    //     choices: << list expression >>
    //     target: << named variable in which to store the selection >>
    //     [timeout: << integer expression >>]

    // Input text
    //   input text to << player >> {
    //     prompt: << prompt string >>
    //      target: << named variable in which to store the selection >>
    //     [timeout: << integer expression >>]
    //   }

    // Input range
    //   input range to << player >> {
    //     prompt: << prompt string >>
    //     range: (<< minimum value >>, << maximum value >>)
    //     target: << named variable in which to store the selection >>
    //     [timeout: << integer expression >>]
    //   }

    // Input vote
    //   input vote to << player >> {
    //     prompt: << prompt string >>
    //     choices: << list expression >>
    //     target: << named variable in which to store the selection >>
    //     [timeout: << integer expression >>]
    //   }

    auto nodeType = node.getType();
    if (nodeType == sg::attribute_keys::InputChoice) {
        rule.attrs["input_type"] = Value{"choice"};
    } else if (nodeType == sg::attribute_keys::InputText) {
        rule.attrs["input_type"] = Value{"text"};
    } else if (nodeType == sg::attribute_keys::InputRange) {
        rule.attrs["input_type"] = Value{"range"};
    } else if (nodeType == sg::attribute_keys::InputVote) {
        rule.attrs["input_type"] = Value{"vote"};
    }

    // Parse "to" target
    for (uint32_t i = 0; i + 1 < node.getNumChildren(); ++i) {
        std::string tok = parser.slice(node.getChild(i));
        if (tok == "to") {
            rule.attrs["to"] = parser.parseExpression(node.getChild(i + 1));
            break;
        }
    }

    // Parse inline key:value pairs
    Map labeled;
    bool sawLabeled = false;
    for (uint32_t i = 0; i + 1 < node.getNumChildren(); ++i) {
        auto keyNode = node.getChild(i);
        std::string keyText = parser.slice(keyNode);
        if (!keyNode.isNamed() && !keyText.empty() && keyText.back() == ':') {
            std::string key = keyText.substr(0, keyText.size() - 1);
            auto valNode = node.getChild(i + 1);

            // Special handling for "choices" - parse as expression
            if (key == sg::attribute_keys::Choices) {
                rule.flattenedExprList = parser.parseRuleExpression(valNode);
            }

            // Store all fields as Values in attrs
            labeled[key] = parser.parseExpression(valNode);
            sawLabeled = true;
            ++i;
        }
    }

    if (sawLabeled) {
        rule.attrs["attrs"] = Value{std::move(labeled)};
    } else {
        // Fallback: parse value_map
        for (uint32_t i = 0; i < node.getNumNamedChildren(); ++i) {
            auto ch = node.getNamedChild(i);
            auto childType = ch.getType();
            if (childType == sg::attribute_keys::ValueMap ||
                childType == sg::attribute_keys::Setup || childType == sg::attribute_keys::Block ||
                childType == sg::attribute_keys::Body) {
                auto valueMap = parser.parseValueMap(ch);

                // Check if choices exists and parse it as expression
                auto choicesIt = valueMap.find(sg::attribute_keys::Choices);
                if (choicesIt != valueMap.end()) {
                    // Find the choices node and parse it
                    for (uint32_t j = 0; j < ch.getNumChildren(); ++j) {
                        auto child = ch.getChild(j);
                        if (parser.slice(child).find(sg::attribute_keys::Choices) !=
                                std::string::npos &&
                            j + 1 < ch.getNumChildren()) {
                            rule.flattenedExprList = parser.parseRuleExpression(ch.getChild(j + 1));
                            break;
                        }
                    }
                }

                rule.attrs["attrs"] = Value{std::move(valueMap)};
                break;
            }
        }
    }
}

// Helper: Collect top-level expression-like children
void RuleParser::parseChildrenExpressions(const ts::Node& node) {
    const int numChildren = static_cast<int>(node.getNumChildren());
    for (int i = 0; i < numChildren; ++i) {
        auto child = node.getChild(i);
        auto raw = parser.slice(child);

        if (child.getType() == "player_set") {
            if (child.getNumNamedChildren() > 0)
                rule.exprs.push_back(std::move(parser.parseExpression(child.getNamedChild(0))));
            else
                rule.exprs.push_back(std::move(Value{parser.slice(child)}));
            continue;
        }

        if (child.isNamed() &&
            (child.getType() == "expression" || child.getType() == "qualified_identifier" ||
             child.getType() == "list_literal" || child.getType() == "identifier" ||
             child.getType() == "binary_expression" || child.getType() == "unary_expression" ||
             child.getType() == "call_expression" || child.getType() == "quoted_string")) {
            rule.exprs.push_back(std::move(parser.parseExpression(child)));
            continue;
        }

        if (child.getNumChildren() > 0)
            parseChildrenExpressions(child);
    }
}

// Verbs (message, discard, extend, etc.) Rule Parse
bool RuleParser::parseVerb() {
    // message << player list >> << string expression >>;
    // scores << list of keys >>;
    // extend << named list >> with << list expression >> ;
    // reverse << named list >> ;
    // shuffle << named list >> ;
    // sort << named list >> [by << key>>];
    // discard << integer expression >> from << named list >>;
    static const char* verbs[] = {"message", "discard", "extend", "shuffle",
                                  "reverse", "scores",  "sort"};

    std::string rawLower = rule.raw;
    std::transform(rawLower.begin(), rawLower.end(), rawLower.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    for (auto v : verbs) {
        if (node.getType() == v || rawLower.find(v) == 0) {
            rule.kind = v;
            rule.flattenedExprList = parser.parseRuleExpression(node);
            return true;
        }
        if (node.getNumNamedChildren() > 0) {
            auto firstNamed = node.getNamedChild(0);
            if (firstNamed.getType() == v) {
                rule.kind = v;
                rule.flattenedExprList = parser.parseRuleExpression(firstNamed);
                return true;
            }
        }
    }
    return false;
}

// Deal Rule Parse (special handling for structured syntax)
void RuleParser::parseDeal() {
    rule.kind = "deal";

    // deal << integer >> to << player list >> from << list >>
    for (uint32_t i = 0; i < node.getNumChildren(); ++i) {
        auto child = node.getChild(i);
        std::string tok = parser.slice(child);

        if (tok == "deal" && i + 1 < node.getNumChildren()) {
            // Amount to deal
            rule.attrs["amount"] = parser.parseExpression(node.getChild(i + 1));
        } else if (tok == "to" && i + 1 < node.getNumChildren()) {
            // Player list
            rule.attrs["players"] = parser.parseExpression(node.getChild(i + 1));
        } else if (tok == "from" && i + 1 < node.getNumChildren()) {
            // Source list
            rule.attrs["source"] = parser.parseExpression(node.getChild(i + 1));
        }
    }
}

// Match / Case Rule Parse
void RuleParser::parseMatch() {
    rule.kind = "match";

    //  match << expression >> {
    //    << expression candidate 1 >> => { << statement list >> }
    //    << expression candidate 2 >> => { << statement list >> }
    //    ...
    //  }
    if (node.getNumNamedChildren() > 0) {
        // gets outer boolean for match, (match true or match << expression >>)
        rule.flattenedExprList = parser.parseRuleExpression(node.getNamedChild(0));
    }

    for (uint32_t i = 1; i < node.getNumNamedChildren(); ++i) {
        auto caseNode = node.getNamedChild(i);
        auto caseType = caseNode.getType();
        if (caseType != "match_entry" && caseType != "case_entry")
            continue;
        int arrowPos = -1;
        int numChildren = static_cast<int>(caseNode.getNumChildren());
        for (int k = 0; k < numChildren; ++k) {
            if (parser.slice(caseNode.getChild(k)) == "=>") {
                arrowPos = k;
                break;
            }
        }
        if (arrowPos == -1)
            continue;

        Rule caseRule;
        caseRule.kind = "case";
        caseRule.raw = parser.slice(caseNode);
        bool foundPattern = false;
        for (int k = 0; k < arrowPos; ++k) {
            auto child = caseNode.getChild(k);
            if (child.isNamed()) {
                foundPattern = true;
                break;
            }
        }

        if (!foundPattern) {
            auto arrowRange = caseNode.getChild(arrowPos).getByteRange();
            auto caseRange = caseNode.getByteRange();
            std::string patternText =
                parser.source.substr(caseRange.start, arrowRange.start - caseRange.start);
            patternText.erase(0, patternText.find_first_not_of(" \t\n\r"));
            patternText.erase(patternText.find_last_not_of(" \t\n\r") + 1);
            caseRule.attrs["pattern"] = Value{patternText};
        }

        int bodyIdx = arrowPos + 1;
        while (bodyIdx < numChildren && parser.slice(caseNode.getChild(bodyIdx)) == ";")
            ++bodyIdx;

        if (bodyIdx < numChildren) {
            auto bodyNode = caseNode.getChild(bodyIdx);
            if (bodyNode.getNumNamedChildren() > 0 &&
                (bodyNode.getType() == "block" || bodyNode.getType() == "statement_list" ||
                 bodyNode.getType() == "body"))
                caseRule.body = parseRuleBlock(bodyNode, parser);
            else {
                Rule r;
                RuleParser(parser, bodyNode, r).parse();
                caseRule.body.push_back(std::move(r));
                // Just in case ? so far in rps it does nothing
                r.flattenedExprList = parser.parseRuleExpression(bodyNode.getNamedChild(0));
            }
        }
        // Gets the bool literal for the case (true => or expression candidate x)
        caseRule.flattenedExprList = parser.parseRuleExpression(caseNode.getNamedChild(0));
        rule.body.push_back(std::move(caseRule));
    }
}

// Assignment (<-) Rule Parse
void RuleParser::parseAssignment() {
    rule.flattenedExprList = parser.parseRuleExpression(node);
    rule.kind = "assign";
    // x <- y
    for (uint32_t i = 0; i + 1 < node.getNumChildren(); ++i) {
        std::string token = parser.slice(node.getChild(i));
        if (token == "<-" || token == "stores to") {
            if (i > 0)
                rule.attrs["left"] = parser.parseExpression(node.getChild(i - 1));
            if (i + 1 < node.getNumChildren())
                rule.attrs["right"] = parser.parseExpression(node.getChild(i + 1));
            break;
        }
    }
}

void RuleParser::parse() {
    rule.raw = parser.slice(node);
    std::string rawLower = rule.raw;
    std::transform(rawLower.begin(), rawLower.end(), rawLower.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    // Control Structures
    if (node.getType() == "parallel_for" || rawLower.find("parallel for") == 0) {
        parseFor(true);
        return;
    }

    if (node.getType() == "for" || rawLower.find("for ") == 0) {
        parseFor(false);
        return;
    }

    if (node.getType() == "while" || rawLower.find("while ") == 0) {
        parseWhile();
        return;
    }

    if (node.getType() == "in_parallel" || rawLower.find("in parallel") == 0) {
        parseInParallel();
        return;
    }

    if (node.getType() == "match" || rawLower.find("match ") == 0) {
        parseMatch();
        return;
    }

    // Timing
    if (node.getType() == "timer" || rawLower.find("time for") == 0) {
        parseTimer();
        return;
    }

    // Input
    if (rawLower.find("input ") == 0 || node.getType() == "input_choice" ||
        node.getType() == "input_text" || node.getType() == "input_vote" ||
        node.getType() == "input_range") {
        parseInput();
        return;
    }

    if (node.getType() == "deal" || rawLower.find("deal ") == 0) {
        parseDeal();
        return;
    }

    // General verbs (message, discard, extend, shuffle, reverse, scores)
    if (parseVerb()) {
        return;
    }

    // Assignment
    for (uint32_t i = 0; i + 1 < node.getNumChildren(); ++i) {
        std::string token = parser.slice(node.getChild(i));
        if (token == "<-" || token == "=" || token == "stores" || token == ":=") {
            parseAssignment();
            return;
        }
    }

    rule.kind = "unknown";
}

void Parse::parseRules(const ts::Node& node) {
    spec.rules = RuleParser::parseRuleBlock(node, *this);
}

}  // namespace parser