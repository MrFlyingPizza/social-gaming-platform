# Downloads this wrapper library and tree-sitter.
# Makes them available via the `cpp-tree-sitter` CMake library target.
CPMAddPackage(
  NAME cpp-tree-sitter
  GIT_REPOSITORY https://github.com/nsumner/cpp-tree-sitter.git
  GIT_TAG v0.0.1
)

# Downloads a tree-sitter grammar from github and makes it available as a
# cmake library target.
add_grammar_from_repo(tree-sitter-json                 # Defines the library name for a grammar
  https://github.com/tree-sitter/tree-sitter-json.git  # Repository URL of a tree-sitter grammar
  0.19.0                                               # Version tag for the grammar
)

# Use the library in a demo program.
add_library(game src/Game.cpp)
target_sources(game
  PRIVATE
    src/Game.cpp
)
target_include_directories(game
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../logic/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(game
  PUBLIC
    tree-sitter-json
    cpp-tree-sitter
    logic
)