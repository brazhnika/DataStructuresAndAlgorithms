
#include <gtest/gtest.h>
#include <vector>

#include "my_strings.h"

namespace testing
{

TEST(MyStringsTests, TestStrReplace)
{
    auto testStrReplace = [](std::string initialStr, char sym, std::string toRplc, std::string expectedStr)
    {
        MyStrings::InsertIntoStr(initialStr, sym, toRplc);
        ASSERT_EQ(expectedStr, initialStr);
    };

   testStrReplace("Pen Pinapple Apple Pie", ' ', "&&&&", "Pen&&&&Pinapple&&&&Apple&&&&Pie");
   testStrReplace("Pen Pinapple Apple Pie", ' ', "", "PenPinappleApplePie");
   testStrReplace("", ' ', "", "");
}

TEST(MyStringsTests, TestDoesMatch)
{
    auto test = [](std::string str, std::string pattern, bool expectedResult)
    {
        const auto actualResult = MyStrings::DoesMatch(str, pattern);
        ASSERT_EQ(actualResult, expectedResult);
    };

    test("", "", true);
    test("df", "", false);
    test("", "aa", false);
    test("aaa", "a.a", true);
    test("aaa1", "a.a", false);
    test("333aaa1", "a.a", false);
    test("aaa", "ab*aa", true);
    test("abbbbbaa", "ab*aa", true);
    test("abbbbb6aa", "ab*.aa", true);
    test("abbbbb6aa", "ab*.aa", true);
    test("abbbbb6aa", "ab*.aac*", true);
    test("abbbbb6aac", "ab*.aac*", true);
    test("abbbbb6aa5", "ab*.aac*", false);
    test("abbbbb6aaccc", "ab*.aac*", true);
    test("abbbbb6aacci", "ab*.aac*.", true);
}

TEST(MyStringsTests, TestIsANumber)
{
    struct TestT
    {
        std::string data;
        bool expectedResult;
    };
   
    auto test = [](TestT data)
    {
        const auto actualResult = MyStrings::IsANumber(data.data);
        ASSERT_EQ(actualResult, data.expectedResult);
    };
   
    std::vector<TestT> testData = {
       {"", false},
       {"+", false},
       {"-", false},
       {"-t", false},
       {";", false},
       {".", false},
       {"   +.", false},
       {"   -.", false},
       {"  .4t", false},
       {"  .Ey", false},
       {" +1  ", true},
       {" -1  ", true},
       {" +146960314  ", true},
       {" -1130683487  ", true},
       {" 146960314  ", true},
       {" 1130683487  ", true},
     
       {" +14696d0314  ", false},
       {" -11303-683487  ", false},
       {" 1469o60314  ", false},
       {" 11306x83487  ", false},
     
       {" +146960314  34", false},
       {" -1130683487  23", false},
    
       {" -15.234  ", true},
       {" +134.234  ", true},
       {" 154.234  ", true},
       {" 134.234  ", true},
       {" +154E4  ", true},
       {" +134E-4  ", true},
       {" -1345E+4  ", true},
       {" +154E4425  ", true},
       {" +134E-4234  ", true},
       {" -1345E+4234  ", true},
       {" +154E442e5  ", false},
       {" +134E-423u4  ", false},
       {" -1345E+423e4  ", false},
       {" -1345E+4234  3", false},
    };
   
    for(auto& testElem : testData)
       test(testElem);
}

TEST(MyStringsTests, TestFindSubstr_KMP)
{
   auto substrPoses = MyStrings::FindSubstr_KMP("absabcaabcaerababcabababcaab", "abca");
   std::vector<size_t> expected = {3, 7, 15, 22};
   ASSERT_EQ(expected.size(), substrPoses.size());
   for(size_t i = 0; i < expected.size(); ++i)
      ASSERT_EQ(expected[i], substrPoses[i]);
}

TEST(MyStringsTests, TestNumberInAStringIncrement)
{
    struct TestData
    {
        std::string str;
        std::string expected;
        bool success;
    };

    std::vector<TestData> testData = {
        {"0000001", "0000002", true},
        {"003959", "003960", true},
        {"99999", "00000", false}
    };

    for(auto& data : testData)
    {
        auto result = MyStrings::IncrementNumber(data.str.data(), data.str.size());
        ASSERT_EQ(data.success, result);
        ASSERT_EQ(data.expected, data.str);
    }
}

}//namepace testing