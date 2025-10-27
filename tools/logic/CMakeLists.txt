# tools/logic/CMakeLists.txt

add_library(print_helpers
  src/PrintHelper.cpp
)

# Headers for helpers + access to core logic headers (Spec.h, Parse.h, Value.h)
# Expose these includes to anything that links print_helpers
target_include_directories(print_helpers PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/lib/logic/include
)

add_executable(sg_parser_demo
  src/demo.cpp
)

# Link against the sg_parser target defined in lib/logic and the print helpers
if (TARGET sg_parser)
  target_link_libraries(sg_parser_demo PRIVATE print_helpers sg_parser)
else()
  message(FATAL_ERROR "sg_parser target not found. Build lib/logic first or add_subdirectory(lib/logic) so the target exists.")
endif()