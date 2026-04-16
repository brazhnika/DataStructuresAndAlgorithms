
#include <gtest/gtest.h>
#include <iostream>
#include <unordered_map>
#include <unordered_set>

#include "bubbleSort.h"
#include "bucketSort.h"
#include "insertionSort.h"
#include "quickSort.h"
#include "heapSort.h"
#include "mergeSort.h"
#include "coctailSort.h"
#include "countingSort.h"
#include "selectionSort.h"
#include "radixSort.h"

#include "TestData.h"

namespace testing
{

namespace
{
    template<typename T>
    void checkAreEqual(const std::vector<T>& actual, const std::vector<T>& expected)
    {
        ASSERT_EQ(expected.size(), actual.size());

        for(size_t i = 0; i < actual.size(); ++i)
            ASSERT_EQ(expected[i], actual[i]);
    }

    enum class NegativeValues
    {
        DoesSupport,
        DoesNotSupport   
    };

    template<typename T>
    void testSorting(std::function<void(std::vector<T>&)> sortFn,
        NegativeValues negativesState = NegativeValues::DoesSupport)
    {
        for(auto& testData : GetTestData<T>())
        {
            if((negativesState == NegativeValues::DoesNotSupport) && (testData.data.size() > 1))
            {
                auto minElem = std::min_element(testData.data.begin(), testData.data.end());
                if(*minElem < 0)
                    continue;
            }
            sortFn(testData.data);
            checkAreEqual(testData.data, testData.sortedData);
        }
    }
}

TEST(SortingTests, BubbleSortTest)
{
    testSorting<int>([](std::vector<int>& vec){ sorting::BubbleSort(vec);});
    testSorting<double>([](std::vector<double>& vec){ sorting::BubbleSort(vec);});
}

TEST(SortingTests, BucketSortTest)
{
    testSorting<int>([](std::vector<int>& vec){ sorting::BucketSort(vec);});
    testSorting<double>([](std::vector<double>& vec){ sorting::BucketSort(vec);});
}

TEST(SortingTests, CoctailSortTest)
{
    testSorting<int>([](std::vector<int>& vec){ sorting::CoctailSort(vec);});
    testSorting<double>([](std::vector<double>& vec){ sorting::CoctailSort(vec);});
}

TEST(SortingTests, CountingSortTest)
{
    testSorting<int>([](std::vector<int>& vec){ sorting::CountingSort(vec);});
}

TEST(SortingTests, HeapSortTest)
{
    testSorting<int>([](std::vector<int>& vec){ sorting::HeapSort(vec);});
    testSorting<double>([](std::vector<double>& vec){ sorting::HeapSort(vec);});   
}

TEST(SortingTests, InsertionSortTest)
{
    testSorting<int>([](std::vector<int>& vec){ sorting::InsertionSort(vec);});
    testSorting<double>([](std::vector<double>& vec){ sorting::InsertionSort(vec);});
}

TEST(SortingTests, MergeSortTest)
{
    testSorting<int>([](std::vector<int>& vec){ sorting::MergeSort(vec);});
    testSorting<double>([](std::vector<double>& vec){ sorting::MergeSort(vec);});   
}

TEST(SortingTests, QuickSortTest)
{
    testSorting<int>([](std::vector<int>& vec){ sorting::QuickSort(vec);});
    testSorting<double>([](std::vector<double>& vec){ sorting::QuickSort(vec);});    
}

TEST(SortingTests, RadixSortTest)
{
    testSorting<int>([](std::vector<int>& vec){ sorting::RadixSort(vec);}, NegativeValues::DoesNotSupport);
}

TEST(SortingTests, SelectionSortTest)
{
    testSorting<int>([](std::vector<int>& vec){ sorting::SelectionSort(vec);});
    testSorting<double>([](std::vector<double>& vec){ sorting::SelectionSort(vec);});        
}



}//namespace testing