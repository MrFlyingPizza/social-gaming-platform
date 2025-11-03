set(CMAKE_CXX_STANDARD 23)

add_library(lobby
    src/Lobby.cpp
)

target_include_directories(lobby
  PUBLIC
    $<INSTALL_INTERFACE:include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

add_executable(lobbyTest
  test/LobbyTest.cpp
)

target_link_libraries(lobbyTest
  PRIVATE
    lobby
    gtest_main
)

add_test(LobbyTest lobbyTest)