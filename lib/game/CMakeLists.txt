# Use the library in a demo program.
add_library(game src/Game.cpp)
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