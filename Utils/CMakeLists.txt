cmake_minimum_required(VERSION 4.3)

add_library(Utils)

set_target_properties(Utils PROPERTIES LINKER_LANGUAGE CXX)

target_compile_options(Utils PRIVATE 
    -Wall 
    -Wextra 
    -Wpedantic
    -Wunreachable-code
)

target_sources(Utils
    PUBLIC
        FILE_SET HEADERS
        FILES
           NumberUtils.h
           VectorUtils.h
    PRIVATE
        NumberUtils.cpp
        VectorUtils.cpp
)