set(CMAKE_CXX_STANDARD 23)

CPMAddPackage("gh:nlohmann/json@3.12.0")

add_library(messages
  src/GenericMessage.cpp
  src/MessageParser.cpp
  src/BroadcastMessage.cpp
)

target_link_libraries(messages
  PUBLIC
    nlohmann_json::nlohmann_json     
)

target_include_directories(messages
  PUBLIC
    $<INSTALL_INTERFACE:include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)


# Unit Test for GenericMessage.cpp
add_executable(genericMessageTest
  test/GenericMessageTest.cpp
)

target_link_libraries(genericMessageTest
  PRIVATE
    messages
    gtest_main
)

add_test(GenericMessageTest genericMessageTest)

# Unit Test for BroadcastMessage.cpp
add_executable(broadcastMessageTest
  test/BroadcastMessageTest.cpp
)

target_link_libraries(broadcastMessageTest
  PRIVATE
    messages
    gtest_main
)

add_test(BroadcastMessageTest broadcastMessageTest)

# Unit Test for MessageParser.cpp
add_executable(messageParserTest
  test/MessageParserTest.cpp
)

target_link_libraries(messageParserTest
  PRIVATE
    messages
    gtest_main
)

add_test(MessageParserTest messageParserTest)
