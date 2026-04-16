#include <algorithm>
#include <limits>
#include <unordered_map>
#include <cassert>
#include <unordered_set>
#include "VectorUtils.h"


namespace VectorUtils
{

int GetMinElement(const std::vector<int>& vec)
{
   if(vec.size() == 0) return 0;
   if(vec.size() == 1) return vec[0];
   
   int left = 0;
   int right = vec.size() - 1;
   int mid = left;
   while(vec[left] >= vec[right])
   {
      if(right - left == 1)
      {
         mid = right;
         break;
      }
      mid = (left + right) >> 1;
      
      if((vec[left] == vec[right]) && (vec[mid] == vec[left]))
      {
          int min = vec[left];
          for(int i = left; i <= right; ++i)
             min = min < vec[i] ? min : vec[i];
          return min;
      }

      if(vec[left] < vec[mid])
         left = mid;
      else if(vec[mid] < vec[right])
         right = mid;
   }
   return mid;
}

int GetMaxElement(const std::vector<int>& vec)
{
   if(vec.size() == 0) return 0;
   if(vec.size() == 1) return vec[0];
   
   int left = 0;
   int right = vec.size() - 1;
   int mid = left;
   while(left < right)
   {
      if(right - left == 1)
         return vec[left] < vec[right] ? left : right;
         
      mid = (right + left) >> 1;
      
      if((vec[mid-1] < vec[mid]) && (vec[mid] > vec[mid+1]))
         return mid;
      else if((vec[mid-1] > vec[mid]) && (vec[mid] > vec[mid+1]))
         right = mid;
      else if((vec[mid-1] < vec[mid]) && (vec[mid] < vec[mid+1]))
         left = mid;
      else
      {
         auto max = vec[left];
         auto j = 0;
         for(auto i = left; i <= right; ++i)
            if(max < vec[i])
            {
               max = vec[i];
               j = i;
            }
         return j;
      }
   }
   return mid;
}

namespace
{
int partit(std::vector<int>& vec, int left, int right)
{
   if(left >= right) return left;
   
   int pivot = vec[right];
   int placeToSwapInto = left;
   for(int i = left; i <= right; ++i)
      if((vec[i] < pivot) && (placeToSwapInto != i))
         std::swap(vec[placeToSwapInto++], vec[i]);
   std::swap(vec[placeToSwapInto], vec[right]);
   return placeToSwapInto;
}
}

int FindMajority(std::vector<int>& vec)
{
   if(vec.size() <= 2) return 0;
   int left = 0;
   int right = vec.size() - 1;
   int mid = vec.size() >> 1;
   
   int pivotI = partit(vec, left, right);
   while(mid != pivotI)
   {
      if(pivotI > mid)
      {
         right = pivotI - 1;
         pivotI = partit(vec, left, right);
      }
      else
      {
         left = pivotI + 1;
         pivotI = partit(vec, left, right);
      }
   }
   return vec[pivotI];
}

int FindMajorityV2(std::vector<int>& vec)
{
   int count = 0;
   int majority = vec[0];
   for(int j = 0; j < vec.size(); ++j)
   {
      if(vec[j] == majority) ++count;
      else --count;
      
      if(count == 0)
      {
         majority = vec[j];
         count = 1;
      }
   }
   return majority;
}


int GetMinChangeCount(int total, const std::vector<int>& coins)
{
   int counts[total + 1];
   counts[0] = 0;
   
   for(int sum = 1; sum <= total; ++sum)
   {
      int minCoinsCount = std::numeric_limits<int>::max();
      for(int i = 0; i < coins.size(); ++i)
      {
         auto remain = sum - coins[i];
         if((remain >= 0) && (minCoinsCount > counts[remain]))
            minCoinsCount = counts[remain];
      }
      
      if(minCoinsCount < std::numeric_limits<int>::max())
         counts[sum] = minCoinsCount + 1;
      else
         counts[sum] = std::numeric_limits<int>::max();
   }
   
   return counts[total];
}


namespace
{
int getRight1(int num)
{
   int i = 0;
   while(((num & 1) == 0) && (i < 32))
   {
      num = num >> 1;
      ++i;
   }
   return i;
}
}//namespace

std::pair<int, int> GetTwoNumbersWithoutDuplicates(const std::vector<int>& nums)
{
   int totalXor = 0;
   std::for_each(nums.begin(), nums.end(),
      [&totalXor](auto num){  totalXor ^= num; });
   int i = getRight1(totalXor);
   auto isBit1 = [&i](int num){
      auto res = num >> i;
      return (res & 1) == 1;
   };
   std::pair<int, int> result = std::make_pair(0, 0);
   std::for_each(nums.begin(), nums.end(), [&totalXor, &result, &isBit1, &i](auto num){
      if(isBit1(num))
         result.first ^= num;
      else
         result.second ^= num;
   });
   return result;
}


double FindMedianSortedArrays(const std::vector<int>& nums1,
   const std::vector<int>& nums2)
{
   if((nums1.size() == 0) && (nums2.size() == 0)) return 0;

   const auto totalSize = nums1.size() + nums2.size();
   std::vector<int> merged;
   merged.reserve(totalSize);

   size_t i = 0;
   size_t j = 0;

   while((i < nums1.size()) && (j < nums2.size()))
   {
      if(nums1[i] < nums2[j])
         merged.push_back(nums1[i++]);
      else
         merged.push_back(nums2[j++]);
   }
   while(i < nums1.size())
      merged.push_back(nums1[i++]);
   while(j < nums2.size())
      merged.push_back(nums2[j++]);

   const size_t middleIndex = (totalSize >> 1) - 1;
   if(totalSize % 2 == 1)
      return merged[middleIndex + 1];
   else
      return static_cast<double>(merged[middleIndex] + merged[middleIndex + 1]) / 2;
}

int ThreeSumClosest(std::vector<int>& nums, int target)
{
   std::sort(nums.begin(), nums.end());

   int closestSum = 0;
   int lastDistance = std::numeric_limits<int>::max();
   for(int i = 0; i < nums.size(); ++i)
   {
      const auto firstVal = nums[i];
      int j = i + 1;
      int k = nums.size() - 1;
      while((j < k))
      {
         const auto sum = firstVal + nums[j] + nums[k];
         const auto distance = sum - target;
   
         if(distance == 0)
            return sum;
         else if(std::abs(distance) < lastDistance)
         {
            closestSum = sum;
            lastDistance = std::abs(distance);
         }

         if(distance < 0)
            ++j;
         else
            --k;
      }
      return closestSum;
   }
}

}//namespace VectorUtils