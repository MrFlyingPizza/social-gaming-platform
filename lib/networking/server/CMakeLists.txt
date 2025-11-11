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
    sg_parser
)

install(TARGETS networking
  ARCHIVE DESTINATION lib
)
