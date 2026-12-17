include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.17.0
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

include(GoogleTest)

add_executable(
  unit_tests

  args_test.cpp
  bytes_test.cpp
  bmp_test.cpp
  watermark_test.cpp
  output_test.cpp
)

target_link_libraries(
  unit_tests 
  
  PRIVATE 
    args 
    bytes 
    bmp 
    watermark 
    output
    
    GTest::gtest_main
)

target_compile_definitions(unit_tests PRIVATE PROJECT_ROOT_DIR="${PROJECT_SOURCE_DIR}")

gtest_discover_tests(unit_tests)
