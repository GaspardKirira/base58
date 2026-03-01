cmake_minimum_required(VERSION 3.20)
project(base58 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(base58 INTERFACE)
add_library(base58::base58 ALIAS base58)

target_include_directories(base58 INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

if (MSVC)
  target_compile_options(base58 INTERFACE /W4 /permissive-)
else()
  target_compile_options(base58 INTERFACE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
enable_testing()

add_executable(base58_basic_test tests/test_basic.cpp)
target_link_libraries(base58_basic_test PRIVATE base58::base58)
add_test(NAME base58.basic COMMAND base58_basic_test)
