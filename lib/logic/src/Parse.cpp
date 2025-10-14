// lib/logic/src/Parse.cpp
#include "Parse.h"

#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>

namespace sg {

static std::string slice(const std::string& src, const ts::Node& n) {
    // Wrapper typically provides a byte-range accessor
    auto range = n.getByteRange();  // { start, end }
    return src.substr(range.start, range.end - range.start);
}

static std::string unquote(const std::string& s) {
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        return s.substr(1, s.size() - 2);
    }
    return s;
}

// Forward decls
static Value parseExpression(const ts::Node& n, const std::string& src);
static Map parseValueMap(const ts::Node& n, const std::string& src);
static List parseList(const ts::Node& n, const std::string& src);

static Value parseExpression(const ts::Node& n, const std::string& src) {
    ts::Node node = n;
    while (node.getType() == "expression" && node.getNumChildren() == 1) {
        node = node.getChild(0);
    }

    const std::string_view type(node.getType());

    if (type == "quoted_string") {
        std::string out;
        for (uint32_t i = 0; i < node.getNumNamedChildren(); ++i) {
            auto ch = node.getNamedChild(i);
            if (ch.getType() == "string_text") {
                out += slice(src, ch);
            } else if (ch.getType() == "string_interpolation") {
                // Keep interpolation raw for now (evaluate later if you want)
                out += slice(src, ch);
            }
        }
    if (out.empty())
            out = unquote(slice(src, node));
        return Value{std::move(out)};
    }

    if (type == "integer" || type == "number") {
        const std::string num = slice(src, node);
        if (num.find_first_of(".eE") != std::string::npos) {
            return Value{std::stod(num)};
        } else {
            return Value{static_cast<int64_t>(std::stoll(num))};
        }
    }

    if (type == "boolean") {
        const std::string b = slice(src, node);
        return Value{b.find("true") != std::string::npos};
    }

    if (type == "list_literal") {
        return Value{parseList(node, src)};
    }

    if (type == "value_map") {
        return Value{parseValueMap(node, src)};
    }

    if (type == "identifier") {
        return Value{slice(src, node)};
    }

    if (node.getNumNamedChildren() == 1) {
        return parseExpression(node.getNamedChild(0), src);
    }

    return Value{slice(src, node)};
}

static List parseList(const ts::Node& n, const std::string& src) {
    List out;
    for (uint32_t i = 0; i < n.getNumNamedChildren(); ++i) {
        auto ch = n.getNamedChild(i);
        if (ch.getType() == "expression_list") {
            for (uint32_t j = 0; j < ch.getNumNamedChildren(); ++j) {
                auto e = ch.getNamedChild(j);
                out.push_back(parseExpression(e, src));
            }
        }
    }
    return out;
}

static Map parseValueMap(const ts::Node& n, const std::string& src) {
    Map out;
    for (uint32_t i = 0; i < n.getNumNamedChildren(); ++i) {
        auto ch = n.getNamedChild(i);
        if (ch.getType() == "map_entry") {
            std::string key;
            Value value;
            for (uint32_t k = 0; k < ch.getNumNamedChildren(); ++k) {
                auto part = ch.getNamedChild(k);
                if (part.getType() == "identifier") {
                    key = slice(src, part);
                } else if (part.getType() == "expression") {
                    value = parseExpression(part, src);
                }
            }
            if (!key.empty())
                out.emplace(std::move(key), std::move(value));
        }
    }
    return out;
}

// Forward decl for recursive parsing
static Rule parseRuleNode(const ts::Node &node, const std::string &src);

// Helper: Collect top-level expression-like children
static void collect_expr_like_children(const ts::Node& node, Rule& r,
                                       const std::string& source, int depth = 0) {
    const int numChildren = static_cast<int>(node.getNumChildren());
    for (int i = 0; i < numChildren; ++i) {
        auto child = node.getChild(i);
        auto raw = slice(source, child);

        if (child.getType() == "player_set") {
            if (child.getNumNamedChildren() > 0)
                r.exprs.push_back(parseExpression(child.getNamedChild(0), source));
            else
                r.exprs.push_back(Value{ slice(source, child) });
            continue;
        }

        if (child.isNamed() &&
            (child.getType() == "expression" ||
             child.getType() == "qualified_identifier" ||
             child.getType() == "list_literal" ||
             child.getType() == "identifier" ||
             child.getType() == "binary_expression" ||
             child.getType() == "unary_expression" ||
             child.getType() == "call_expression" ||
             child.getType() == "quoted_string")) {
            r.exprs.push_back(parseExpression(child, source));
            continue;
        }

        if (child.getNumChildren() > 0)
            collect_expr_like_children(child, r, source, depth + 1);
    }
}

