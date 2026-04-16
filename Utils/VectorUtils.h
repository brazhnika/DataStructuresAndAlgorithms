#pragma once
#include <vector>

namespace VectorUtils
{

int GetMinElement(const std::vector<int>& vec);
int GetMaxElement(const std::vector<int>& vec);

int FindMajority(std::vector<int>& vec);
int FindMajorityV2(std::vector<int>& vec);

int GetMinChangeCount(int total, const std::vector<int>& coins);

// Imput array must contain numbers, where each one has
// a duplicate one, except for only two of them, then function
// will return these pair of numbers without duplicates.
std::pair<int, int> GetTwoNumbersWithoutDuplicates(const std::vector<int>& nums);

// Takes two sorted arrays and finds a median value as these arrays are one.
double FindMedianSortedArrays(const std::vector<int>& nums1, const std::vector<int>& nums2);

// For a given target "target" value finds three distict array indexes i!=j!=k so
// nums[i] + nums[j] + nums[k] is closest to "target"
int ThreeSumClosest(std::vector<int>& nums, int target);

}//namespace VectorUtils