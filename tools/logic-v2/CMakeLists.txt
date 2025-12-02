# ======== Print Helpers Library ========
add_library(print_helpers
  src/PrintHelper.cpp
)

target_include_directories(print_helpers PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link to sg_logic so helpers can access logic headers
target_link_libraries(print_helpers PUBLIC
  sg_logic
)

# ======== Parse Demo ========
add_executable(sg_parse_demo
  src/ParseDemo.cpp
)

target_link_libraries(sg_parse_demo PRIVATE
  sg_logic
  print_helpers
  cpp-tree-sitter
  tree-sitter-socialgaming
)

# ======== Interpreter Demo ========
add_executable(sg_interpreter_demo
  src/InterpreterDemo.cpp
)

target_link_libraries(sg_interpreter_demo PRIVATE
  sg_logic
  print_helpers
)

# ======== Game Demo ========
add_executable(sg_game_demo
  src/GameDemo.cpp
)

target_link_libraries(sg_game_demo PRIVATE
  sg_logic
  print_helpers
)