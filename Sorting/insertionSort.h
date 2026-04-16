#pragma once
#include <vector>

namespace sorting
{

template<typename T>
void InsertionSort(std::vector<T>& vec)
{
    for(size_t i = 1; i < vec.size(); ++i)
    {
        int j = i - 1;
        while((j >= 0) && (vec[j] > vec[j+1]))
        {
            std::swap(vec[j], vec[j+1]);
            --j;
        }
    }
}
}//namespace sorting
