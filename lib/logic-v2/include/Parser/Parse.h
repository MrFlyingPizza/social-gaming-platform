// logic-v2/include/Parser/Parse.h
#pragma once

#include <cpp-tree-sitter.h>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

#include "Parser/Spec.h"

extern "C" TSLanguage* tree_sitter_socialgaming();

namespace parser {

// Local helper: read whole file to string.
std::string slurp(const std::string& path);

// Removes '"' from front and back of a string
std::string unquote(const std::string&);

// Small helper to get a node's type as a std::string_view. Used across Parse*.cpp
inline std::string_view nodeType(const ts::Node& n) {
    return std::string_view(n.getType());
}

// Parse a .game source string into a GameSpec (currently fills constants; extend as needed)
class Parse {
    const std::string& source;

    GameSpec& spec;

    /**
     * Expects a root node.
     */
    void parseRoot(const ts::Node&);

    /**
     * Parses top-level rules block.
     */
    void parseRules(const ts::Node&);

    /**
     * Parses top-level config block.
     */
    void parseConfig(const ts::Node&);

    void parseChildren(const ts::Node&);

  public:
    /**
     * Avoid owning the raw data and game spec to prevent unnecessary copying.
     */
    explicit Parse(const std::string&, GameSpec&) noexcept;

    /**
     * Get a slice of the string represented by the node.
     */
    std::string slice(const ts::Node&) const;

    /**
     * Parses expression in the source string located by the given node into a value.
     * Defaults to the slices located by the given node.
     */
    Value parseExpression(const ts::Node&) const;

    std::vector<Expression> parseRuleExpression(const ts::Node& n) const;

    /**
     * Parses a list from the source string located by the given node.
     * Defaults to an empty list.
     */
    List parseList(const ts::Node&) const;

    /**
     * Parses a map from the source string located by the given node.
     * Defaults to an empty map.
     */
    Map parseValueMap(const ts::Node&) const;

    void parse();

    friend class RuleParser;
};

}  // namespace parser
