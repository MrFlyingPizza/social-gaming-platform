set(CMAKE_CXX_STANDARD 23)

add_library(networking
  src/Session.cpp
  src/Listener.cpp
  src/Server.cpp
)

target_include_directories(networking
  PUBLIC
    $<INSTALL_INTERFACE:include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

find_package(Boost 1.72 COMPONENTS system REQUIRED)

target_link_libraries(networking
  PRIVATE
    ${Boost_LIBRARIES}
    lobby
    messages
)

install(TARGETS networking
  ARCHIVE DESTINATION lib
)
