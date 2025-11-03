set(CMAKE_CXX_STANDARD 23)

add_executable(genericMessageDemo
  GenericMessageDemo.cpp
)

target_link_libraries(genericMessageDemo
  PRIVATE
    messages
)
