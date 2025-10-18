set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Fetch wrapper + core tree-sitter
CPMAddPackage(
  NAME cpp-tree-sitter
  GIT_REPOSITORY https://github.com/nsumner/cpp-tree-sitter.git
  GIT_TAG v0.0.1
)

# 2. Fetch the SocialGaming grammar
add_grammar_from_repo(tree-sitter-socialgaming
  https://github.com/nsumner/tree-sitter-socialgaming.git
  0.0.2
)

# 3. Parsing/model library = "sg_parser"
add_library(sg_parser
  src/Parse.cpp
  src/ParseConfig.cpp
  src/ParseRules.cpp
)

target_include_directories(sg_parser
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(sg_parser
  PUBLIC
    cpp-tree-sitter
    tree-sitter-socialgaming
)

# 4) Demo CLI: exists in `tools/logic/src/demo.cpp` so the demo can be
#    built from the top-level project.