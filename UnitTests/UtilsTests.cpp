#include <vector>
#include <iostream>
#include <algorithm>
#include <gtest/gtest.h>
#include "NumberUtils.h"
#include "VectorUtils.h"

#include "TestData.h"

namespace UtilityTests
{

using namespace NumberUtils;

TEST(NumbersTests, TestRecursiveSum)
{
    auto getSum = [](int N)
    {
        int sum = 0;
        for(int i = 1; i <= N; ++i) sum += i;
        return sum;
    };

    for(int i = 0; i < 50; ++i)
        ASSERT_EQ(getSum(i), GetSumRecursive(i));
    
    for(int i = 0; i < 30; ++i)
        ASSERT_EQ(GetFibonnachi(i), GetFibonnachiRecursive(i));
}


TEST(NumbersTests, GetNumberOfOnesInBinaryRepresentationTest)
{
   ASSERT_EQ(6, GetNumberOfOnesInBinaryRepresentation(63));
   ASSERT_EQ(7, GetNumberOfOnesInBinaryRepresentation(-63));
   ASSERT_EQ(4, GetNumberOfOnesInBinaryRepresentation(51));
   ASSERT_EQ(5, GetNumberOfOnesInBinaryRepresentation(-51));
}


TEST(NumbersTests, IsPowerOfTwoTest)
{
   ASSERT_TRUE(IsPowerOfTwo(4) && IsPowerOfTwo(8) && IsPowerOfTwo(16) && IsPowerOfTwo(32)
       && IsPowerOfTwo(64) && IsPowerOfTwo(128) && IsPowerOfTwo(256) && IsPowerOfTwo(512)
       && IsPowerOfTwo(1024));
    
   ASSERT_TRUE(!IsPowerOfTwo(5) && !IsPowerOfTwo(9) && !IsPowerOfTwo(19) && !IsPowerOfTwo(41)
       && !IsPowerOfTwo(80) && !IsPowerOfTwo(170) && !IsPowerOfTwo(400) && !IsPowerOfTwo(900)
       && !IsPowerOfTwo(1100));
}


TEST(NumbersTests, GetDifferenceInBinaryRepresentationTest)
{
   ASSERT_EQ(3, GetDifferenceInBinaryRepresentation(15, 55));
   ASSERT_EQ(4, GetDifferenceInBinaryRepresentation(-15, 55));
   ASSERT_EQ(4, GetDifferenceInBinaryRepresentation(13, 56));
   ASSERT_EQ(5, GetDifferenceInBinaryRepresentation(-13, 56));
}

TEST(NumbersTests, PowsTest)
{
   ASSERT_EQ(4, Pow(2, 2));
   ASSERT_EQ(0, Pow(0, 2));
   ASSERT_EQ(1, Pow(0, 0));
   ASSERT_EQ(225, Pow(15, 2));
   ASSERT_EQ(0.5, Pow(2, -1));
   ASSERT_EQ(0.25, Pow(2, -2));
   ASSERT_EQ(81, Pow(3, 4));
   ASSERT_EQ(10000, Pow(10, 4));
}


TEST(NumbersTests, BinaryRepresentationTest)
{
    ASSERT_EQ("0", PrintBinaryRepresentationForPositive(0));
    ASSERT_EQ("1", PrintBinaryRepresentationForPositive(1));
    ASSERT_EQ("1010", PrintBinaryRepresentationForPositive(10));
    ASSERT_EQ("10000", PrintBinaryRepresentationForPositive(16));
    ASSERT_EQ("11111", PrintBinaryRepresentationForPositive(31));
    ASSERT_EQ("11100110", PrintBinaryRepresentationForPositive(230));    
}

using namespace VectorUtils;

TEST(NumbersTests, MajorityTest)
{
   std::vector<int> vec{13, 7, 13, 9, 13, 11, 12, 13, 13, 13, 13, 13, 13, 13, 13, 13, 8, 7, 13, 2, 1};
   ASSERT_EQ(13, FindMajority(vec));
   ASSERT_EQ(13, FindMajorityV2(vec));
    
   vec = {6, 7, 6, 9, 6, 6, 12, 6, 14, 6, 6, 16, 15, 14, 8, 7, 6, 6, 6, 6, 6, 6};
   ASSERT_EQ(6, FindMajority(vec));
   ASSERT_EQ(6, FindMajorityV2(vec));
}

TEST(SortingTests, MedianTest)
{
   ASSERT_EQ(3, FindMedianSortedArrays({2,6}, {3}));
   ASSERT_EQ(8, FindMedianSortedArrays({2, 5, 6, 13, 15, 17}, {3, 5, 10, 14}));
}

TEST(SortingTests, SumTest)
{
    std::vector<int> vec{-4,2,2,3,3,3};
    ThreeSumClosest(vec, 0);
}

}//namespace NumbersTest