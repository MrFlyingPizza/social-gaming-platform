// logic/src/PrintHelper.cpp
#include "PrintHelper.h"

namespace print_helpers {

void printWeaponName(const parser::GameSpec& spec) {
    auto it = spec.constants.find("weapons");
    if (it != spec.constants.end() && it->second.isList()) {
        const auto& weapons = it->second.asList();
        if (!weapons.empty() && weapons[0].isMap()) {
            const auto& w0 = weapons[0].asMap();
            auto itName = w0.find("name");
            if (itName != w0.end() && itName->second.isString()) {
                std::cout << "First weapon name: " << itName->second.asString() << "\n";
                return;
            }
        }
    }
    std::cout << "No weapon name found\n";
}

// Pretty-print any parser::Value recursively
void printValue(const parser::Value& v, int indent) {
    std::string pad(indent * 2, ' ');
    if (v.isNull()) {
        std::cout << pad << "null\n";
    } else if (v.isBool()) {
        // std::cout << pad << (v.asBool() ? "true" : "false") << "\n";
        std::cout << pad << v.asBool() << "\n";
    } else if (v.isInt()) {
        std::cout << pad << v.asInt() << "\n";
    } else if (v.isDouble()) {
        std::cout << pad << v.asDouble() << "\n";
    } else if (v.isString()) {
        std::cout << pad << "\"" << v.asString() << "\"\n";
    } else if (v.isPair()) {
        std::cout << pad << "\"" << v.asPair().first << " , " << v.asPair().second << "\"\n";
    } else if (v.isList()) {
        std::cout << pad << "[\n";
        for (const auto& item : v.asList()) {
            printValue(item, indent + 1);
        }
        std::cout << pad << "]\n";
    } else if (v.isMap()) {
        std::cout << pad << "{\n";
        for (const auto& [key, val] : v.asMap()) {
            std::cout << pad << "  " << key << ": ";
            if (val.isMap() || val.isList()) {
                std::cout << "\n";
                printValue(val, indent + 2);
            } else {
                printValue(val, 0);
            }
        }
        std::cout << pad << "}\n";
    }
}

void printPairsPretty(const std::string& key, const parser::Value& val) {
    std::cout << key << ": ";
    if (val.isMap() || val.isList()) {
        std::cout << "\n";
        printValue(val, 1);
    } else {
        printValue(val, 0);
    }
}

void printRuleValue(const parser::Value& val, int indent) {
    std::string pad(indent, ' ');

    if (val.isNull()) {
        std::cout << "null";
    } else if (val.isBool()) {
        std::cout << (std::get<bool>(val.v) ? "true" : "false");
    } else if (val.isInt()) {
        std::cout << std::get<int64_t>(val.v);
    } else if (val.isDouble()) {
        std::cout << std::get<double>(val.v);
    } else if (val.isString()) {
        std::cout << "\"" << val.asString() << "\"";
    } else if (val.isList()) {
        std::cout << "[\n";
        for (const auto& item : val.asList()) {
            std::cout << pad << "  ";
            printRuleValue(item, indent + 2);
            std::cout << "\n";
        }
        std::cout << pad << "]";
    } else if (val.isMap()) {
        std::cout << "{\n";
        for (const auto& [k, v] : val.asMap()) {
            std::cout << pad << "  " << k << ": ";
            printRuleValue(v, indent + 2);
            std::cout << "\n";
        }
        std::cout << pad << "}";
    } else {
        std::cout << "<unknown>";
    }
}

void printRule(const parser::Rule& r, int indent) {
    std::string pad(indent, ' ');
    std::cout << pad << "- kind: " << r.kind << "\n";

    if (!r.attrs.empty()) {
        std::cout << pad << "  attrs:\n";
        for (const auto& [k, v] : r.attrs) {
            std::cout << pad << "    " << k << ": ";
            printRuleValue(v, indent + 4);
            std::cout << "\n";
        }
    }

    if (!r.exprs.empty()) {
        std::cout << pad << "  exprs:\n";
        for (const auto& e : r.exprs) {
            std::cout << pad << "    ";
            printRuleValue(e, indent + 4);
            std::cout << "\n";
        }
    }

    if (!r.flattenedExprList.empty()) {
        std::cout << pad << "  Expression:\n";
        for (const auto& e : r.flattenedExprList)
            printExpr(e, indent + 4);
    }

    if (!r.body.empty()) {
        std::cout << pad << "  body:\n";
        for (const auto& b : r.body)
            printRule(b, indent + 4);
    }
}

void printExpr(parser::Expression expr, int indent) {
    std::string pad(indent, ' ');
    std::visit(
        [pad](auto&& node) {
            using T = std::decay_t<decltype(node)>;
            if constexpr (std::is_same_v<T, parser::ActionKeyword>) {
                std::cout << pad << "  ActionKeyword: " << parser::actionKeywordToString(node)
                          << "\n";
            } else if constexpr (std::is_same_v<T, parser::IdentifierKeyword>) {
                std::cout << pad << "  IdentifierKeyword: " << parser::identKeywordToString(node)
                          << "\n";
            } else if constexpr (std::is_same_v<T, parser::VariableName>) {
                std::cout << pad << "  Variable: " << node.name << "\n";
            } else if constexpr (std::is_same_v<T, bool>) {
                if (node == 1) {
                    std::cout << pad << "  Bool literal: true" << "\n";
                } else {
                    std::cout << pad << "  Bool literal: false" << "\n";
                }
            } else if constexpr (std::is_same_v<T, int>) {
                std::cout << pad << "  Int literal: " << node << "\n";
            } else if constexpr (std::is_same_v<T, parser::Operator>) {
                std::cout << pad << "  Operator: " << parser::operatorToString(node) << "\n";
            }
        },
        expr.node);  // visit the node inside each expression
}

void printRules(const std::vector<parser::Rule>& rules) {
    std::cout << "=== Parsed Rules ===\n";
    for (const auto& r : rules)
        printRule(r, 0);
}

void printConfig(const parser::Config& config) {
    std::cout << "=== Configuration ===\n";
    std::cout << "name: " << config.name << "\n";
    std::cout << "player range: (" << config.playerRange.first << ", " << config.playerRange.second
              << ")\n";
    std::cout << "audience: " << (config.audience ? "true" : "false") << "\n";

    std::cout << "setup:\n";
    if (config.setup.empty()) {
        std::cout << "  <none>\n";
    } else {
        for (const auto& [k, v] : config.setup) {
            std::cout << "  " << k << ": ";
            if (v.isMap() || v.isList()) {
                std::cout << "\n";
                printValue(v, 2);
            } else {
                printValue(v, 0);
            }
        }
    }
    std::cout << "\n";
}

// Print all currently completed parsed statements from the game config
void printAllParse(const parser::GameSpec& spec) {
    printConfig(spec.config);  // config always present

    if (spec.constants.empty()) {
        std::cout << "No constants found.\n";
    } else {
        std::cout << "=== Constants ===\n";
        for (const auto& [key, val] : spec.constants) {
            printPairsPretty(key, val);
        }
    }

    if (spec.variables.empty()) {
        std::cout << "No variables found.\n";
    } else {
        std::cout << "=== Variables ===\n";
        for (const auto& [key, val] : spec.variables) {
            printPairsPretty(key, val);
        }
    }

    if (spec.perPlayer.empty()) {
        std::cout << "No per player values found.\n";
    } else {
        std::cout << "=== Per Player Values ===\n";
        for (const auto& [key, val] : spec.perPlayer) {
            printPairsPretty(key, val);
        }
    }

    if (spec.perAudience.empty()) {
        std::cout << "No per audience values found.\n";
    } else {
        std::cout << "=== Per Audience Values ===\n";
        for (const auto& [key, val] : spec.perAudience) {
            printPairsPretty(key, val);
        }
    }

    if (spec.rules.empty()) {
        std::cout << "No rules found.\n";
    } else {
        printRules(spec.rules);
    }
}

}  // namespace print_helpers