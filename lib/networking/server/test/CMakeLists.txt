add_executable(sessionIdTest
  SessionIdTest.cpp
)

target_link_libraries(sessionIdTest
  PRIVATE
    networking
    gtest_main
)

add_test(SessionIdTest sessionIdTest)