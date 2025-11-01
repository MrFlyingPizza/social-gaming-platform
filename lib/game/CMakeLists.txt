set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Use the library in a demo program.
add_library(game 
  src/Game.cpp
  src/Rules.cpp
  src/TranslateRules.cpp
  src/RuleStack.cpp
  src/Evaluator.cpp
)
target_sources(game
  PRIVATE
    src/Game.cpp
)

# adds files to this target for other targets to include.
target_include_directories(game
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(game
  PUBLIC
    sg_parser
)

add_executable(game_test
  src/GameDemo.cpp
)

target_include_directories(game_test
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(game_test
  PRIVATE
   game  
)