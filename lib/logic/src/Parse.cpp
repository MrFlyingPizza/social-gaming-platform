// lib/logic/src/Parse.cpp
#include "Parse.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>

namespace sg {

std::string unquote(const std::string& s) {
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        return s.substr(1, s.size() - 2);
    }
    return s;
}

std::string Parser::slice(const ts::Node& n) const {
    // Wrapper typically provides a byte-range accessor
    auto range = n.getByteRange();  // { start, end }
    return source.substr(range.start, range.end - range.start);
}

Value Parser::parseExpression(const ts::Node& n) const {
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
                out += slice(ch);
            } else if (ch.getType() == "string_interpolation") {
                // Keep interpolation raw for now (evaluate later if you want)
                out += slice(ch);
            }
        }
        if (out.empty())
            out = unquote(slice(node));
        return Value{std::move(out)};
    }

    if (type == "integer" || type == "number") {
        const std::string num = slice(node);
        if (num.find_first_of(".eE") != std::string::npos) {
            return Value{std::stod(num)};
        } else {
            return Value{static_cast<int64_t>(std::stoll(num))};
        }
    }

    if (type == "boolean") {
        const std::string b = slice(node);
        return Value{b.find("true") != std::string::npos};
    }

    if (type == "list_literal") {
        return Value{parseList(node)};
    }

    if (type == "value_map") {
        return Value{parseValueMap(node)};
    }

    if (type == "identifier") {
        return Value{slice(node)};
    }

    if (node.getNumNamedChildren() == 1) {
        return parseExpression(node.getNamedChild(0));
    }

    return Value{slice(node)};
}

List Parser::parseList(const ts::Node& n) const {
    List out;
    for (uint32_t i = 0; i < n.getNumNamedChildren(); ++i) {
        auto ch = n.getNamedChild(i);
        if (ch.getType() == "expression_list") {
            for (uint32_t j = 0; j < ch.getNumNamedChildren(); ++j) {
                auto e = ch.getNamedChild(j);
                out.push_back(parseExpression(e));
            }
        }
    }
    return out;
}

Map Parser::parseValueMap(const ts::Node& n) const {
    Map out;
    Map subout;
    for (uint32_t i = 0; i < n.getNumNamedChildren(); ++i) { // looks at rounds, nothing deeper
        auto ch = n.getNamedChild(i);
        if (ch.getType() == "map_entry") {
            std::string key;
            Value value;
            for (uint32_t k = 0; k < ch.getNumNamedChildren(); ++k) {
                auto part = ch.getNamedChild(k);
                if (part.getType() == "identifier") {
                    key = slice(part);
                } else if (part.getType() == "expression") {
                    value = parseExpression(part);
                }
            }
            if (!key.empty())
                out.emplace(std::move(key), std::move(value));
        } else if (n.getType() == "setup_rule") {
            // The first child should be the identifier for the setup rule, e.g., "rounds"
            for (uint32_t k = 0; k < ch.getNumNamedChildren(); ++k) {
                auto part = ch.getNamedChild(k);
                std::string key;
                Value val = parseExpression(part, src);
                key = part.getType();
                //special case for number range since we need to get both numbers
                if (ch.getType() == "number_range") {
                    part = ch.getNamedChild(++k);
                    Value val2 = parseExpression(part, src);   
                    Value pairVal = Value{(std::pair{val.asInt(), val2.asInt()})};
                    out.emplace(std::move(key), std::move(pairVal));
                    break;
                }
                if (!key.empty()) {
                    out.emplace(std::move(key), std::move(val));
                }
            }
        }
    }
    return out;
}

void Parser::parseChildren(const ts::Node& type) {
    for (uint32_t j = 0; j < type.getNumNamedChildren(); ++j) {
        ts::Node nm = type.getNamedChild(j);
        // variables, constants, per_player or per_audience are here
        if (nm.getType() == "value_map") {
            if (type.getType() == "constants") {
                spec.constants = parseValueMap(nm);
                return;
            } else if (type.getType() == "variables") {
                spec.variables = parseValueMap(nm);
                return;
            } else if (type.getType() == "per_player") {
                spec.perPlayer = parseValueMap(nm);
                return;
            } else if (type.getType() == "per_audience") {
                spec.perAudience = parseValueMap(nm);
                return;
            } else {
                std::cerr << "parseChildren reached else statement it shouldn't have. (not known "
                             "type for having value_map)"
                          << std::endl;
                std::exit(EXIT_FAILURE);
            }
        }
        // handle rules
        else if (nm.getType() == "body") {
            Parser::parseRules(nm);
        }
        // these next four are all for config. they are name, player range, audience, and setup
        // respectively
        else if (nm.getType() == "quoted_string") {
            Parser::parseConfig(nm);
        } else if (nm.getType() == "number_range") {
            Parser::parseConfig(nm);
        } else if (nm.getType() == "boolean") {
            Parser::parseConfig(nm);
        } else if (nm.getType() == "setup_rule") {
            Parser::parseConfig(nm);
        } else if (nm.getType() == "comment") {
            // ignore - these are just the comments in the config file. nothing we need to parse
        } else {
            std::cerr << "parseChildren reached else statement it shouldn't have. (unknown type)"
                      << std::endl;
            std::exit(EXIT_FAILURE);
        }
    }
}

void Parser::parseRoot(const ts::Node& root) {
    for (uint32_t i = 0; i < root.getNumNamedChildren(); ++i) {
        ts::Node ch = root.getNamedChild(i);
        if (ch.getType() != "comments") {
            parseChildren(ch);
        }
    }
}

Parser::Parser(const std::string& source, GameSpec& spec) noexcept : source(source), spec(spec) {}

void Parser::parse() {
    ts::Language language = tree_sitter_socialgaming();
    ts::Parser parser{language};
    ts::Tree tree = parser.parseString(source);
    ts::Node root = tree.getRootNode();

    // parses everything into spec, from here its broken down into various functions...
    // parseChildren -> parseRules or parseConfig
    parseRoot(root);
}

}  // namespace sg
