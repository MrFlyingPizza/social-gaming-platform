set(CMAKE_CXX_STANDARD 23)

add_executable(echoserver
  server.cpp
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

# Copy the HTML file and JavaScript modules to the build directory
configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/index.html
  ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/index.html
  COPYONLY
)

# Copy all JavaScript modules
file(GLOB JS_FILES "${CMAKE_CURRENT_SOURCE_DIR}/js/*.js")
foreach(JS_FILE ${JS_FILES})
  get_filename_component(JS_FILENAME ${JS_FILE} NAME)
  configure_file(
    ${JS_FILE}
    ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/js/${JS_FILENAME}
    COPYONLY
  )
endforeach()

add_executable(echoServerTest
  test/EchoServerTest.cpp
)

target_link_libraries(echoServerTest
  PRIVATE
    gtest_main
)

target_include_directories(echoServerTest
  PRIVATE
    ${Boost_INCLUDE_DIR}
)

add_test(EchoServerTest echoServerTest)