// Parse a block of statements recursively
static std::vector<Rule> parseRuleBlock(const ts::Node &blockNode, const std::string &src) {
    std::vector<Rule> out;
    const uint32_t childCount = blockNode.getNumChildren();
    for (uint32_t i = 0; i < childCount; ++i) {
        ts::Node child = blockNode.getChild(i);
        auto type = child.getType();
        std::string raw = slice(src, child);

        if (!child.isNamed() || type == "comment" || raw == ";" || raw.empty())
            continue;

        if (type == "statement_list" || type == "block" || type == "body") {
            auto nested = parseRuleBlock(child, src);
            out.insert(out.end(), nested.begin(), nested.end());
            continue;
        }

        if (type == "rule") {
            if (child.getNumNamedChildren() == 1) {
                Rule r = parseRuleNode(child.getNamedChild(0), src);
                if (!(r.kind == "unknown" && r.exprs.empty() && r.body.empty() && r.attrs.empty()))
                    out.push_back(std::move(r));
            } else {
                Rule r = parseRuleNode(child, src);
                if (!(r.kind == "unknown" && r.exprs.empty() && r.body.empty() && r.attrs.empty()))
                    out.push_back(std::move(r));
            }
            continue;
        }

        Rule r = parseRuleNode(child, src);
        if (!(r.kind == "unknown" && r.exprs.empty() && r.body.empty() && r.attrs.empty()))
            out.push_back(std::move(r));
    }
    return out;
}

