cmake_minimum_required(VERSION 3.24)
project(SocialGamingPlatform LANGUAGES C CXX)

# Make libraries build with -fPIC by default (for PIE-safe linking)
# Avoid "PIE vs. non-PIC mismatch at link time" errors
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(PACKAGE_NAME SocialGamingPlatform)
set(PACKAGE_VERSION 0.3)
set(PACKAGE_STRING "${PACKAGE_NAME} ${PACKAGE_VERSION}")
# set(PACKAGE_BUGREPORT "wsumner@sfu.ca")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -fno-rtti")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")

include(cmake/CPM.cmake)
include(FetchContent)

if (CMAKE_SYSTEM_NAME STREQUAL Emscripten)
  set(NETWORKING_EMSCRIPTEN_BUILD ON)
  set(CMAKE_CXX_FLAGS_DEBUG
      "-O0 -g -fno-omit-frame-pointer"
  )
else()
  set(NETWORKING_EMSCRIPTEN_BUILD OFF)
  set(CMAKE_CXX_FLAGS_DEBUG
      "-O0 -g -fsanitize=address,undefined -fno-omit-frame-pointer"
  )
endif()

option(ENABLE_FTXUI_CLIENT   "Build the FTXUI client" ON)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

if(BUILD_TESTING)
  enable_testing()
endif()

add_subdirectory(lib)
add_subdirectory(tools)

# ================== Formatting with clang-format ==================
find_program(CLANG_FORMAT_EXE NAMES clang-format)

if(CLANG_FORMAT_EXE)
  # Collect all source files
  file(GLOB_RECURSE ALL_SOURCE_FILES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/*.cpp
    ${CMAKE_SOURCE_DIR}/*.h
  )
  # Add a target to format all files
  add_custom_target(format
    COMMAND ${CLANG_FORMAT_EXE} -i ${ALL_SOURCE_FILES}
    COMMENT "Formatting code with clang-format"
    VERBATIM
  )

  # Add a target to check if formatting is needed (useful for CI)
  add_custom_target(format-check
    COMMAND ${CLANG_FORMAT_EXE} --dry-run --Werror ${ALL_SOURCE_FILES}
    COMMENT "Checking code format with clang-format"
    VERBATIM
  )
else()
  message(WARNING "clang-format not found! Install it to enable code formatting.")
endif()