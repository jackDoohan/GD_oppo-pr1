cmake_minimum_required(VERSION 3.14)
project(pr1 LANGUAGES CXX)

if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Библиотека с классами программы: ей пользуются и программа, и тесты.
add_library(file_core
  src/file_record.cpp
  src/file_line_parser.cpp
  src/file_repository.cpp
  src/file_service.cpp)
target_include_directories(file_core PUBLIC include)
if(MSVC)
  target_compile_options(file_core PUBLIC /utf-8)
endif()

# Основная программа.
add_executable(pr1oppo pr1oppo.cpp)
target_link_libraries(pr1oppo PRIVATE file_core)

# Файл товарища из обмена патчами (собирается отдельно, как раньше).
add_executable(pr1_kashubsky pr1_kashubsky.cpp)

# Модульные тесты на GoogleTest.
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(file_tests
  tests/file_record_tests.cpp
  tests/file_line_parser_tests.cpp
  tests/file_repository_tests.cpp
  tests/file_service_tests.cpp)
target_link_libraries(file_tests PRIVATE file_core GTest::gtest_main)

include(GoogleTest)
add_test(NAME file_tests COMMAND file_tests)
