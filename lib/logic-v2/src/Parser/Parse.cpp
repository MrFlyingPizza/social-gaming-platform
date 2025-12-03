// lib/logic-v2/src/Parser/Parse.cpp

#include "Parser/Parse.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <optional>
#include <sstream>

#include "Utils/AttributeKeys.h"
namespace parser {

std::string slurp(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

// handle both single and double quotes
std::string unquote(const std::string& s) {
    if (s.size() >= 2) {
        const char a = s.front(), b = s.back();
        if ((a == '"' && b == '"') || (a == '\'' && b == '\'')) {
            return s.substr(1, s.size() - 2);
        }
    }
    return s;
}

std::string Parse::slice(const ts::Node& n) const {
    auto range = n.getByteRange();
    if (range.end < range.start)
        return {};

    size_t start = range.start;
    size_t end = range.end;
    if (start >= source.size())
        return {};
    size_t len = end > source.size() ? source.size() - start : end - start;

    return source.substr(start, len);
}

Value Parse::parseExpression(const ts::Node& n) const {
    ts::Node node = n;

    // Flatten trivial expression wrappers
    while (true) {
        auto t = std::string_view(node.getType());
        if (t == "expression" && node.getNumChildren() == 1) {
            node = node.getChild(0);
        } else {
            break;
        }
    }

    std::string_view type = node.getType();
    if (type.empty()) {
        return Value{};  // monostate/null
    }

    if (type == "quoted_string") {
        std::string out;
        for (uint32_t i = 0; i < node.getNumNamedChildren(); ++i) {
            auto ch = node.getNamedChild(i);
            std::string_view ct = ch.getType();
            if (ct == "string_text") {
                out += slice(ch);
            } else if (ct == "string_interpolation") {
                out += slice(ch);
            }
        }
        if (out.empty())
            out = unquote(slice(node));
        return Value{std::move(out)};
    }

    if (type == "integer" || type == "number") {
        std::string num = slice(node);
        if (num.empty())
            return Value{};
        if (num.find_first_of(".eE") != std::string::npos)
            return Value{std::stod(num)};
        return Value{static_cast<int64_t>(std::stoll(num))};
    }

    if (type == "boolean") {
        std::string b = slice(node);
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

    // fallback
    return Value{slice(node)};
}

List Parse::parseList(const ts::Node& n) const {
    List out;
    for (uint32_t i = 0; i < n.getNumNamedChildren(); ++i) {
        auto ch = n.getNamedChild(i);
        if (std::string_view(ch.getType()) == "expression_list") {
            for (uint32_t j = 0; j < ch.getNumNamedChildren(); ++j) {
                out.push_back(parseExpression(ch.getNamedChild(j)));
            }
        }
    }
    return out;
}

Map Parse::parseValueMap(const ts::Node& n) const {
    Map out;
    for (uint32_t i = 0; i < n.getNumNamedChildren(); ++i) {
        auto ch = n.getNamedChild(i);
        std::string_view entryType = ch.getType();
        if (entryType != "map_entry")
            continue;

        std::string key;
        Value value;

        for (uint32_t k = 0; k < ch.getNumNamedChildren(); ++k) {
            auto part = ch.getNamedChild(k);
            std::string_view t = part.getType();

            if (t == "identifier") {
                key = slice(part);
            } else if (t == "quoted_string") {
                key = unquote(slice(part));
            } else if (t == "expression") {
                value = parseExpression(part);
            }
        }

        if (!key.empty())
            out.emplace(std::move(key), std::move(value));
    }
    return out;
}

void Parse::parseChildren(const ts::Node& type) {
    std::string_view t = type.getType();
    if (t.empty())
        return;

    for (uint32_t j = 0; j < type.getNumNamedChildren(); ++j) {
        auto nm = type.getNamedChild(j);
        std::string_view nt = nm.getType();
        if (nt.empty())
            continue;

        if (nt == "value_map") {
            if (t == "constants") {
                spec.constants = parseValueMap(nm);
            } else if (t == "variables") {
                spec.variables = parseValueMap(nm);
            } else if (t == "per_player") {
                spec.perPlayer = parseValueMap(nm);
            } else if (t == "per_audience") {
                spec.perAudience = parseValueMap(nm);
            } else {
                std::cerr << "Unexpected value_map parent: " << t << "\n";
                std::exit(EXIT_FAILURE);
            }
        } else if (nt == "body") {
            parseRules(nm);
        } else if (nt == "quoted_string" || nt == "number_range" || nt == "boolean" ||
                   nt == "setup_rule") {
            parseConfig(nm);
        }
    }
}

void Parse::parseRoot(const ts::Node& root) {
    for (uint32_t i = 0; i < root.getNumNamedChildren(); ++i) {
        auto ch = root.getNamedChild(i);
        std::string_view t = ch.getType();
        if (t == "comments" || t.empty())
            continue;
        parseChildren(ch);
    }
}

/*
    Flattens the expression into separate objects
*/
std::vector<Expression> Parse::parseRuleExpression(const ts::Node& n) const {
    std::vector<Expression> exprList;
    for (uint32_t i = 0; i < n.getNumChildren(); ++i) {
        ts::Node ch = n.getChild(i);
        auto childExprs = parseRuleExpression(ch);
        exprList.insert(exprList.end(), childExprs.begin(), childExprs.end());
    }
    std::string text = slice(n);
    if (n.getType() != sg::attribute_keys::Expression) {
        // check if its an operator otherwise we ignore
        if (!n.isNamed()) {
            if (auto maybeOp = stringToOperator(text)) {
                Expression e(*maybeOp);
                exprList.push_back(e);
            }
        }  // parse remaining kinds
        else {
            if (auto maybeAct = stringToActionKeyword(text)) {
                Expression e(*maybeAct);
                exprList.push_back(e);
            } else if (auto maybeIdent = stringToIdentKeyword(text)) {
                Expression e(*maybeIdent);
                exprList.push_back(e);
            } else if (n.getType() == sg::attribute_keys::Boolean) {
                Expression e(stob(text));
                exprList.push_back(e);
            } else if (n.getType() == sg::attribute_keys::Number) {
                Expression e(stoi(text));
                exprList.push_back(e);
            }  // should be variable name
            else if (n.getType() == sg::attribute_keys::Identifier) {
                VariableName var;
                var.name = text;
                Expression e(var);
                exprList.push_back(e);
            } else if (n.getType() == sg::attribute_keys::StringText) {
                if (n.getParent().getParent().getParent().getParent().getParent().getType() ==
                    sg::attribute_keys::Scores) {
                    VariableName var;
                    var.name = text;
                    Expression e(var);
                    exprList.push_back(e);
                }
            } else {
                // otherwise we ignore
            }
        }
    }
    return exprList;
}

Parse::Parse(const std::string& source, GameSpec& spec) noexcept : source(source), spec(spec) {}

void Parse::parse() {
    ts::Language language = tree_sitter_socialgaming();
    ts::Parser parser{language};
    ts::Tree tree = parser.parseString(source);
    ts::Node root = tree.getRootNode();
    parseRoot(root);
}

}  // namespace parser
