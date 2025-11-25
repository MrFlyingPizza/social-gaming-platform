# Top-level CMakeLists.txt for logic-v2
cmake_minimum_required(VERSION 3.31)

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


# Collect all source files from subdirectories
file(GLOB_RECURSE GAME_SOURCES "src/Game/*.cpp")
file(GLOB_RECURSE INTERPRETER_SOURCES "src/Interpreter/*.cpp")
file(GLOB_RECURSE PARSER_SOURCES "src/Parser/*.cpp")

# Create the library with all sources
add_library(sg_logic
  ${GAME_SOURCES}
  ${INTERPRETER_SOURCES}
  ${PARSER_SOURCES}
)

# Collect all header files from subdirectories
file(GLOB_RECURSE GAME_HEADERS "include/Game/*.h")
file(GLOB_RECURSE INTERPRETER_HEADERS "include/Interpreter/*.h")
file(GLOB_RECURSE PARSER_HEADERS "include/Parser/*.h")
file(GLOB_RECURSE RULEVARIANTS_HEADERS "include/RuleVariants/*.h")
file(GLOB_RECURSE UTIL_HEADERS "include/Utils/*.h")

# Publish public headers for dependents
target_sources(sg_logic
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
    FILES
      ${GAME_HEADERS}
      ${INTERPRETER_HEADERS}
      ${PARSER_HEADERS}
      ${RULEVARIANTS_HEADERS}
      ${UTIL_HEADERS}
)

# Set include directories
target_include_directories(sg_logic PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

# Link to parser/logic target that provides Spec.h, Value.h, Parse.h, etc.
target_link_libraries(sg_logic PUBLIC
    cpp-tree-sitter
    tree-sitter-socialgaming
)