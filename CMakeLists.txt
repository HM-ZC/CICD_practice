cmake_minimum_required(VERSION 3.20)

project(hello
  VERSION 1.0.0
  DESCRIPTION "C++ CI/CD example with CMake + CTest + CPack + GitHub Actions"
  LANGUAGES CXX
)

include(GNUInstallDirs)
include(CTest)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Library
add_library(hello_lib
  src/greet.cpp
)
target_include_directories(hello_lib
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_compile_features(hello_lib PUBLIC cxx_std_17)

# Warnings (lightweight, cross-platform)
if (MSVC)
  target_compile_options(hello_lib PRIVATE /W4 /permissive-)
else()
  target_compile_options(hello_lib PRIVATE -Wall -Wextra -Wpedantic)
endif()

# App
add_executable(hello_app src/main.cpp)
target_link_libraries(hello_app PRIVATE hello_lib)

# ---- Tests ----
if (BUILD_TESTING)
  add_executable(test_greet tests/test_greet.cpp)
  target_link_libraries(test_greet PRIVATE hello_lib)

  add_test(NAME greet_returns_expected COMMAND test_greet)
endif()

# ---- Install ----
install(TARGETS hello_app hello_lib
  EXPORT helloTargets
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

# ---- CPack (packaging) ----
set(CPACK_PACKAGE_NAME "hello")
set(CPACK_PACKAGE_VENDOR "ExampleOrg")
set(CPACK_PACKAGE_CONTACT "dev@example.com")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_DESCRIPTION}")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")

# Make output filenames consistent across OS
set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}")

# Generators:
# - ZIP everywhere
# - TGZ on Unix
# - WIX on Windows could be added, but requires extra tooling; keep it simple.
set(CPACK_GENERATOR "ZIP")
if (UNIX)
  list(APPEND CPACK_GENERATOR "TGZ")
endif()

include(CPack)
