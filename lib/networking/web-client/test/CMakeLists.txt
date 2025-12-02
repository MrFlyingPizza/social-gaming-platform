set(CMAKE_CXX_STANDARD 23)

add_executable(echoserver
  server.cpp
)

find_package(Boost 1.72 REQUIRED)
find_package(Threads REQUIRED)

target_link_libraries(echoserver
  PRIVATE
    Boost::boost
    ${CMAKE_THREAD_LIBS_INIT}
    sg_logic
)

install(TARGETS echoserver
  RUNTIME DESTINATION bin
)

add_dependencies(echoserver webClient)

add_executable(echoServerTest
  EchoServerTest.cpp
)

target_link_libraries(echoServerTest
  PRIVATE
    gtest_main
)

add_test(EchoServerTest echoServerTest)
