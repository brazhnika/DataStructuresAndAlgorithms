#pragma once
#include <string>

namespace NumberUtils
{

int GetSumRecursive(int N);
int GetFibonnachiRecursive(int N);
int GetFibonnachi(int N);

int GetNumberOfOnesInBinaryRepresentation(int N);
std::string PrintBinaryRepresentationForPositive(int N);

inline bool IsPowerOfTwo(int n) {  return (n & (n - 1)) == 0;}

int GetDifferenceInBinaryRepresentation(int N, int M);

double Pow(double base, int exp);

}//namespace NumberUtils
