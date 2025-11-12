set(CMAKE_CXX_STANDARD 23)

CPMAddPackage("gh:nlohmann/json@3.12.0")

add_library(messages
  src/GenericMessage.cpp
  src/MessageParser.cpp
  src/BroadcastMessage.cpp
  src/ScoreMessage.cpp
  src/ChoicePrompt.cpp
  src/TextPrompt.cpp
  src/RangePrompt.cpp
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

# Unit Test for ScoreMessage.cpp
add_executable(scoreMessageTest
  test/ScoreMessageTest.cpp
)

target_link_libraries(scoreMessageTest
  PRIVATE
    messages
    gtest_main
)

add_test(ScoreMessageTest scoreMessageTest)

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

# Unit Test for ChoicePrompt.cpp
add_executable(choicePromptTest
  test/ChoicePromptTest.cpp
)

target_link_libraries(choicePromptTest
  PRIVATE
    messages
    gtest_main
)

add_test(ChoicePromptTest choicePromptTest)

# Unit Test for TextPrompt.cpp
add_executable(textPromptTest
  test/TextPromptTest.cpp
)

target_link_libraries(textPromptTest
  PRIVATE
    messages
    gtest_main
)

add_test(TextPromptTest textPromptTest)

# Unit Test for RangePrompt.cpp
add_executable(rangePromptTest
  test/RangePromptTest.cpp
)

target_link_libraries(rangePromptTest
  PRIVATE
    messages
    gtest_main
)

add_test(RangePromptTest rangePromptTest)
