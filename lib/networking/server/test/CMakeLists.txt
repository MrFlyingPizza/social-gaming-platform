set(CMAKE_CXX_STANDARD 23)

#
# Session ID
#

add_executable(sessionIdTest
  SessionIdTest.cpp
)

target_link_libraries(sessionIdTest
  PRIVATE
    networking
    gtest_main
)

#
# Session Message Parser
#

add_executable(sessionMessageParserTest
  SessionMessageParserTest.cpp
)

target_link_libraries(sessionMessageParserTest
  PRIVATE
    networking
    gtest_main
)

add_test(SessionIdTest sessionIdTest)
add_test(SessionMessageParserTest sessionMessageParserTest)