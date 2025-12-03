set(CMAKE_CXX_STANDARD 23)

add_subdirectory(test)

add_library(session
  src/Session.cpp
)

target_include_directories(session
  PUBLIC
    $<INSTALL_INTERFACE:include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

find_package(Boost 1.72 REQUIRED)

target_link_libraries(session
  PRIVATE
    Boost::boost
    messages
    sg_logic
)

install(TARGETS session
  ARCHIVE DESTINATION lib
)
