cmake_minimum_required(VERSION 4.3)

add_library(Sorting)

set_target_properties(Sorting PROPERTIES LINKER_LANGUAGE CXX)

target_compile_options(Sorting PRIVATE 
    -Wall 
    -Wextra 
    -Wpedantic
    -Wunreachable-code
    -fsanitize=address
)

target_sources( Sorting
   PUBLIC
      FILE_SET HEADERS
      FILES
         bubbleSort.h
         bucketSort.h
         coctailSort.h
         countingSort.h
         heapSort.h
         insertionSort.h
         mergeSort.h
         quickSort.h
         radixSort.h
         selectionSort.h
)