// lib/logic/include/Parse.h
#pragma once

#include <cpp-tree-sitter.h>

#include <string>

#include "Spec.h"

extern "C" TSLanguage* tree_sitter_socialgaming();

namespace sg {

// Parse a .game source string into a GameSpec (currently fills constants; extend as needed)
struct Parser {
    // Helpers if you want direct access
    static void parseGeneric(const ts::Node& root, const std::string& src, GameSpec& spec);

    static void parseRules(const ts::Node& node, const std::string& src, GameSpec& spec);

    static void parseConfig(const ts::Node& node, const std::string& src, GameSpec& spec);

    static void parseChildren(const ts::Node& type, const std::string& src, GameSpec& spec);

    static GameSpec parseSpec(const std::string& source);
};

}  // namespace sg