// Parse a single statement node into a Rule
static Rule parseRuleNode(const ts::Node &node, const std::string &src) {
    Rule r;
    r.raw = slice(src, node);
    r.kind = node.getType();
    std::string rawLower = r.raw;
    std::transform(rawLower.begin(), rawLower.end(), rawLower.begin(),
                   [](unsigned char c){ return std::tolower(c); });

    // ---------------------------- 1) parallel_for ----------------------------
    if (node.getType() == "parallel_for" || rawLower.find("parallel for") == 0) {
        r.kind = "parallel_for";
        for (uint32_t i = 0; i + 1 < node.getNumChildren(); ++i)
            if (slice(src, node.getChild(i)) == "in") {
                if (i > 0) r.attrs["var"] = parseExpression(node.getChild(i - 1), src);
                if (i + 1 < node.getNumChildren()) r.attrs["iterable"] = parseExpression(node.getChild(i + 1), src);
                break;
            }
        if (node.getNumNamedChildren() > 0)
            r.body = parseRuleBlock(node.getNamedChild(node.getNumNamedChildren() - 1), src);
        return r;
    }

    // ---------------------------- 2) for ----------------------------
    if (node.getType() == "for" || rawLower.find("for ") == 0) {
        r.kind = "for";
        for (uint32_t i = 0; i + 1 < node.getNumChildren(); ++i)
            if (slice(src, node.getChild(i)) == "in") {
                if (i > 0) r.attrs["var"] = parseExpression(node.getChild(i - 1), src);
                if (i + 1 < node.getNumChildren()) r.attrs["iterable"] = parseExpression(node.getChild(i + 1), src);
                break;
            }
        if (node.getNumNamedChildren() > 0)
            r.body = parseRuleBlock(node.getNamedChild(node.getNumNamedChildren() - 1), src);
        return r;
    }

    // ---------------------------- 3) input (choice/text/range/vote) ----------------------------
    if (rawLower.find("input ") == 0 ||
        node.getType() == "input_choice" || node.getType() == "input_text" ||
        node.getType() == "input_vote"   || node.getType() == "input_range") {

        r.kind = "input";
        for (uint32_t i = 0; i < node.getNumChildren(); ++i) {
            auto ch = node.getChild(i);
            std::string tok = slice(src, ch);
            if (tok == "input") {
                if (i + 1 < node.getNumChildren()) {
                    auto maybe = node.getChild(i + 1);
                    if (maybe.isNamed() && maybe.getType() == "identifier")
                        r.attrs["var"] = parseExpression(maybe, src);
                }
            } else if (tok == "to" && i + 1 < node.getNumChildren()) {
                r.attrs["to"] = parseExpression(node.getChild(i + 1), src);
            }
        }

        Map labeled;
        bool sawLabeled = false;
        for (uint32_t i = 0; i + 1 < node.getNumChildren(); ++i) {
            auto keyNode = node.getChild(i);
            auto keyType = keyNode.getType();
            std::string keyText = slice(src, keyNode);
            if (!keyNode.isNamed() && !keyType.empty() && keyText.size() && keyText.back() == ':') {
                std::string key = keyText;
                if (!key.empty() && key.back() == ':') key.pop_back();
                auto valNode = node.getChild(i + 1);
                labeled[key] = parseExpression(valNode, src);
                sawLabeled = true;
                ++i;
            }
        }
        if (sawLabeled) {
            r.attrs["attrs"] = Value{ std::move(labeled) };
        } else {
            for (uint32_t i = 0; i < node.getNumNamedChildren(); ++i) {
                auto ch = node.getNamedChild(i);
                if (ch.getType() == "value_map" || ch.getType() == "setup" || ch.getType() == "block") {
                    r.attrs["attrs"] = Value{ parseValueMap(ch, src) };
                    break;
                }
            }
        }
        return r;
    }

    // ---------------------------- 4) verbs ----------------------------
    {
        static const char* verbs[] = {"message","discard","extend","shuffle","sort","deal","reverse","scores"};
        for (auto v : verbs) {
            if (node.getType() == v || rawLower.find(v) == 0) {
                r.kind = v;
                collect_expr_like_children(node, r, src);
                return r;
            }
            if (node.getNumNamedChildren() > 0) {
                auto firstNamed = node.getNamedChild(0);
                if (firstNamed.getType() == v) {
                    r.kind = v;
                    collect_expr_like_children(firstNamed, r, src);
                    return r;
                }
            }
        }
    }

	// ---------------------------- 5) match----------------------------
	if (node.getType() == "match" || rawLower.find("match ") == 0) {
    	r.kind = "match";

    	if (node.getNumNamedChildren() > 0) {
        	auto tgt = node.getNamedChild(0);
        	r.attrs["target"] = Value{ slice(src, tgt) };
    	}

    	for (uint32_t i = 1; i < node.getNumNamedChildren(); ++i) {
        	auto caseNode = node.getNamedChild(i);
        	auto caseType = caseNode.getType();

        	if (caseType != "match_entry" && caseType != "case_entry") {
            	continue;
        	}

        	int arrowPos = -1;
        	int numChildren = static_cast<int>(caseNode.getNumChildren());
        	for (int k = 0; k < numChildren; ++k) {
            	if (slice(src, caseNode.getChild(k)) == "=>") {
                	arrowPos = k;
                	break;
            	}
        	}

        	if (arrowPos == -1) continue;

        	Rule caseRule;
        	caseRule.kind = "case";
        	caseRule.raw = slice(src, caseNode);

        	bool foundPattern = false;
        	for (int k = 0; k < arrowPos; ++k) {
            	auto child = caseNode.getChild(k);
            	if (child.isNamed()) {
                	caseRule.attrs["pattern"] = parseExpression(child, src);
                	foundPattern = true;
                	break;
            	}
        	}

        	if (!foundPattern) {
            	auto arrowRange = caseNode.getChild(arrowPos).getByteRange();
            	auto caseRange = caseNode.getByteRange();
            	std::string patternText = src.substr(caseRange.start,
                                                 arrowRange.start - caseRange.start);
            	patternText.erase(0, patternText.find_first_not_of(" \t\n\r"));
            	patternText.erase(patternText.find_last_not_of(" \t\n\r") + 1);
            	caseRule.attrs["pattern"] = Value{ patternText };
        	}

        	int bodyIdx = arrowPos + 1;
        	while (bodyIdx < numChildren && slice(src, caseNode.getChild(bodyIdx)) == ";") {
            	++bodyIdx;
        	}

        	if (bodyIdx < numChildren) {
            	auto bodyNode = caseNode.getChild(bodyIdx);
            	if (bodyNode.getNumNamedChildren() > 0 &&
                	(bodyNode.getType() == "block" ||
                 	bodyNode.getType() == "statement_list" ||
                 	bodyNode.getType() == "body")) {
                	caseRule.body = parseRuleBlock(bodyNode, src);
            	} else {
                	caseRule.body.push_back(parseRuleNode(bodyNode, src));
            	}
        	}

        	r.body.push_back(std::move(caseRule));
    	}

    	return r;
	}

    // ---------------------------- 6) assignment ----------------------------
    for (uint32_t i = 0; i + 1 < node.getNumChildren(); ++i) {
        std::string token = slice(src, node.getChild(i));
        if (token == "<-" || token == "=" || token == "stores" || token == ":=") {
            r.kind = "assign";
            if (i > 0) r.attrs["left"] = parseExpression(node.getChild(i - 1), src);
            if (i + 1 < node.getNumChildren()) r.attrs["right"] = parseExpression(node.getChild(i + 1), src);
            return r;
        }
    }

    r.kind = "unknown";
    return r;
}

