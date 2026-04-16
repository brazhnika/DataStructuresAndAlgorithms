#pragma once
#include <vector>

namespace sorting
{


namespace
{
template<typename T>   
void countingSortForRadixSort(std::vector<T>& vec, int exp)
{
   if (vec.empty())
      return;
   
   auto getDigit = [&exp](const T& elem) { return (elem / exp) % 10; };
   
   auto size = vec.size();
   std::vector<T> countVec(10, 0);
   for(const auto& elem: vec)
   {
      ++(countVec[getDigit(elem)]);
   }

   for(size_t i = 1; i < countVec.size(); ++i)
      countVec[i] += countVec[i-1];

   std::vector<T> result(size, 0);
   for(int i = size - 1; i >= 0; --i)
   {
      const auto digit = getDigit(vec[i]);
      result[countVec[digit] - 1] = vec[i];
      --countVec[digit];
   }
   vec.swap(result);
}
} // namespace

template<typename T>
void RadixSort(std::vector<T>& vec)
{
   if(vec.empty()) return;
   
   const auto maxElement = std::max_element(vec.begin(), vec.end());

   for(int exp = 1; *maxElement / exp > 0; exp *= 10)
      countingSortForRadixSort(vec, exp);
}

}//namespace sorting