cmake_minimum_required(VERSION 3.21)
project(sg_parse_demo LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT COMMAND CPMAddPackage)
  # CPM isn't available yet — include the local CPM wrapper.
  include(cmake/CPM.cmake)
endif()

# 1. Fetch wrapper + core tree-sitter
CPMAddPackage(
  NAME cpp-tree-sitter
  GIT_REPOSITORY https://github.com/nsumner/cpp-tree-sitter.git
  GIT_TAG v0.0.1
)

# 2. Fetch the SocialGaming grammar (target name = tree-sitter-socialgaming)
add_grammar_from_repo(tree-sitter-socialgaming
  https://github.com/nsumner/tree-sitter-socialgaming.git
  0.0.2
)

# 3. Your parsing/model library
add_library(sgparser
  src/Parse.cpp
)

target_include_directories(sgparser
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(sgparser
  PUBLIC
    cpp-tree-sitter
    tree-sitter-socialgaming
)

# 4) Demo CLI
add_executable(sg_demo
  src/demo.cpp
)

target_link_libraries(sg_demo
  PRIVATE sgparser
)

# =============================================================================
# Code Formatting with clang-format
# =============================================================================

# Find clang-format
find_program(CLANG_FORMAT_EXE NAMES clang-format)

if(CLANG_FORMAT_EXE)
  # Collect all source files
  file(GLOB_RECURSE ALL_SOURCE_FILES 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp
  )

  # Add a target to format all files
  add_custom_target(format
    COMMAND ${CLANG_FORMAT_EXE} -i ${ALL_SOURCE_FILES}
    COMMENT "Formatting code with clang-format"
    VERBATIM
  )

  # Add a target to check if formatting is needed (useful for CI)
  add_custom_target(format-check
    COMMAND ${CLANG_FORMAT_EXE} --dry-run --Werror ${ALL_SOURCE_FILES}
    COMMENT "Checking code format with clang-format"
    VERBATIM
  )

  # Optional: Format automatically before building
  # add_dependencies(sgparser format)
  # add_dependencies(sg_demo format)

else()
  message(WARNING "clang-format not found! Install it to enable code formatting.")
endif()
