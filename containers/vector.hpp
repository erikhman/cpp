#pragma once


#include <iostream>
#include <cassert>
#include <initializer_list>
#include <algorithm>



namespace example
{
    template <typename T>
    class vector
    {
    private:

        // -------------------------------------------------------------
        T* m_data = nullptr;
        std::size_t m_size = 0u;
        std::size_t m_capacity = 0u;
        // -------------------------------------------------------------  

    public:
        // -------------------------------------------------------------

        using value_type = T;
        using iterator = value_type*;
        using const_iterator = const value_type*;
        using size_type = std::size_t;
        using reference = value_type &;
        using const_reference = const value_type &;

        vector(std::size_t n, const value_type& value)
        {
            m_data = new T[n];
            for (auto i = 0u; i < n; ++i)
            {
                m_data[i] = value;
            }
            m_size = n;
            m_capacity = n;
        }

        vector()
        {
            m_data = nullptr;
            m_size = 0u;
            m_capacity = 0u;
        }

        vector(std::size_t n)
        {
            m_data = new T[n];
            m_size = n;
            m_capacity = n;
        }

        vector (const vector& other)
        {
            assert(m_data == nullptr);
            assert(m_size == 0u);
            this->m_data = new value_type[other.m_size];
            std::copy_n(other.m_data, other.m_size, this->m_data);
            this->m_size = other.m_size;
            this->m_capacity = other.m_capacity;
        }

        vector (vector&& other)
        {

            m_data = other.m_data;
            m_size = other.m_size;
            m_capacity = other.m_capacity;
            delete[] other.m_data;
            other.m_capacity = 0ul;
            other.m_size = 0ul;

        }
        template <typename Iterator>
        vector(Iterator first, Iterator last)
        {
            auto n = std::distance(first,last);
            m_data = new T[n];
            m_size = 0;
            m_capacity = static_cast<std::size_t> (n);
            while (first != last)
            {
                push_back(*first);
                ++first;
            }
        }


        vector& operator = (const vector& other)
        {
            if (m_capacity >= other.m_capacity)
            {
                std::copy_n(other.m_data, other.m_size, m_data);
                m_size = other.m_size;
            }
            else
            {
                delete[] m_data;
                m_size = 0u;
                m_capacity = 0u;
                m_data = new value_type[other.m_size];
                std::copy_n(other.m_data, other.m_size, m_data);
                m_size = other.m_size;
                m_capacity = other.m_capacity;
            }

            return *this;
        }

        vector& operator = (vector&& other)
        {
            std::swap(m_data, other.m_data);
            std::swap(m_size, other.m_size);
            std::swap(m_capacity, other.m_capacity);
            return *this;
        }

        reference operator [] (std::size_t num)
        {
            iterator i = begin() + num;
            return *i;        
        }
        
        const_reference operator [] (std::size_t num) const
        {
            std::cout << "\n" << "Im here" << "\n";
            return m_data[num];
        }
        
        


        void shrink_to_fit()
        {
            auto tmp = m_data;
            m_data = new value_type[m_size];
            std::copy_n(tmp, m_size, m_data);
            delete tmp;
            m_capacity = m_size;
            std::cout << m_capacity << ' ' << m_size << '\n';
        }

        void push_back(const value_type& elem)
        {
            if (m_capacity > m_size)
            {
                iterator i = end();
                *i = elem;
                m_size += 1;
            }
            else
            {
                auto tmp = m_data;
                m_data = new value_type[m_size * 2];
                std::copy_n(tmp, m_size, m_data);
                m_capacity = m_capacity * 2;
                iterator i = end();
                *i = elem;
                m_size += 1;
                delete tmp;
            }

        }
        void pop_back()
        {
            assert(m_size > 0);
            m_size -= 1;
            
        }

        vector(std::initializer_list<value_type> list)
        {
            m_size = list.size();
            m_capacity = list.size();
            m_data = new value_type[m_size];
            iterator i = m_data;
            const_iterator j = list.begin();
            while (j != list.end())
            {
                *i = *j;
                ++j;
                ++i;
            }
        }

        size_type size() const
        {
            return m_size;
        }

        bool empty() const
        {
            return m_size == 0;
        }

        iterator begin()
        {
            return m_data;
        }

        iterator end()
        {
            return m_data + m_size;
        }

        const_iterator begin() const
        {
            return m_data;
        }

        const_iterator end() const
        {
            return m_data + m_size;
        }

        const_iterator cbegin() const
        {
            return m_data;
        }

        const_iterator cend() const
        {
            return m_data + m_size;
        }

        ~vector()
        {
            delete[] m_data;
            m_data = nullptr;
            m_size = 0u;
        }

        // -------------------------------------------------------------
    };
}