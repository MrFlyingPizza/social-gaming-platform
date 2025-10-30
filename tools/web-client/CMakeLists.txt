add_executable(echoserver
  server.cpp
)

set_target_properties(echoserver
  PROPERTIES
    LINKER_LANGUAGE CXX
    CXX_STANDARD 23
    PREFIX ""
)

find_package(Boost 1.72 COMPONENTS system REQUIRED)
find_package(Threads REQUIRED)

target_link_libraries(echoserver
  PRIVATE
    ${Boost_LIBRARIES}
    ${CMAKE_THREAD_LIBS_INIT}
    sg_parser
)

target_include_directories(echoserver
  PRIVATE
    ${Boost_INCLUDE_DIR}
    ${CMAKE_SOURCE_DIR}/lib/logic/include
)

install(TARGETS echoserver
  RUNTIME DESTINATION bin
)

# Copy the HTML file to the build directory for convenience
configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/index.html
  ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/index.html
  COPYONLY
)
