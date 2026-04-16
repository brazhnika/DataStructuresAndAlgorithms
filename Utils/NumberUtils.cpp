#include <stack>
#include <stdexcept>
#include <iostream>
#include "NumberUtils.h"


namespace NumberUtils
{

int GetSumRecursive(int N)
{
    return N == 0 ? 0 : N + GetSumRecursive(N - 1);
}

int GetFibonnachiRecursive(int N)
{
    if(N == 0)
        return 0;
    else if (N == 1)
        return 1;
    else
        return GetFibonnachiRecursive(N - 1) + GetFibonnachiRecursive(N - 2);
}

int GetFibonnachi(int N)
{
    if(N == 0) return 0;
    else if(N == 1) return 1;
   
    int n_2 = 0;
    int n_1 = 1;
    int nextVal;
    for(int i = 2; i <= N; ++i)
    {
        nextVal = n_1 + n_2;
        n_2 = n_1;
        n_1 = nextVal;
    }
    return nextVal;
}

int GetNumberOfOnesInBinaryRepresentation(int N)
{
    int sumOnes = 0;
    if(N < 0)
    {
        sumOnes = 1;
        N = -N;
    }

    while(N != 0)
    {
        ++sumOnes;
        N = (N - 1) & N;
    }
    return sumOnes;
}


std::string PrintBinaryRepresentationForPositive(int N)
{
    if(N < 0)
       throw std::invalid_argument("Argument cannot be negative.");

    if (N == 0) return "0";

    std::string result;    
    std::stack<int> stack;
    while(N > 0)
    {
        int i = N % 2;
        N = N >> 1;
        stack.push(i);
    }

    while(!stack.empty())
    {
        result.push_back('0' + stack.top());
        stack.pop();
    }
    return result;
}


int GetDifferenceInBinaryRepresentation(int N, int M)
{
   int count = 0;
   if(N < 0)
   {
      if(M > 0) ++count;
      else M = -M;
      N = -N;
   }
   else if(M < 0) 
   {
      ++count;
      M = -M;
   }
   auto diff = N^M;
   
   return count + GetNumberOfOnesInBinaryRepresentation(diff);
}

namespace
{
bool equals(double left, double right)
{
   const auto diff = left - right;
   return ((-0.0000001 <= diff) && (diff <= 0.0000001));
}
}//namespace

double Pow(double base, int exp)
{
   if(exp == 0) return 1;
   
   if(equals(base, 0))
   {
      if(exp > 0)
        return 0;
      else
         throw std::invalid_argument("Division by zero");
   }
   else if(exp == 1) return base;
   else if(exp == -1) return 1/base;
   
   const auto exp_div_2 = exp >> 1;
   if(exp % 2 == 0) //even
   {
      const auto prev = Pow(base, exp_div_2);
      return prev * prev;
   }
   else
   {
      auto prev = Pow(base, exp_div_2);
      prev *= prev;
      return exp < 0 ? (prev / base) : (prev * base);
   }
}


}//namespace NumberUtils