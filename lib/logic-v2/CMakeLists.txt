# Top-level CMakeLists.txt for logic-v2
cmake_minimum_required(VERSION 3.31)

# Collect all source files from subdirectories
file(GLOB_RECURSE GAME_SOURCES "src/Game/*.cpp")
file(GLOB_RECURSE INTERPRETER_SOURCES "src/Interpreter/*.cpp")
file(GLOB_RECURSE RULEVARIANTS_SOURCES "src/RuleVariants/*.cpp")

# Collect top-level source files (not in subdirectories)
# file(GLOB TOP_LEVEL_SOURCES "src/*.cpp")

# Create the library with all sources
add_library(sg_interpreter
  ${GAME_SOURCES}
  ${INTERPRETER_SOURCES}
  ${RULEVARIANTS_SOURCES}
  ${TOP_LEVEL_SOURCES}
)

# Collect all header files from subdirectories
file(GLOB_RECURSE GAME_HEADERS "include/Game/*.h")
file(GLOB_RECURSE INTERPRETER_HEADERS "include/Interpreter/*.h")
file(GLOB_RECURSE RULEVARIANTS_HEADERS "include/RuleVariants/*.h")
file(GLOB_RECURSE UTILS_HEADERS "include/Utils/*.h")

# Collect top-level header files (not in subdirectories)
# file(GLOB TOP_LEVEL_HEADERS "include/*.h")

# Publish public headers for dependents
target_sources(sg_interpreter
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
    FILES
      ${GAME_HEADERS}
      ${INTERPRETER_HEADERS}
      ${RULEVARIANTS_HEADERS}
      ${UTILS_HEADERS}
      ${TOP_LEVEL_HEADERS}
)

# Set include directories
target_include_directories(sg_interpreter PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

# Link to parser/logic target that provides Spec.h, Value.h, Parse.h, etc.
target_link_libraries(sg_interpreter PUBLIC
  sg_parser
)

# Optional: Set C++ standard if not set globally
target_compile_features(sg_interpreter PUBLIC cxx_std_17)