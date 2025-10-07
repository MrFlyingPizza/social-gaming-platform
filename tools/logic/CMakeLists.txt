add_executable(sg_demo
  demo.cpp
)

target_include_directories(sg_demo
  PRIVATE
    ${CMAKE_SOURCE_DIR}/lib/logic/include
)

# Link against the sgparser target defined in lib/logic
if(TARGET sgparser)
  target_link_libraries(sg_demo PRIVATE sgparser)
else()
  message(FATAL_ERROR "sgparser target not found. Configure the top-level project or add the library dependency.")
endif()
