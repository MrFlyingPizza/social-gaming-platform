
add_library(networking
  src/Session.cpp
  src/Listener.cpp
  src/Server.cpp
  src/Client.cpp
  src/Lobby.cpp
)

target_include_directories(networking
  PUBLIC
    $<INSTALL_INTERFACE:include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

if(POLICY CMP0167)
  cmake_policy(SET CMP0167 NEW)
endif()

find_package(Boost 1.72 COMPONENTS system REQUIRED)
target_link_libraries(networking
  PRIVATE
    ${Boost_LIBRARIES}
)

target_include_directories(networking
  PRIVATE
    ${Boost_INCLUDE_DIR}
)

set_target_properties(networking
                      PROPERTIES
                      LINKER_LANGUAGE CXX
                      CXX_STANDARD 23
)

install(TARGETS networking
  ARCHIVE DESTINATION lib
)

add_executable(lobby_test
  test/LobbyTest.cpp
)

target_link_libraries(lobby_test
  PRIVATE
    networking
    gtest_main
)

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
