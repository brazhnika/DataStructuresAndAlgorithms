#pragma once
#include <vector>
#include <algorithm>
#include <cmath>
#include "insertionSort.h" 

namespace sorting
{

template<typename T>
void BucketSort(std::vector<T>& vec)
{
   if (vec.size() <= 1) return;
   
   auto minV = std::min_element(vec.begin(), vec.end());
   auto maxV = std::max_element(vec.begin(), vec.end());
   
   using SizeT = typename std::vector<T>::size_type;
   SizeT bucketsCount = vec.size();
   std::vector<std::vector<T>> buckets(bucketsCount);
   
   double koeff = static_cast<double>(vec.size()) / (*maxV - *minV + 1);
   auto getFormattedElem = [&minV, &koeff](T elem)
   {
      return static_cast<T>(std::floor((elem - *minV) * koeff));
   };
   
   for(const auto& elem : vec)
   {
      auto index = getFormattedElem(elem);
      buckets[index].push_back(elem);
   }
   
   SizeT i = 0;
   for(auto& bucket : buckets)
   {
      InsertionSort(bucket);
      for(auto& elem : bucket)
         vec[i++] = elem;
   }
}

}//namespace sorting
