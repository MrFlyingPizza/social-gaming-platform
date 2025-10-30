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

target_include_directories(sg_parser PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(sg_parser PUBLIC
    cpp-tree-sitter
    tree-sitter-socialgaming
)

# 4) Demo CLI: exists in `tools/logic/src/demo.cpp` so the demo can be
#    built from the top-level project.

# ================== Tests ==================
if(BUILD_TESTING)
  include(CTest)

  # 1) Common test settings collected in an INTERFACE target
  add_library(test_common INTERFACE)
  target_include_directories(test_common INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/test/include  
  )
  target_link_libraries(test_common INTERFACE
    sg_parser
    gtest_main
  )

  # 2) General parser tests
  add_executable(parse_test
    test/src/ParseTest.cpp                     
  )
  target_link_libraries(parse_test PRIVATE test_common)
  add_test(NAME ParseTest COMMAND parse_test)

  # 3) Config-specific parser tests
  add_executable(parse_config_test
    test/src/ParseConfigTest.cpp             
  )
  target_link_libraries(parse_config_test PRIVATE test_common)
  add_test(NAME ParseConfigTest COMMAND parse_config_test)

endif()


# if(BUILD_TESTING)
#   add_executable(parse_test
#     test/ParseTest.cpp
#   )

#   # Pull include dirs from sg_parser
#   target_include_directories(parse_test PRIVATE
#       ${CMAKE_CURRENT_SOURCE_DIR}/include
#   )
#   target_link_libraries(parse_test PRIVATE
#       sg_parser    # <- link the actual library
#       gtest_main
#   )

#   add_test(NAME ParseTest COMMAND parse_test)

#   # Specific test for config parsing
#   add_executable(parse_config_test
#     test/ParseConfigTest.cpp
#   )

# endif()