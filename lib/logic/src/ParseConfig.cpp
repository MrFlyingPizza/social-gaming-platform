// lib/logic/src/ParseConfig.cpp
#include "Parse.h"

#include <optional>
#include <algorithm> 
#include <cctype>  

/*
Parses top-level config block, handling the 4 known node-types of config:
- quoted_string = configuration.name
- number_range  = configuration.player range
- boolean       = configuration.audience
- setup_rule    = configuration.setup rule
*/
namespace sg {

// helper functions in anonymous namespace to avoid polluting sg namespace
namespace {

    // read (lo,hi) from a number_range node
    static std::pair<int64_t,int64_t> 
    readRange(const Parser& P, const ts::Node& rangeNode) {
        int64_t lo = 0, hi = 0;
        int seen = 0;
        for (uint32_t i = 0; i < rangeNode.getNumNamedChildren(); ++i) {
            auto ch = rangeNode.getNamedChild(i);
            const std::string_view t(ch.getType());
            if (t == "integer" || t == "number" || t == "expression") {
                Value v = P.parseExpression(ch);
                if (v.isInt()) {
                    (seen == 0 ? lo : hi) = std::get<int64_t>(v.v);
                } else if (v.isDouble()) {
                    (seen == 0 ? lo : hi) = static_cast<int64_t>(std::get<double>(v.v));
                }
                ++seen;
                if (seen == 2) break;
            } else if (t == "number") {
                // intentionally no-op: numeric types are handled by the numeric parsing above
            }
        }
        return {lo, hi};
    }

    // helper to trim trivial whitespace for token comparisons
    static std::string 
    trim(std::string s) {
        auto wsfront = std::find_if_not(s.begin(), s.end(), [](unsigned char c){ return std::isspace(c); });
        auto wsback  = std::find_if_not(s.rbegin(), s.rend(), [](unsigned char c){ return std::isspace(c); }).base();
        if (wsback <= wsfront) return {};
        return std::string(wsfront, wsback);
    }

    static inline std::string_view 
    nodeType(const ts::Node& n) {
        return std::string_view(n.getType());
    }

    // Extract { identifier ':' quoted_string } from an enum_description node
    // Uses parser.slice() for identifier and parser.parseExpression() for the description.
    static std::optional<std::pair<std::string, std::string>>
    parseEnumDescription(const Parser& parser, const ts::Node& enumDesc) {
        if (!enumDesc.isNamed() || nodeType(enumDesc) != "enum_description") return std::nullopt;

        std::string key;
        std::string value;

        const uint32_t C = enumDesc.getNumNamedChildren();
        for (uint32_t i = 0; i < C; ++i) {
            auto ch = enumDesc.getNamedChild(i);
            auto ty = nodeType(ch);

            if (ty == "identifier") {
                key = parser.slice(ch);
            } else if (ty == "quoted_string") {
                // parseExpression already handles quoted strings and returns Value(string)
                Value v = parser.parseExpression(ch);
                if (v.isString()) value = v.asString();
            }
        }
        if (!key.empty()) return std::make_pair(std::move(key), std::move(value));
        return std::nullopt;
    }

} // namespace

void Parser::parseConfig(const ts::Node& node) {
    const std::string_view t = node.getType();

    // configuration.name
    if (t == "quoted_string") {
        spec.config.name = unquote(slice(node));
        return;
    }

    // configuration.player range
    if (t == "number_range") {
        spec.config.playerRange = readRange(*this, node);
        return;
    }

    // configuration.audience
    if (t == "boolean") {
        const std::string b = slice(node);
        spec.config.audience = (b.find("true") != std::string::npos);
        return;
    }

    // configuration.setup rule
    if (t == "setup_rule") {
        std::string key;
        std::string kind;
        std::optional<std::string> prompt;
        std::optional<std::pair<int64_t,int64_t>> range;
        std::optional<Value> def;
        std::optional<Map> choices;

        // First, capture the rule key (named identifier child)
        for (uint32_t i = 0; i < node.getNumNamedChildren(); ++i) {
            auto nc = node.getNamedChild(i);
            if (std::string_view(nc.getType()) == "identifier") {
                key = slice(nc);
                break;
            }
        }

        // Next, scan ALL children to capture labeled fields (kind/prompt/range/default/choices)
        const uint32_t N = node.getNumChildren();
        for (uint32_t i = 0; i < N; ++i) {
            auto ch = node.getChild(i);
            // const std::string_view type = ch.getType();
            const std::string txt  = trim(slice(ch));

            // Labels are unnamed tokens like "kind:", "prompt:", etc.
            if (txt == "kind:") {
                // Next child token (usually unnamed) is the keyword: integer|boolean|string|enum|...
                if (i + 1 < N) {
                    auto v = node.getChild(i + 1);
                    kind = trim(slice(v)); // e.g., "integer"
                }
            } else if (txt == "prompt:") {
                // Next named child should be a quoted_string
                for (uint32_t j = i + 1; j < N; ++j) {
                    auto v = node.getChild(j);
                    if (v.isNamed() && std::string_view(v.getType()) == "quoted_string") {
                        prompt = unquote(slice(v));
                        break;
                    }
                }
            } else if (txt == "range:") {
                // Next named child should be number_range
                for (uint32_t j = i + 1; j < N; ++j) {
                    auto v = node.getChild(j);
                    if (v.isNamed() && std::string_view(v.getType()) == "number_range") {
                        range = readRange(*this, v);
                        break;
                    }
                }
            } else if (txt == "default:") {
                // Next named child is usually an expression-like node; parse it generically
                for (uint32_t j = i + 1; j < N; ++j) {
                    auto v = node.getChild(j);
                    if (v.isNamed()) {
                        def = parseExpression(v);
                        break;
                    }
                }
            } else if (txt == "choices:") {
                Map out;               // key -> description
                bool sawEnum = false;  // did we see at least one enum_description?
                // Scan forward: grammar gives '{', then one or more enum_description nodes, commas, then '}'.
                for (uint32_t j = i + 1; j < N; ++j) {
                    auto v = node.getChild(j);
                    if (!v.isNamed()) continue;

                    const auto ty = nodeType(v);
                    if (ty == "enum_description") {
                        sawEnum = true;
                        if (auto kv = parseEnumDescription(*this, v)) {
                            out.emplace(std::move(kv->first), Value(std::move(kv->second)));
                        }
                        continue;
                    }
                    // If we started reading enum_descriptions and hit a different named node, stop—choices block is done.
                    if (sawEnum) break;
                }

                if (sawEnum && !out.empty()) {
                    choices = std::move(out);
                }
            }
        }

        // Assemble the per-setting definition map
        Map defn;
        if (!kind.empty())           defn.emplace("kind",    Value{kind});
        if (prompt.has_value())      defn.emplace("prompt",  Value{*prompt});
        if (range.has_value()) {
            List r; r.emplace_back(Value{range->first}); r.emplace_back(Value{range->second});
            defn.emplace("range", Value{std::move(r)});
        }
        if (def.has_value())         defn.emplace("default", *def);
        if (choices.has_value())     defn.emplace("choices", Value{*choices});

        if (!key.empty()) {
            spec.config.setup.emplace(std::move(key), Value{std::move(defn)});
        }
        return;
    }

}

} // namespace sg
