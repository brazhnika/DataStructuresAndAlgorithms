#include "LinkedList.h"

namespace linkedList
{

template<typename T>
LinkedList<T>::LinkedList(LinkedList&& other) noexcept
{
   if(m_head == other.m_head) return;
   m_head = other.m_head;
   m_tail = other.m_tail;
   m_sorted = other.m_sorted;
      
   other.m_head = nullptr;
   other.m_tail = nullptr;
   other.m_sorted = false;
}


template<typename T>
LinkedList<T>& LinkedList<T>::operator=(LinkedList&& other) noexcept
{
   if(m_head == other.m_head) return *this;
   m_head = other.m_head;
   m_sorted = other.m_sorted;
   m_tail = other.m_tail;

   other.m_head = nullptr;
   other.m_tail = nullptr;
   return *this;
}


template<typename T>
LinkedList<T>::LinkedList(const std::vector<T>& vec)
{
   for(auto it = vec.rbegin(); it < vec.rend(); ++it)
      push(*it);
}


template<typename T>
LinkedList<T>::~LinkedList()
{
   unloop();
   while(m_head)
   {
      auto current = m_head;
      m_head = m_head->next;
      delete current;
   }
   m_head = nullptr;
   m_tail = nullptr;
}


template<typename T>
void LinkedList<T>::push(T data)
{
   Node<T>* newNode = new Node<T>{data};
   if(m_head) { newNode->next = m_head; }
   if(!m_tail) m_tail = newNode;
   m_head = newNode;
   m_sorted = false;
}


template<typename T>
Node<T>* LinkedList<T>::popHead()
{
   if(!m_head)
      return nullptr;
   
   auto temp = m_head;
   m_head = m_head->next;
   if(temp == m_tail)
   {
      m_tail = nullptr;
      m_head = nullptr;
   } 
   return temp;
}


template<typename T>
void LinkedList<T>::unloop()
{
   if(m_head)
      if(m_tail->next) m_tail->next = nullptr; 
}


template<typename T>
void LinkedList<T>::sort()
{
   if(!m_head) return;
   unloop();
   
   auto toBeSorted = m_head->next;
   auto lastSorted = m_head;
   
   while(toBeSorted)
   {
      if(toBeSorted->data < m_head->data)
      {
         lastSorted->next = toBeSorted->next;
         toBeSorted->next = m_head;
         m_head = toBeSorted;
      }
      else if (lastSorted->data <= toBeSorted->data)
         lastSorted = toBeSorted;
      else
      {
         auto cur = m_head;
         while(cur->next && (cur->next->data < toBeSorted->data ))
            cur = cur->next;
         assert(cur);

         lastSorted->next = toBeSorted->next;
         toBeSorted->next = cur->next;
         cur->next = toBeSorted;
      }
      toBeSorted = lastSorted->next;
   }
   m_sorted = true;
   m_tail = lastSorted;//m_head;
   //while(m_tail->next) ++m_tail;
   m_tail = m_head;
   while(m_tail->next) ++m_tail;   
}


template<typename T>
void LinkedList<T>::merge(LinkedList<T>& other)
{
   if(!other.m_head) return;
   other.unloop();
   unloop();
      
   if(!m_head)
   {
      m_head = other.m_head;
      other.m_head = nullptr;
      return;
   }
  
   if(!m_sorted) sort();
   if(!other.m_sorted) other.sort();
  
   Node<T>* newHead = nullptr;
   Node<T>* lastAdded = nullptr;
   while(m_head && other.m_head)
   {
      Node<T>* tempNode = m_head->data < other.m_head->data ? popHead() : other.popHead();
      assert(tempNode);
        
      if(!newHead)
      {
         newHead = tempNode;
         lastAdded = tempNode;
      }
      else
      {
         lastAdded->next = tempNode;
         lastAdded = tempNode;
      }
   }
   assert((!m_head && other.m_head) || (m_head && !other.m_head));
   if(m_head)
   {
      lastAdded->next = m_head;
   }

   if(other.m_head)
   {
      lastAdded->next = other.m_head;
      m_tail = other.m_tail;
   }

   m_head = newHead;   
   other.m_head = nullptr;
   other.m_tail = nullptr;
   //m_tail = m_head;
   //while(m_tail->next) ++m_tail;
}


template<typename T>
bool LinkedList<T>::loopWith(short N)
{
   if(!m_head) return false;
   assert(m_tail);
   unloop();
   
   auto loopEntry = m_head;
   int i = 0;
   auto lastNode = m_head;
   while(lastNode && lastNode->next)
   {
      if(i++ < N) loopEntry = loopEntry->next;
      lastNode = lastNode->next;
   }
   
   if(i < N) return false;

   assert(lastNode && loopEntry);
   assert(lastNode == m_tail);
   lastNode->next = loopEntry;
   return true;
}


template<typename T>
int LinkedList<T>::getLoopLength()
{
   if(!m_head) return 0;
   if(m_head->next == m_head) return 1;
   
   auto fastP = m_head->next;
   if(fastP) fastP = fastP->next;
   auto slowP = m_head->next;

   while(slowP && fastP && (slowP != fastP))
   {
      fastP = fastP->next;
      if(fastP) fastP = fastP->next;
      slowP = slowP->next;
   }
   
   if(!slowP || !fastP) return 0; 

   short i = 1;
   slowP = slowP->next;
   while(slowP != fastP)
   {
      ++i;
      slowP = slowP->next;
   }
   return i;
}

template<typename T>
bool LinkedList<T>::getLoopEntry(T& loopEntryValue)
{
   if(!m_head) return false;
   const auto listLength = getLoopLength();
   assert(m_tail && ((!m_tail->next && (listLength == 0))
                   || (m_tail->next && (listLength != 0))));
   if(!listLength)
     return false;
     
   int i = 0;
   auto pFirst = m_head;
   while(pFirst && (i++ < listLength)) pFirst = pFirst->next;
   
   auto pSecond = m_head;
   while(pFirst != pSecond)
   {
      pFirst = pFirst->next;
      pSecond = pSecond->next;
   }
   
   loopEntryValue = pFirst->data;
   assert(m_tail->next == pFirst);
   return true;
}

}//namespace linked list