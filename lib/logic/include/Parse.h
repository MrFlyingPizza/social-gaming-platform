// lib/logic/include/Parse.h
#pragma once

#include <cpp-tree-sitter.h>

#include <string>

#include "Spec.h"

extern "C" TSLanguage* tree_sitter_socialgaming();

namespace sg {

// Parse a .game source string into a GameSpec (currently fills constants; extend as needed)
class Parser {
    const std::string& source;

    GameSpec& spec;

    // Helpers if you want direct access
    void parseGeneric(const ts::Node&);

    void parseRules(const ts::Node&);

    void parseConfig(const ts::Node&);

    void parseChildren(const ts::Node&);

  public:
    /**
     * Avoid owning the raw data and game spec to prevent unnecessary copying.
     */
    explicit Parser(const std::string&, GameSpec&) noexcept;
    void parse();
};

}  // namespace sg
