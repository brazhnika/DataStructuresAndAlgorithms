
#pragma once
#include <vector>

namespace sorting
{

namespace
{
template<typename T>
void heapify(std::vector<T>& vec, int vecSize, int pos)
{
    auto maxPos = pos;
    auto pos2 = pos << 1;
    auto leftChildId = pos2 + 1;
    auto rightChildId = pos2 + 2;

    if((leftChildId < vecSize) && (vec[maxPos] < vec[leftChildId]))
       maxPos = leftChildId;

    if((rightChildId < vecSize) && (vec[maxPos] < vec[rightChildId]))
       maxPos = rightChildId;

    if(maxPos != pos)
    {
        std::swap(vec[maxPos], vec[pos]);
        heapify(vec, vecSize, maxPos);
    }
}

}//namespace

template<typename T>
void HeapSort(std::vector<T>& vec)
{
    auto halfSize = (vec.size() >> 1) - 1;
    for(int i = halfSize; i >= 0; --i)
        heapify(vec, vec.size(), i);

    for(int totalSize = vec.size() - 1; totalSize >0; --totalSize)
    {
        std::swap(vec[0], vec[totalSize]);
        heapify(vec, totalSize, 0);
    }
}
}//namespace sorting
