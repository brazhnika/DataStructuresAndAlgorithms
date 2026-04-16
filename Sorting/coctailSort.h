#pragma once
#include <vector>

namespace sorting
{

template<typename T>
void CoctailSort(std::vector<T>& vec)
{
    if(vec.size() <= 1) return;

    size_t left = 0;
    size_t right = vec.size() - 1;
    bool swapped = true;
    while (swapped)
    {
        swapped = false;
        for(size_t i = left; i <= right - 1; ++i)
        {
            if(vec[i] > vec[i + 1])
            {
                std::swap(vec[i], vec[i + 1]);
                swapped = true;
            }
        }

        if(swapped)
            --right;
        else
            break;

        swapped = false;
        for(int i = right; i > 0; --i)
        {
            if(vec[i-1] > vec[i])
            {
                std::swap(vec[i - 1], vec[i]);
                swapped = true;
            }
        }
        if(swapped)
            ++left;
    }
}
}//namespace sorting
