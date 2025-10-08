// lib/logic/include/Parse.h
#pragma once

#include <cpp-tree-sitter.h>

#include <string>

#include "Spec.h"

extern "C" TSLanguage* tree_sitter_socialgaming();

namespace sg {

// Parse a .game source string into a GameSpec (currently fills constants; extend as needed)
GameSpec parseSpec(const std::string& source);

// Helpers if you want direct access
Map parseConstants(const ts::Node& root, const std::string& source);

}  // namespace sg
