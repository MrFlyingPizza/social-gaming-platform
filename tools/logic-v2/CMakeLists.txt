# tools/logic-v2/CMakeLists.txt

# Interpreter Demo
add_executable(sg_interpreter_demo
  InterpreterDemo.cpp
)

# Link against both the interpreter and the parser
target_link_libraries(sg_interpreter_demo PRIVATE
  sg_interpreter
  sg_parser
  print_helpers
)

# Game Demo
add_executable(sg_game_demo
  GameDemo.cpp
)

# Link against both the interpreter and the parser
target_link_libraries(sg_game_demo PRIVATE
  sg_parser
  sg_interpreter
)

# No extra include dirs needed: sg_interpreter/sg_parser export PUBLIC headers