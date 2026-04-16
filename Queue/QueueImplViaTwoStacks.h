#pragma once

#include <stack>
#include <stdexcept>

namespace Queue
{

template <typename T>
class QueueImplViaTwoStacks
{
public:
   
   QueueImplViaTwoStacks<T>& push(T elem)
   {
      m_stack.push(elem);
      return *this;
   }
   
   bool tryPop(T& elem)
   {
      if(tryPopReversedStack(elem))
         return true;
      else
      {
         while(!m_stack.empty())
         {
            auto elemToMove = m_stack.top();
            m_stack.pop();
            m_reversedStack.push(elemToMove);
         }
         return tryPopReversedStack(elem);
      }
   }
   
   T pop()
   {
      T elem;
      if(!tryPop(elem))
         throw std::invalid_argument("Queue is empty!");
      return elem;
   }
   

private:
   
   bool tryPopReversedStack(T& elem)
   {
      if(m_reversedStack.empty())
         return false;
         
      elem = m_reversedStack.top();
      m_reversedStack.pop();
      return true;
   }
   
   std::stack<T> m_stack;
   std::stack<T> m_reversedStack;
};

}//namespace Queue