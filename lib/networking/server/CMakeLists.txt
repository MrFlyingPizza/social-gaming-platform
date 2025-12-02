set(CMAKE_CXX_STANDARD 23)

add_subdirectory(test)

add_library(networking
  src/Listener.cpp
  src/Server.cpp
  src/HttpSession.cpp
)

target_include_directories(networking
  PUBLIC
    $<INSTALL_INTERFACE:include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

find_package(Boost 1.72 REQUIRED)

target_link_libraries(networking
  PRIVATE
    Boost::boost
    session
    lobby
    messages
    sg_logic
)

install(TARGETS networking
  ARCHIVE DESTINATION lib
)

# ================== Tests ==================

# SessionId Test
add_executable(sessionIdTest
  test/SessionIdTest.cpp
)

target_link_libraries(sessionIdTest
  PRIVATE
    networking
    gtest_main
)

add_test(SessionIdTest sessionIdTest)

# Server Test
add_executable(serverTest
  test/ServerTest.cpp
)

target_link_libraries(serverTest
  PRIVATE
    networking
    gtest_main
)

add_test(ServerTest serverTest)

# Listener Test
add_executable(listenerTest
  test/ListenerTest.cpp
)

target_link_libraries(listenerTest
  PRIVATE
    networking
    gtest_main
)

add_test(ListenerTest listenerTest)

# Session Test
add_executable(sessionTest
  test/SessionTest.cpp
)

target_link_libraries(sessionTest
  PRIVATE
    networking
    gtest_main
)

add_test(SessionTest sessionTest)

# HttpSession Test
add_executable(httpSessionTest
  test/HttpSessionTest.cpp
)

target_link_libraries(httpSessionTest
  PRIVATE
    networking
    gtest_main
)

add_test(HttpSessionTest httpSessionTest)
