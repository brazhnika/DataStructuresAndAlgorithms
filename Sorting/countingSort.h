#pragma once
#include <vector>

namespace sorting
{

template<typename T>
void CountingSort(std::vector<T>& vec)
{
    if(vec.size() <= 1) return;
    auto maxElem = *std::max_element(vec.begin(), vec.end());
    auto minElem = *std::min_element(vec.begin(), vec.end());

    assert(minElem <= maxElem);
    size_t countsSize = maxElem - minElem + 1;

    auto getElementIndex = [&](T elem){ return elem - minElem;};

    std::vector<int> counts(countsSize, 0);
    for(auto elem : vec)
       counts[getElementIndex(elem)] += 1;
    
    for(size_t i = 1; i < countsSize; ++i)
       counts[i] += counts[i - 1];

    std::vector<T> temp(vec.size());
    for(int i = (int)vec.size() - 1; i  >= 0; --i)
    {
        auto valueToSet = vec[i];
        auto indexInCounts = getElementIndex(valueToSet);
        auto indexInNewValue = counts[indexInCounts] - 1;
        --counts[indexInCounts];
        temp[indexInNewValue] = valueToSet;
    }

    std::swap(vec, temp);
}
}//namespace sorting
