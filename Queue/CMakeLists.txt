cmake_minimum_required(VERSION 4.3)

add_library(Queue)

set_target_properties(Queue PROPERTIES LINKER_LANGUAGE CXX)

target_compile_options(Queue PRIVATE 
    -Wall 
    -Wextra 
    -Wpedantic
    -Wunreachable-code
)

target_sources(Queue
   PUBLIC
      FILE_SET HEADERS
      FILES
        QueueImplViaTwoStacks.h
)