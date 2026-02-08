#pragma once


#include <iostream>
#include <cassert>
#include <initializer_list>
#include <vector>
#include <iostream>

namespace example
{
    template <typename T>
    class list
    {
    public:
        using value_type = T;
        using size_type = std::size_t;
    //-----------------------------------------------
        
        
        
    private:
        struct node
        {
            value_type value;
            node * prev = nullptr;
            node * next = nullptr;

        };
        
        struct iterator
        {
            node * pointer = nullptr;
            
            void operator ++()
            {
                this->pointer = pointer->next;
            }
            void operator --()
            {
                this->pointer = pointer->prev;
            }
            
            value_type & operator * () const
            {
                return (*pointer).value;
            }
            
            bool operator != (const iterator & other) const
            {
                if (this->pointer == other.pointer)
                {
                    return false;
                }
                return true;
            }
            
        };
        
        
        iterator m_head;
        
        iterator m_tail;
        
        size_type m_size;
        
    public:
        
        
        
        list()
        {
            m_size = 0;
            
            m_head.pointer = nullptr;
            
            m_tail.pointer = nullptr;
            
        };
        
        list(size_type n, const value_type value)
        {
            assert(n != 0u);
            
            node * head_node = new node{value, nullptr, nullptr}; 
            
            m_head.pointer = head_node;  
            
            iterator back;
            back.pointer = m_head.pointer;
            
            for (auto j = n; j > 1; --j)
            {
                node * p = new node{value, back.pointer, nullptr}; 
                (*back.pointer).next = p; 
                ++back;
            }
            
            node * p = new node{(*back.pointer).value, back.pointer, nullptr}; 
            (*back.pointer).next = p; 
            
            m_tail = back;
            
            m_size = n;
            
        }
        
        list(size_type n) : list(n, value_type{} )
        {
            
        }
        
        list (list&& other) 
        {
            m_size = other.m_size;
            m_head = other.m_head;
            m_tail = other.m_tail;
            other.m_head.pointer = nullptr;
            other.m_tail.pointer = nullptr;
            other.m_size = 0;

        }
        
        list (const list& other)
        {
            m_size = other.m_size;
            auto i = other.cbegin();
            node * head_node = new node {(*i.pointer).value, nullptr, nullptr};
            ++i;
            
            m_head.pointer = head_node;
            auto back = m_head;
            
            while (i != other.cend())
            {
                node * p = new node{(*i.pointer).value, back.pointer, nullptr};
                (*back.pointer).next = p;
                ++back;
                ++i;
            }
            
            node * p = new node{(*back.pointer).value, back.pointer, nullptr}; 
            (*back.pointer).next = p; 
            
            m_tail = back;
            
        }
        
        list (const std::initializer_list<value_type> i_list)
        {
            
            auto j = i_list.begin();
            
            node * head_node = new node{*j, nullptr, nullptr}; 
            
            m_head.pointer = head_node;  
            
            iterator back = m_head;

            back = m_head;
            
            for (auto k = i_list.size(); k > 1; --k)
            {
                ++j;
                node * p = new node{*j, back.pointer, nullptr}; 
                (*back.pointer).next = p; 
                ++back;
            }
            
            node * p = new node{(*back.pointer).value, back.pointer, nullptr}; 
            (*back.pointer).next = p; 
            
            m_tail = back;
            
            m_size = i_list.size();
        }
        
        list & operator = (const list & other)
        {
            if (m_size >= other.m_size)
            {
                auto i = begin();
                auto j = other.cbegin();
                while (j != other.cend())
                {
                    (*i.pointer).value = (*j.pointer).value;
                    ++i;
                    ++j;
                }
                if (m_size == other.m_size)
                {
                    return *this;
                }
                auto prev = i;
                --prev;
                
                while (i != m_tail) //end подвязан к m_tail, если его удалить то end() сломается, поэтому цикл идёт не до конца
                {
                    ++i;
                    delete (*i.pointer).prev;
                }
                delete m_tail.pointer;
                m_tail = prev;
                (*prev.pointer).next = end().pointer;
            }
            
            else
            {
                auto i = begin();
                auto j = other.cbegin();
                for (auto k = 0; k < m_size; ++k)
                {
                    (*i.pointer).value = (*j.pointer).value;
                    ++i;
                    ++j;
                }
                while (j != other.cend())
                {
                    this->push_back((*j.pointer).value);
                    ++j;
                }
            }
            
            m_size = other.m_size;
            return *this;
        }
        
        list & operator = (list && other)
        {
            std::swap(other.m_size, m_size);
            
            std::swap(m_head, other.m_head);
            
            std::swap(m_tail, other.m_tail);
            
            return *this;
        }
        
        ~list ()
        {
            if (m_head.pointer == nullptr)
            {

            }
            else
            {
                std::cout << __PRETTY_FUNCTION__ << std::endl;
                auto i = end();
                while (i != begin())
                {
                    --i;
                    delete (*i.pointer).next; 
                }
                delete i.pointer; 
            }

        }
        
        
        
        iterator begin()
        {

            return m_head;
        }
        
        iterator end()
        {
            auto i = m_tail;
            ++i;
            return i;
        }
        
        iterator cbegin() const
        {
            return m_head;
        }
        
        iterator cend() const
        {
            iterator i = m_tail;
            ++i;
            return i;
        }
        
        
        
        void push_back (const value_type & value) 
        
        {
            m_size += 1;
            
            iterator i = end();  
            (*i.pointer).value = value; 
            
            node * p = new node {value_type{}, i.pointer, nullptr}; 
            
            (*i.pointer).next = p;
            m_tail = i;
        }
        
        
        void push_back (value_type && value)
        {
            m_size += 1;
            
            iterator i = end();  
            (*i.pointer).value = value; //вместо присвоения копированием будет вызываться присвоение перемещением
            
            node * p = new node {value_type{}, i.pointer, nullptr}; 
            
            (*i.pointer).next = p;
            m_tail = i;
        }

        void pop_back()
        {
            m_size -= 1;

            iterator i = m_tail;

            delete (*i.pointer).next;

            --i;

            m_tail = i;
        }
     
    };
}