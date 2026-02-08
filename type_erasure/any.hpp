#pragma once

#include <iostream>
#include <cassert>
#include <typeindex>
#include <type_erasure/details/destroy.hpp>
#include <type_erasure/details/assign.hpp>


namespace example
{
	class any_t
	{
	public:
		using delete_opp_t = void (*) (void*);
		using assign_opp_t = void (*) (void*, void*);
	private:

		std::size_t m_size;

		unsigned char * m_data;

		delete_opp_t m_deleter; 

		assign_opp_t m_assigner; 

		std::type_index m_type = typeid(void);

	public:

		any_t()
		{
			m_data = nullptr;
			m_deleter = nullptr;
			m_assigner = nullptr;
			m_size = 0;
		}

		template <typename T>
		any_t(const T & t)
		{
			m_size = sizeof(t);
			m_data = new unsigned char[m_size];
			new (m_data) T(t);
			m_deleter = details::destroy<T>;
			m_assigner = details::assign<T>;
			m_type = typeid(T);		
		}

		any_t(const any_t & other)
		{
			m_deleter = other.m_deleter;

			m_assigner = other.m_assigner;

			m_size = other.m_size;

			m_data = new unsigned char[m_size];

			m_assigner(static_cast<void *>(m_data), static_cast<void *>(other.m_data));

			m_type = other.m_type;
		}

		template <typename T>
		T * any_cast()
		{
			return static_cast<T *>(static_cast<void *>(m_data));
		}


		any_t(any_t && other)
		{
			m_deleter = other.m_deleter;

			m_assigner = other.m_assigner;

			m_size = other.m_size;

			m_type = other.m_type;

			m_data = new unsigned char[m_size];

			m_assigner(static_cast<void *>(m_data), static_cast<void *>(other.m_data));

			delete [] other.m_data;
			
			other.m_data = nullptr;

		}


		template <typename T>
		any_t * operator = (const T & t)
		{
			if (m_deleter != nullptr)
			{
				m_deleter(static_cast<void*>(m_data));
				delete [] m_data;								
			}
			m_size = sizeof(t);
			m_data = new unsigned char[m_size];
			new(m_data)	T(t);	
			m_deleter = details::destroy<T>;
			m_assigner = details::assign<T>;
			m_type = typeid(T);
			return this;
		}


		any_t * operator = (const any_t & other)
		{				
			if (m_deleter != nullptr)
			{
				m_deleter(static_cast<void*>(m_data));
				delete [] m_data;								
			}
			m_data = new unsigned char[other.m_size];
			other.m_assigner(static_cast<void*>(m_data), static_cast<void*>(other.m_data));
			m_deleter = other.m_deleter;
			m_assigner = other.m_assigner;
			m_size = other.m_size;
			m_type = other.m_type;
			return this;

		}

		any_t * operator = (any_t && other)
		{
			std::swap(m_deleter,other.m_deleter);
			std::swap(m_assigner, other.m_assigner);
			std::swap(m_data, other.m_data);
			std::swap(m_type, other.m_type);	
			return this;

		}		

		~any_t()
		{
			if (m_deleter != nullptr)
			{
				m_deleter(static_cast<void*>(m_data));				
			}
			m_deleter = nullptr;
			m_data = nullptr;
			m_assigner = nullptr;
			m_size = 0;
			m_type = typeid(void);
		}

		const std::type_index & type() const noexcept		
		{
			return m_type;
		}

		void reset()
		{
			if (m_size == 0)
			{
				std::cout << "there is no value" << std::endl;
			}
			else
			{
				std::cout << "value removed" << std::endl;
				m_deleter(static_cast<void*>(m_data));
				m_size = 0;
			}
		}

		bool has_value() const
		{
			return m_size != 0;
		}





	};
}

template <typename T>
example::any_t make_any(T t)
{
	return example::any_t(t);
}

template <typename T>
T any_cast(example::any_t any)
{
	static_cast<T>(any.m_data);
}

