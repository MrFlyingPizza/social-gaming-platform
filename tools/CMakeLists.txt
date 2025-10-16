
if (NETWORKING_EMSCRIPTEN_BUILD)
  message("Skipping server and NCurses client under emscripten build.")
else()
  add_subdirectory(server)
  add_subdirectory(networking)
  add_subdirectory(web-client)
endif()

if (ENABLE_FTXUI_CLIENT)
  add_subdirectory(client-ftxui)
endif()

add_subdirectory(logic)