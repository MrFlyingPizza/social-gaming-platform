# lib/interpreter/CMakeLists.txt
add_library(sg_interpreter
  src/Interpreter.cpp
  src/ControlStructures.cpp
  src/ListOperations.cpp
  src/Timing.cpp
  src/HumanInput.cpp
  src/Output.cpp
  src/VariablesExpressions.cpp
)

# Publish public headers for dependents
target_sources(sg_interpreter
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/Interpreter.h>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/Internal.h>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/RuleKind.h>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/AttributeKeys.h>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/ControlStructures.h>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/ListOperations.h>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/Timing.h>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/HumanInput.h>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/Output.h>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/VariablesExpressions.h>
)

target_include_directories(sg_interpreter PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

# Link to parser/logic target that provides Spec.h, Value.h, Parse.h, etc.
target_link_libraries(sg_interpreter PUBLIC
  sg_parser
)
