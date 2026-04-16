#pragma once
#include <vector>

namespace sorting
{

namespace
{

template<typename T>
int partition(std::vector<T>& vec, int low, int high)
{
    auto pivot = vec[high];
    int i = low;
    for(int j = low; j <= high - 1; ++j)
    {
        if(vec[j] <= pivot)
        {
            std::swap(vec[j], vec[i]);
            ++i;
        }
    }
    std::swap(vec[i], vec[high]);
    return i;
}

template<typename T>
void quickSort(std::vector<T>& vec, int low, int high)
{
    if((low >= high) || (low < 0)) return;

    int pivotI = partition(vec, low, high);

    if(pivotI > 0)
       quickSort(vec, low, pivotI - 1);
    quickSort(vec, pivotI + 1, high);
}

}//namespace

template<typename T>
void QuickSort(std::vector<T>& vec)
{
    quickSort( vec, 0, vec.size() - 1);
}

}//namespace sorting
