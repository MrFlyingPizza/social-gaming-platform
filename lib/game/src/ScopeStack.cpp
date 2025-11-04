#include "ScopeStack.h"
#include <cpp-tree-sitter.h>
#include "Rules.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "Parse.h"
#include "Spec.h"
#include "TranslateRules.h"

namespace scope_stack {

// Just starting with setting the game reference only
ScopeStack::ScopeStack(const game::Game& game)
    : gameRef(const_cast<game::Game&>(game)) {}


void ScopeStack::step() {
    // implementation
}

void ScopeStack::pushScope(const sg::Map& newScope) {
    // implementation
}

void ScopeStack::popScope() {
    // implementation
}

} // namespace scope_stack
