#pragma once
#include <vector>

namespace sorting
{

template<typename T>
void SelectionSort(std::vector<T>& vec)
{
   using SizeT = typename std::vector<T>::size_type;
   for(SizeT i = 0; i < vec.size(); ++i)
   {
      SizeT minIndex = i;
      for(SizeT j = i; j < vec.size(); ++j)
         if(vec[j] < vec[minIndex])
            minIndex = j;
      if(i != minIndex)
         std::swap(vec[i], vec[minIndex]);
   }
}

}//namespace sorting

