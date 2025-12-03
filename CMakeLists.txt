set(CPM_PACKAGE_LOCK_PATH "${CMAKE_BINARY_DIR}/cpm-lock.cmake")
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/CPM.cmake)

cmake_minimum_required(VERSION 3.31)
project(SocialGamingPlatform LANGUAGES C CXX)

# Make libraries build with -fPIC by default (for PIE-safe linking)
# Avoid "PIE vs. non-PIC mismatch at link time" errors
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(PACKAGE_NAME SocialGamingPlatform)
set(PACKAGE_VERSION 0.3)
set(PACKAGE_STRING "${PACKAGE_NAME} ${PACKAGE_VERSION}")
# set(PACKAGE_BUGREPORT "wsumner@sfu.ca")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")

include(cmake/CPM.cmake)
include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/releases/download/v1.17.0/googletest-1.17.0.tar.gz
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
    ${CMAKE_SOURCE_DIR}/lib/*.cpp
    ${CMAKE_SOURCE_DIR}/lib/*.h
    ${CMAKE_SOURCE_DIR}/tools/*.cpp
    ${CMAKE_SOURCE_DIR}/tools/*.h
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