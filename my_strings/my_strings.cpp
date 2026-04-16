#include "my_strings.h"

#include <string>
#include <algorithm>
#include <iostream>


namespace MyStrings
{

namespace
{
   void cutOutSymbol(std::string& str, char symbolToReplace)
   {
      long long i = 0;
      long long j = 0;
      while(j < str.length())
      {
         if(str[j] == symbolToReplace)
            ++j;
         else
            str[i++] = str[j++];
      }
      str.resize(i);
   }
}//namespace

void InsertIntoStr(std::string& str, char symbolToReplace, std::string strToReplaceWith)
{
   if(str.empty())
      return;
      
   if(strToReplaceWith.empty())
   {
      cutOutSymbol( str, symbolToReplace);
      return;
   }

   const auto symbolCount = std::count(str.begin(), str.end(), symbolToReplace);
   const auto newStringLength = str.length() + symbolCount*(strToReplaceWith.length() - 1);
   
   long long j = str.length() - 1;

   if(newStringLength > str.length())
      str.resize(newStringLength);
   long long i = str.length() - 1;
   while(j>=0 && i >= 0)
   {
      if(str[j] == symbolToReplace)
      {
         --j;
         for(auto it = strToReplaceWith.crbegin(); it != strToReplaceWith.crend(); ++it)
            str[i--] = *it;
      }
      else
         str[i--] = str[j--];
   }
}

namespace
{
   bool doesMatch(std::string::const_iterator strIt,
      std::string::const_iterator strItEnd,
      std::string::const_iterator patternIt,
      std::string::const_iterator patternItEnd)
   {
      if(strIt == strItEnd)
         return ((patternIt == patternItEnd)
            || (((patternIt + 1) != patternItEnd) && (*(patternIt + 1) == '*')));
     
      if(patternIt == patternItEnd)
         return false;
      
      const auto nextPatternIt = patternIt + 1;
      
      if((nextPatternIt != patternItEnd) && (*nextPatternIt == '*'))
      {
         if((*strIt == *patternIt) || (*patternIt == '.'))
            return doesMatch(strIt + 1, strItEnd, patternIt + 2, patternItEnd)
               || doesMatch(strIt + 1, strItEnd, patternIt, patternItEnd)
               || doesMatch(strIt, strItEnd, patternIt + 2, patternItEnd);
         else
            return doesMatch(strIt, strItEnd, patternIt + 2, patternItEnd);
      }
      
      if((*strIt == *patternIt) || (*patternIt == '.'))
         return doesMatch(strIt + 1, strItEnd, patternIt + 1, patternItEnd);
  
      return false;
   }
}// namespace

bool DoesMatch(std::string str, std::string pattern)
{
   if(str.empty())
      return pattern.empty();
     
   if(pattern.empty()) return false;

   return doesMatch(str.cbegin(), str.cend(), pattern.cbegin(), pattern.cend());
}

bool IsANumber(std::string str)
{
   if (str.empty()) return false;
   
   // Prepare helping lambdas
   auto it = str.cbegin();
   auto isEnded = [&](){ return it == str.cend(); };
   auto isADigit = [&](){ return (*it >= '0') && (*it <= '9');};
   auto skipSign = [&](){ if((*it == '+') || (*it == '-')) ++it; };
   auto skipBackspaces = [&](){ while( !isEnded() && (*it == ' ')) { ++it; };};
   auto getDigitsCount = [&](){
      auto count = 0;
      while(!isEnded() && isADigit()) { ++it; ++count; }
      return count;
   };
   
   //Start checking the string
   
   skipBackspaces();
   if(isEnded()) return false;
   
   skipSign();
   if(isEnded()) return false;
   
   // Check integer part
   if((getDigitsCount() == 0) || isEnded()) return false;
   
   // Check fractional part
   auto fractionalPartExpected = false;
   if(*it == 'E')
   {
      ++it;
      fractionalPartExpected = true;
      skipSign();
   }
   else if(*it == '.')
   {
      ++it;
      fractionalPartExpected = true;
   }
   
   if(fractionalPartExpected 
      && (isEnded() || (getDigitsCount() == 0))) return false;
  
   skipBackspaces();

   return isEnded();
}


std::vector<size_t> FindSubstr_KMP(const std::string& str,
    const std::string& sample)
{
   if(str.empty() || sample.empty() || (str.size() < sample.size()))
      return std::vector<size_t>();

   std::vector<size_t> substrPos;
   std::vector<size_t> len(sample.size());
   len[0] = 0;
   size_t lastPrefix = 0;
   for(size_t i = 1; i < sample.size(); ++i)
   {
      while((lastPrefix > 0) && (sample[i] != sample[lastPrefix]))
         lastPrefix = len[lastPrefix - 1];
      if(sample[i] == sample[lastPrefix])
         ++lastPrefix;
      len[i] = lastPrefix;
   }
   
   lastPrefix = 0;
   for(size_t i = 0; i < str.size(); ++i)
   {
      while((lastPrefix > 0) && (str[i] != sample[lastPrefix]))
         lastPrefix = len[lastPrefix - 1];
      
      if(str[i] == sample[lastPrefix])
         ++lastPrefix;
         
      if(lastPrefix == sample.size())
         substrPos.push_back(i + 1 - sample.size());
   }
   return substrPos;
}

bool IncrementNumber(char* str, int N)
{
   bool overflow = false;
   
   int carry = 1;
   for(int i = N-1; i >= 0; --i)
   {
      auto newDigit = str[i] - '0' + carry;
      if(newDigit > 9)
      {
         if(i == 0)
           overflow = true;
         carry = 1;
         str[i] = '0';
      }
      else
      {
         str[i] = '0' + newDigit;
         carry = 0;
      }
   }
   return !overflow;
}

}// namespace MyStrings