void parseRules(const ts::Node& node, const std::string& src, GameSpec& spec) {
    spec.rules = parseRuleBlock(node, src);
}

//To be implemented!
void parseConfig(const ts::Node& node, const std::string& src, GameSpec& spec){

}

void parseChildren(const ts::Node& type, const std::string& src, GameSpec& spec){
    for (uint32_t j = 0; j < type.getNumNamedChildren(); ++j) {
        ts::Node nm = type.getNamedChild(j);
        //variables, constants, per_player or per_audience are here
        if (nm.getType() == "value_map") {
            if (type.getType() == "constants"){
                spec.constants = parseValueMap(nm, src);
                return;
            }
            else if (type.getType() == "variables"){
                spec.variables = parseValueMap(nm, src);
                return;
            } 
            else if (type.getType() == "per_player"){
                spec.perPlayer = parseValueMap(nm, src);
                return;
            }
            else if (type.getType() == "per_audience"){
                spec.perAudience = parseValueMap(nm, src);
                return;
            }
            else{
                std::cerr << "parseChildren reached else statement it shouldn't have. (not known type for having value_map)"<< std::endl;
                std::exit(EXIT_FAILURE);
            }
        }
        //handle rules
        else if (nm.getType() == "body"){
            parseRules(nm, src, spec);
        }
        //these next four are all for config. they are name, player range, audience, and setup respectively
        else if (nm.getType() == "quoted_string"){
            parseConfig(nm, src, spec);
        }
        else if (nm.getType() == "number_range"){
            parseConfig(nm, src, spec);
        }
        else if (nm.getType() == "boolean"){
            parseConfig(nm, src, spec);
        }
        else if (nm.getType() == "setup_rule"){
            parseConfig(nm, src, spec);
        }
        else if (nm.getType() == "comment"){
            //ignore - these are just the comments in the config file. nothing we need to parse
        }
        else {
            std::cerr << "parseChildren reached else statement it shouldn't have. (unknown type)"<< std::endl;
            std::exit(EXIT_FAILURE);
        }
    }
}

void parseGeneric(const ts::Node& root, const std::string& src, GameSpec& spec) {
    for (uint32_t i = 0; i < root.getNumNamedChildren(); ++i) {
        ts::Node ch = root.getNamedChild(i);
        if (ch.getType() != "comments") {
            parseChildren(ch, src, spec);
        }
    } 
}

GameSpec parseSpec(const std::string& source) {
    ts::Language language = tree_sitter_socialgaming();
    ts::Parser parser{language};
    ts::Tree tree = parser.parseString(source);
    ts::Node root = tree.getRootNode();

    GameSpec spec;
    //parses everything into spec, from here its broken down into various functions... parseChildren -> parseRules or parseConfig
    parseGeneric(root, source, spec);
    return spec;
}

}  // namespace sg
