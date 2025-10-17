add_executable(generic_message_demo
  GenericMessageDemo.cpp
)

target_link_libraries(generic_message_demo
  PRIVATE
    networking
)

set_target_properties(generic_message_demo
  PROPERTIES
    CXX_STANDARD 17
)
