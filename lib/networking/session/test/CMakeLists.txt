set(CMAKE_CXX_STANDARD 23)

#
# Session ID
#

add_executable(sessionIdTest
  SessionIdTest.cpp
)

target_link_libraries(sessionIdTest
  PRIVATE
    sg_logic
    session
    messages
    gtest_main
)

add_test(SessionIdTest sessionIdTest)