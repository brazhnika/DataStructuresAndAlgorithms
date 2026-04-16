#pragma once
#include <vector>

namespace sorting
{

namespace
{

template<typename T>
void merge(std::vector<T>& vec, int left, int mid, int right)
{
    auto l = left;
    auto r = mid + 1;
    std::vector<T> temp;
    while((l <= mid) && (r <= right))
    {
        if(vec[l] < vec[r])
           temp.push_back(vec[l++]);
        else
           temp.push_back(vec[r++]);
    }
    while(l <= mid) temp.push_back(vec[l++]);
    while(r <= right) temp.push_back(vec[r++]);

    for(size_t i = 0; i < temp.size(); ++i)
       vec[left + i] = temp[i];
}

template<typename T>
void mergeSort(std::vector<T>& vec, int left, int right)
{
    if(left >= right) return;

    auto mid = (left + right) >> 1;

    mergeSort(vec, left, mid);
    mergeSort(vec, mid + 1, right);

    merge(vec, left, mid, right);
}

}//namespace


template<typename T>
void MergeSort(std::vector<T>& vec)
{
    mergeSort(vec, 0, vec.size() - 1);
}

}//namespace sorting
