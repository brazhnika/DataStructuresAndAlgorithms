#include <gtest/gtest.h>

#include "QueueImplViaTwoStacks.h"

namespace QueueTests
{

TEST(QueueTests, QueueImplViaTwoStacksTest)
{
   Queue::QueueImplViaTwoStacks<int> queue;
   queue.push(10).push(5).push(40).push(8);
   ASSERT_EQ(10, queue.pop());
   ASSERT_EQ(5, queue.pop());
   queue.push(15).push(71);
   ASSERT_EQ(40, queue.pop());
   queue.push(1);
   ASSERT_EQ(8, queue.pop());
   ASSERT_EQ(15, queue.pop());
   queue.push(141).push(119).push(-1);
   ASSERT_EQ(71, queue.pop());
   ASSERT_EQ(1, queue.pop());
   ASSERT_EQ(141, queue.pop());
   queue.push(-10);   
   ASSERT_EQ(119, queue.pop());
   ASSERT_EQ(-1, queue.pop());
   ASSERT_EQ(-10, queue.pop());
}

}//QueueTests
