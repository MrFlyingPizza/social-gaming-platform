add_library(sg_interpreter
  src/Rules.cpp
)

target_include_directories(sg_interpreter PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_link_libraries(sg_interpreter PUBLIC
  sg_parser
)