cmake_minimum_required(VERSION 4.3)

project(DSA)

add_executable(DSA)

add_subdirectory(Sorting)
add_subdirectory(Lists)
add_subdirectory(my_strings)
add_subdirectory(Queue)
add_subdirectory(Utils)

target_compile_options(DSA PRIVATE 
    -Wall 
    -Wextra 
    -Wpedantic
    -Wunreachable-code
    -O2 
)

enable_testing()

find_package(GTest CONFIG REQUIRED)

target_sources( DSA
   PRIVATE
      ./UnitTests/LinkedListTests.cpp   
      ./UnitTests/MyStringsTests.cpp   
      ./UnitTests/SortsTests.cpp
      ./UnitTests/QueueTests.cpp
      ./UnitTests/TestData.h
      ./UnitTests/UtilsTests.cpp
)

target_link_libraries(DSA
   PUBLIC
      GTest::gtest GTest::gmock gtest_main 
    PRIVATE
      Sorting
      MyStrings
      LinkedList
      Queue
      Utils
)
include(GoogleTest)
gtest_discover_tests(DSA)