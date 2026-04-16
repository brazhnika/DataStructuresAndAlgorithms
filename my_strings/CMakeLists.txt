cmake_minimum_required(VERSION 4.3)

add_library(MyStrings)

set_target_properties(MyStrings PROPERTIES LINKER_LANGUAGE CXX)

target_compile_options(MyStrings PRIVATE 
    -Wall 
    -Wextra 
    -Wpedantic
    -Wunreachable-code
)

target_sources(MyStrings
   PUBLIC
      FILE_SET HEADERS
      FILES
        my_strings.h
    PRIVATE
        my_strings.cpp    
)