#pragma once
#include <cassert>
#include <vector>

namespace linkedList
{

namespace
{
template<typename T>
struct Node
{
   T data;
   Node<T>* next = {nullptr};
};
}//namespace


template<typename T>
class LinkedList
{
public:
   LinkedList() = default;
   LinkedList(const LinkedList&) = delete;
   LinkedList& operator=(const LinkedList&) = delete;
   LinkedList(LinkedList&& other) noexcept;
   LinkedList& operator=(LinkedList&& other) noexcept;
   LinkedList(const std::vector<T>& vec);
   
   ~LinkedList();

   void push(T data);
      
   class Iterator
   {
   public:
      Iterator(const Iterator& it) = default;
      Iterator& operator=(const Iterator& it) = default;
      
      Iterator(Node<T>* head) : m_currentNode(head) {}
      
      T operator*() const { return m_currentNode->data;}
      T operator->() const { return m_currentNode->data;}
      Iterator& operator++()
      {
         if(!m_currentNode)
            return *this;
         m_currentNode = m_currentNode->next;
         return *this;
      }
      Iterator operator++(int i)
      {
         if(!m_currentNode)
            return *this;

         Iterator prev(*this);
         m_currentNode = m_currentNode->next;
         return prev;
      }
      bool operator==(const Iterator& it)
      {
         return m_currentNode == it.m_currentNode;
      }
      bool operator!=(const Iterator& it)
      {
         return !(*this == it);
      }
   private:
      Node<T>* m_currentNode;
   };
   
   Iterator begin() const { return Iterator(m_head);}
   Iterator end() const { return Iterator(nullptr);}
   
   void sort();
   void merge(LinkedList<T>& other);
   bool loopWith(short N);
   int getLoopLength();
   bool getLoopEntry(T& loopEntryValue);
   
   bool IsLooped() const { return m_head && m_tail->next;}
   
private:

   Node<T>* popHead();
   void unloop();
   
   Node<T>* m_head = {nullptr};
   Node<T>* m_tail = {nullptr};
   bool m_sorted = false;
};


template<typename StreamT, typename T>
StreamT& operator<<(StreamT& stream, const LinkedList<T>& list)
{
   stream << "Linked list : \n";
   if(list.IsLooped())
      stream << "Cannot print looped list \n";
   for(auto elem : list)
      stream << elem << "; ";
   stream << "\n";
  return stream;
}

}//namespace linkedList

#include "LinkedList.inl"
