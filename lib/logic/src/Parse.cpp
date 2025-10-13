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

// Helper: push a parsed expression-like child into a vector<Value>
static void collect_expr_like_children(const ts::Node &n, const std::string &src, std::vector<Value> &out) {
    for (uint32_t i = 0; i < n.getNumChildren(); ++i) {
        auto ch = n.getChild(i);
        auto t = ch.getType();
        if (t == "identifier" || t == "quoted_string" || t == "string" ||t == "list_literal" || t == "value_map" ||
            ch.getNumNamedChildren() > 0) {
            out.push_back(parseExpression(ch, src));
        }
    }
}
// Forward decl for recursive parsing
static Rule parseRuleNode(const ts::Node &node, const std::string &src);

// Parse a sequence/container node that may contain many statements and return vector<Rule>
static std::vector<Rule> parseRuleBlock(const ts::Node &blockNode, const std::string &src) {
    std::vector<Rule> out;
    for (uint32_t i = 0; i < blockNode.getNumNamedChildren(); ++i) {
        ts::Node ch = blockNode.getNamedChild(i);
        if (ch.getType() == "statement_list"  || ch.getType() == "block" || ch.getType() == "body") {
            auto inner = parseRuleBlock(ch, src);
            out.insert(out.end(), inner.begin(), inner.end());
            continue;
        }
        out.push_back(parseRuleNode(ch, src));
    }
    return out;
}
// Parses one statement node to a Rule
static Rule parseRuleNode(const ts::Node &node, const std::string &src) {
    Rule r;
    r.raw = slice(src, node);
    r.kind = node.getType();

    std::string raw = r.raw;
    std::string lower = raw;
    std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c){ return std::tolower(c); });

    // 1) For / parallel for
    if (lower.find("for ") != std::string::npos) {
        r.kind = "for";
        for (uint32_t i = 0; i < node.getNumChildren(); ++i) {
            auto ch = node.getChild(i);
            std::string token = slice(src, ch);
            if (token == "in") {
                if (i > 0 && i + 1 < node.getNumChildren()) {
                    // left (i-1) is var, right (i+1) is iterable
                    r.attrs.emplace("var", parseExpression(node.getChild(i-1), src));
                    r.attrs.emplace("iterable", parseExpression(node.getChild(i+1), src));
                }
                break;
            }
        }
        for (uint32_t i = 0; i < node.getNumNamedChildren(); ++i) {
            auto ch = node.getNamedChild(i);
            if (ch.getType() == "block" || ch.getType() == "body" || ch.getType() == "statement_list") {
                r.body = parseRuleBlock(ch, src);
                break;
            }
        }
        return r;
    }
    // 2) parallel for explicit phrase
    if (lower.find("parallel for") != std::string::npos) {
        r.kind = "parallel_for";
        // same parsing as 'for'
        for (uint32_t i = 0; i < node.getNumChildren(); ++i) {
            auto ch = node.getChild(i);
            std::string token = slice(src, ch);
            if (token == "in") {
                if (i > 0 && i + 1 < node.getNumChildren()) {
                    r.attrs.emplace("var", parseExpression(node.getChild(i-1), src));
                    r.attrs.emplace("iterable", parseExpression(node.getChild(i+1), src));
                }
                break;
            }
        }
        for (uint32_t i = 0; i < node.getNumNamedChildren(); ++i) {
            auto ch = node.getNamedChild(i);
            if (ch.getType() == "block" || ch.getType() == "body" || ch.getType() == "statement_list") {
                r.body = parseRuleBlock(ch, src);
                break;
            }
        }
        return r;
    }

    // 3) input choice / input text / input vote
    if (lower.rfind("input ", 0) == 0) {
        r.kind = "input";
        for (uint32_t i = 0; i < node.getNumChildren(); ++i) {
            auto ch = node.getChild(i);
            std::string token = slice(src, ch);
            if (token == "to" && i + 1 < node.getNumChildren()) {
                r.attrs.emplace("to", parseExpression(node.getChild(i+1), src));
            }
        }
        for (uint32_t i = 0; i < node.getNumNamedChildren(); ++i) {
            auto ch = node.getNamedChild(i);
            if (ch.getType() == "value_map" || ch.getType() == "setup" || ch.getType() == "block") {
                r.attrs.emplace("attrs", Value{ parseValueMap(ch, src) });
                break;
            }
        }
        return r;
    }

    // 4) message <players> "text"
    if (lower.rfind("message ", 0) == 0) {
        r.kind = "message";
        collect_expr_like_children(node, src, r.exprs);
        return r;
    }

    // 5) discard X from Y
    if (lower.rfind("discard ", 0) == 0) {
        r.kind = "discard";
        for (uint32_t i = 0; i < node.getNumChildren(); ++i) {
            auto ch = node.getChild(i);
            std::string token = slice(src, ch);
            if (token == "from") {
                if (i > 0) r.exprs.push_back(parseExpression(node.getChild(i-1), src));
                if (i + 1 < node.getNumChildren()) r.exprs.push_back(parseExpression(node.getChild(i+1), src));
                break;
            }
        }
        return r;
    }

    // 6) extend / shuffle / sort / deal / reverse / scores / other verbs
    {
        static const char* verbs[] = {"extend", "shuffle", "sort", "deal", "reverse", "scores"};
        for (auto v : verbs) {
            std::string vow(v);
            if (lower.rfind(vow + " ", 0) == 0) {
                r.kind = vow;
                collect_expr_like_children(node, src, r.exprs);
                return r;
            }
        }
    }

    // 7) match statements: try to detect 'match' starting token
    if (lower.rfind("match ", 0) == 0) {
        r.kind = "match";
        for (uint32_t i = 0; i < node.getNumChildren(); ++i) {
            auto ch = node.getChild(i);
            if (ch.getType() == "expression" || ch.getType() == "identifier" || ch.getType() == "quoted_string" ||
				ch.getNumNamedChildren() > 0) {
                r.attrs.emplace("target", parseExpression(ch, src));
                break;
            }
        }
        for (uint32_t i = 0; i < node.getNumNamedChildren(); ++i) {
            auto ch = node.getNamedChild(i);
            if (ch.getType() == "block" || ch.getType() == "pattern_list" || ch.getType() == "match_cases") {
                for (uint32_t j = 0; j < ch.getNumNamedChildren(); ++j) {
                    auto caseNode = ch.getNamedChild(j);
                    bool sawArrow = false;
                    Rule caseRule;
                    caseRule.kind = "case";
                    caseRule.raw = slice(src, caseNode);
                    for (uint32_t k = 0; k < caseNode.getNumChildren(); ++k) {
                        auto c = caseNode.getChild(k);
                        std::string ct = slice(src, c);
                        if (ct == "=>") {
                            sawArrow = true;
                            // left child (k-1) is pattern; right child (k+1) is body
                            if (k > 0) {
								 caseRule.attrs.emplace("pattern", parseExpression(caseNode.getChild(k-1), src));
							}

                            if (k + 1 < caseNode.getNumChildren()) {
                                auto bodyNode = caseNode.getChild(k+1);
                                if (bodyNode.getNumNamedChildren() > 0) {
                                    caseRule.body = parseRuleBlock(bodyNode, src);
                                } else {
                                    caseRule.body.push_back(parseRuleNode(bodyNode, src));
                                }
                            }
                            break;
                        }
                    }
                    if (!sawArrow) {
                        if (caseNode.getNumNamedChildren() >= 1) {
                            caseRule.attrs.emplace("pattern", parseExpression(caseNode.getNamedChild(0), src));
                            if (caseNode.getNumNamedChildren() >= 2) {
                                caseRule.body = parseRuleBlock(caseNode.getNamedChild(1), src);
                            }
                        } else {
                            caseRule.attrs.emplace("pattern", Value{ slice(src, caseNode) });
                        }
                    }
                    r.body.push_back(caseRule);
                }
                break;
            }
        }
        return r;
    }

    // 8) assignment detection: find token '<-' or '=' among children
    for (uint32_t i = 0; i < node.getNumChildren(); ++i) {
        auto ch = node.getChild(i);
        std::string token = slice(src, ch);
        if (token == "<-" || token == "=" || token == "stores" || token == ":=") {
            r.kind = "assign";
            if (i > 0) r.attrs.emplace("left", parseExpression(node.getChild(i-1), src));
            if (i + 1 < node.getNumChildren()) r.attrs.emplace("right", parseExpression(node.getChild(i+1), src));
            return r;
        }
    }

   	// 9) otherwise unknown, keep raw
    r.kind = "unknown";
    return r;
}

void parseRules(const ts::Node& node, const std::string& src, GameSpec& spec){
    std::vector<Rule> parsed = parseRuleBlock(node, src);
    spec.rules = std::move(parsed);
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
