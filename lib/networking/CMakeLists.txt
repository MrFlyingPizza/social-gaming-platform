
# Fetch nlohmann/json for JSON serialization/deserialization
CPMAddPackage(
  NAME nlohmann_json
  VERSION 3.11.3
  GITHUB_REPOSITORY nlohmann/json
  OPTIONS
    "JSON_BuildTests OFF"
)

add_library(networking
  src/Server.cpp
  src/Client.cpp
  src/Lobby.cpp
  src/GenericMessage.cpp
)

target_include_directories(networking
  PUBLIC
    $<INSTALL_INTERFACE:include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if (NETWORKING_EMSCRIPTEN_BUILD)
  target_link_libraries(networking
    PRIVATE
      websocket.js
    PUBLIC
      nlohmann_json::nlohmann_json
  )
else()
  find_package(Boost 1.72 COMPONENTS system REQUIRED)
  target_link_libraries(networking
    PRIVATE
      ${Boost_LIBRARIES}
    PUBLIC
      nlohmann_json::nlohmann_json
  )
  target_include_directories(networking
    PRIVATE
      ${Boost_INCLUDE_DIR}
  )
endif()

set_target_properties(networking
                      PROPERTIES
                      LINKER_LANGUAGE CXX
                      CXX_STANDARD 17
)

install(TARGETS networking
  ARCHIVE DESTINATION lib
)

if(BUILD_TESTING)
  add_executable(lobby_test
    test/LobbyTest.cpp
  )

  target_link_libraries(lobby_test
    PRIVATE
      networking
      gtest_main
  )

  add_test(NAME LobbyTest COMMAND lobby_test)

  # Unit Test for GenericMessage.cpp
  add_executable(generic_message_test
    test/GenericMessageTest.cpp
  )

  target_link_libraries(generic_message_test
    PRIVATE
      networking
      gtest_main
  )

  add_test(NAME GenericMessageTest COMMAND generic_message_test)

  # Echo server test (requires Boost)
  if(NOT NETWORKING_EMSCRIPTEN_BUILD)
    add_executable(echo_server_test
      test/EchoServerTest.cpp
    )

    target_link_libraries(echo_server_test
      PRIVATE
        ${Boost_LIBRARIES}
        gtest_main
    )

    target_include_directories(echo_server_test
      PRIVATE
        ${Boost_INCLUDE_DIR}
    )

    add_test(NAME EchoServerTest COMMAND echo_server_test)
  endif()
endif()

