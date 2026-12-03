add_executable(test EXCLUDE_FROM_ALL test.cpp)
target_link_libraries(test PRIVATE libapfs)
target_include_directories(test PRIVATE "../include/")
target_compile_options(test PRIVATE -fno-access-control)

if(NOT APPLE)
  message(STATUS "Skipping tests: APFS tests require macOS")
  return()
endif()

include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.13.0
  GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(googletest)

file(GLOB test_sources CONFIGURE_DEPENDS "*.cpp")
list(REMOVE_ITEM test_sources "${CMAKE_CURRENT_SOURCE_DIR}/test.cpp")

add_executable(tests ${test_sources})

if(NOT MSVC)
  target_compile_options(tests PRIVATE -Wno-multichar)
endif()

target_include_directories(tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "../include/")

target_link_libraries(tests PRIVATE GTest::gtest_main libapfs)