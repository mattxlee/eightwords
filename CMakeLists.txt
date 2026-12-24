cmake_minimum_required(VERSION 3.10)

project(eightwords)

option(BUILD_TEST "Build test program" OFF)

find_package(Threads REQUIRED)
find_package(Iconv REQUIRED)

set(LIB_SRCS ./src/eightwords.cpp ./src/face_converter.cpp)
add_library(eightwords STATIC ${LIB_SRCS})
target_compile_features(eightwords PUBLIC cxx_std_11)
target_include_directories(eightwords PUBLIC ./include)
target_link_libraries(eightwords PUBLIC Iconv::Iconv)

if(BUILD_TEST)
  find_package(unofficial-sqlite3 CONFIG REQUIRED)
  find_package(GTest CONFIG REQUIRED)
  enable_testing()
  set(TEST_SRCS ./test/calendar.cpp ./test/test.cpp)
  add_executable(eightwords_test ${TEST_SRCS})
  target_compile_definitions(eightwords_test
    PRIVATE EIGHTWORDS_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")
  target_link_libraries(
    eightwords_test PRIVATE eightwords Threads::Threads
                            unofficial::sqlite3::sqlite3 GTest::gtest_main)
  add_test(NAME eightwords_test COMMAND eightwords_test)
endif()