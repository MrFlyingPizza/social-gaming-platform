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
  src/ChoiceInput.cpp
  src/TextInput.cpp
  src/RangeInput.cpp
  src/CreateGame.cpp
  src/JoinGame.cpp
  src/JoinedGame.cpp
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

add_test(NAME GenericMessageTest COMMAND $<TARGET_FILE:genericMessageTest>)

# Unit Test for BroadcastMessage.cpp
add_executable(broadcastMessageTest
  test/BroadcastMessageTest.cpp
)

target_link_libraries(broadcastMessageTest
  PRIVATE
    messages
    gtest_main
)

add_test(NAME BroadcastMessageTest COMMAND $<TARGET_FILE:broadcastMessageTest>)

# Unit Test for ScoreMessage.cpp
add_executable(scoreMessageTest
  test/ScoreMessageTest.cpp
)

target_link_libraries(scoreMessageTest
  PRIVATE
    messages
    gtest_main
)

add_test(NAME ScoreMessageTest COMMAND $<TARGET_FILE:scoreMessageTest>)

# Unit Test for MessageParser.cpp
add_executable(messageParserTest
  test/MessageParserTest.cpp
)

target_link_libraries(messageParserTest
  PRIVATE
    messages
    gtest_main
)

add_test(NAME MessageParserTest COMMAND $<TARGET_FILE:messageParserTest>)

# Unit Test for ChoicePrompt.cpp
add_executable(choicePromptTest
  test/ChoicePromptTest.cpp
)

target_link_libraries(choicePromptTest
  PRIVATE
    messages
    gtest_main
)

add_test(NAME ChoicePromptTest COMMAND $<TARGET_FILE:choicePromptTest>)

# Unit Test for TextPrompt.cpp
add_executable(textPromptTest
  test/TextPromptTest.cpp
)

target_link_libraries(textPromptTest
  PRIVATE
    messages
    gtest_main
)

add_test(NAME TextPromptTest COMMAND $<TARGET_FILE:textPromptTest>)

# Unit Test for RangePrompt.cpp
add_executable(rangePromptTest
  test/RangePromptTest.cpp
)

target_link_libraries(rangePromptTest
  PRIVATE
    messages
    gtest_main
)

add_test(NAME RangePromptTest COMMAND $<TARGET_FILE:rangePromptTest>)

# Unit Test for ChoiceInput.cpp
add_executable(choiceInputTest
  test/ChoiceInputTest.cpp
)

target_link_libraries(choiceInputTest
  PRIVATE
    messages
    gtest_main
)

add_test(NAME ChoiceInputTest COMMAND $<TARGET_FILE:choiceInputTest>)

# Unit Test for TextInput.cpp
add_executable(textInputTest
  test/TextInputTest.cpp
)

target_link_libraries(textInputTest
  PRIVATE
    messages
    gtest_main
)

add_test(NAME TextInputTest COMMAND $<TARGET_FILE:textInputTest>)

# Unit Test for RangeInput.cpp
add_executable(rangeInputTest
  test/RangeInputTest.cpp
)

target_link_libraries(rangeInputTest
  PRIVATE
    messages
    gtest_main
)

add_test(NAME RangeInputTest COMMAND $<TARGET_FILE:rangeInputTest>)

# Unit Test for CreateGame.cpp
add_executable(createGameTest
  test/CreateGameTest.cpp
)

target_link_libraries(createGameTest
  PRIVATE
    messages
    gtest_main
)

add_test(NAME CreateGameTest COMMAND $<TARGET_FILE:createGameTest>)

# Unit Test for JoinGame.cpp
add_executable(joinGameTest
  test/JoinGameTest.cpp
)

target_link_libraries(joinGameTest
  PRIVATE
    messages
    gtest_main
)

add_test(NAME JoinGameTest COMMAND $<TARGET_FILE:joinGameTest>)

# Unit Test for JoinedGame.cpp
add_executable(joinedGameTest
  test/JoinedGameTest.cpp
)

target_link_libraries(joinedGameTest
  PRIVATE
    messages
    gtest_main
)

add_test(NAME JoinedGameTest COMMAND $<TARGET_FILE:joinedGameTest>)

# Custom target to build all message tests
add_custom_target(messages_tests
  DEPENDS
    genericMessageTest
    broadcastMessageTest
    scoreMessageTest
    messageParserTest
    choicePromptTest
    textPromptTest
    rangePromptTest
    choiceInputTest
    textInputTest
    rangeInputTest
    createGameTest
    joinGameTest
    joinedGameTest
)
