# tools/interpreter/CMakeLists.txt
set(CMAKE_CXX_STANDARD 23)

add_executable(sg_interpreter_demo
  InterpreterDemo.cpp
)

# Link against both the interpreter and the parser
target_link_libraries(sg_interpreter_demo PRIVATE
  sg_interpreter
  sg_parser
  print_helpers
)

# No extra include dirs needed: sg_interpreter/sg_parser export PUBLIC headers