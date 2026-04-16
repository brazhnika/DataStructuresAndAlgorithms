cmake_minimum_required(VERSION 4.3)

add_library(LinkedList)

set_target_properties(LinkedList PROPERTIES LINKER_LANGUAGE CXX)

target_compile_options(LinkedList PRIVATE 
    -Wall 
    -Wextra 
    -Wpedantic
    -Wunreachable-code
    -fsanitize=address
#    -O2 
)

target_sources(LinkedList
   PUBLIC
      FILE_SET HEADERS
      FILES
        LinkedList.h
    PRIVATE
        LinkedList.inl
)