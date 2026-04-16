#pragma once
#include <vector>

namespace sorting
{

template<typename T>
void BubbleSort(std::vector<T>& vec)
{
    for(size_t i = 0; i < vec.size(); ++i)
    {
        bool swapped = false;
        for(size_t j = 0; j < vec.size() - i - 1; ++j)
        {
            if(vec[j] > vec[j+1])
            {
                swapped = true;
                std::swap(vec[j], vec[j+1]);
            }
        }
        if(!swapped) return;
    }
}

}//namespace sorting
