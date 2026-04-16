#pragma once
#include <string>
#include <vector>

namespace MyStrings
{

void InsertIntoStr(std::string& str, char symbolToReplace, std::string strToReplaceWith);

bool DoesMatch(std::string str, std::string pattern);

bool IsANumber(std::string str);

std::vector<size_t> FindSubstr_KMP(const std::string& str, const std::string& sample);

// Assumes that passed string is a number like "00012512" where N is the string length,
// and function increments that numer by 1. If resulting number has more than N digits -
// returns false - this means "overflow", true - if everything ok.
bool IncrementNumber(char* str, int N);

}//namespace MyStrings

