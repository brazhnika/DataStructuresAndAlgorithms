#include <gtest/gtest.h>
#include <cassert>
#include <iostream>
#include <vector>

#include "LinkedList.h"
#include "TestData.h"


namespace testing
{

namespace
{

template<typename T>
void compare(const linkedList::LinkedList<T>& list, const std::vector<T>& vec)
{
    int i = 0;
    for(auto elem : list)
       ASSERT_EQ(vec[i++], elem);
    
    ASSERT_EQ(vec.size(), i);
}

template<typename T>
void runSortingTest(std::vector<TestVectorData<T>> testDatas)
{
    for(auto& testData : testDatas)
    {
        linkedList::LinkedList<T> list(testData.data);
        list.sort();
        compare(list, testData.sortedData);
    }
}

}// namespace


TEST(LinkedListTests, SortTest)
{
    runSortingTest(GetTestData<int>());
    runSortingTest(GetTestData<double>());
}

TEST(LinkedListTests, MergeTest)
{
    struct Data
    {
        std::vector<int> left;
        std::vector<int> right;
        std::vector<int> expected;
    };
   
    std::vector<Data> tests = {
        { 
           {6, 2,  10 , 22, 66},
           {7, 222, 12, 6, 33, 11},
           {2, 6, 6, 7, 10, 11, 12, 22, 33, 66, 222}
        }, 
        {
           {3, 0,  -1 , 10, 14},
           {19, 12, 0, -6, -33, 11},
           {-33, -6, -1, 0, 0, 3, 10, 11, 12, 14, 19}
        }
    };
   
    for(auto& elem : tests)
    {
        linkedList::LinkedList<int> leftList(elem.left);
        linkedList::LinkedList<int> rightList(elem.right);
        leftList.merge(rightList);
        compare(leftList, elem.expected);
    }
}


TEST(LinkedListTests, LoopTest)
{
    struct TestData
    {
        std::vector<int> data;
        int loopId;
        bool result;
    };
   
    std::vector<TestData> testData =
    {
        { {}, -1, false},
        { {2}, -1, false},
        { {2, 3, 4, 5}, -1, false},
        { {4, 22, 12, 44, 55, 11, 10, 3, 6, 2, 1, 7, 8, 2}, 0, true},
        { {4, 22, 12, 44, 55, 11, 10, 3, 6, 2, 1, 7, 8, 2}, 1, true},
        { {4, 22, 12, 44, 55, 11, 10, 3, 6, 2, 1, 7, 8, 2}, 5, true},
        { {4, 22, 12, 44, 55, 11, 10, 3, 6, 2, 1, 7, 8, 2}, 13, true},
        { {4, 42, 65, 2, 22, 12, 44, 55, 11, 10, 3, 6, 2, 1, 7, 8, 2}, 10, true},
    };
   
    for(auto& elem : testData)
    {
        linkedList::LinkedList<int> list(elem.data);      
        if(elem.loopId >= 0)
        {
           list.loopWith(elem.loopId);
           ASSERT_TRUE(list.IsLooped());
        }
      
        const auto actualLoopLength = list.getLoopLength();
        int loopEntryVal;
        const auto gotLoopEntry = list.getLoopEntry(loopEntryVal);
        if(elem.result)
        {
           ASSERT_EQ(actualLoopLength, elem.data.size() - elem.loopId);
           ASSERT_TRUE(gotLoopEntry);
           ASSERT_EQ(loopEntryVal, elem.data[elem.loopId]);
        }
        else
        {
           ASSERT_EQ(0, actualLoopLength);
           ASSERT_FALSE(gotLoopEntry);
        }
    }
}

}//namespace testing