#pragma once
#include <mutex>
#include <queue>
#include <condition_variable>
#include <functional>
#include <ranges>


namespace threadsafe
{

    template<typename T>
	class queue
	{
	public:

		using value_type = T;

		queue() = default;

		queue(const queue & other) = delete;

		queue(queue && other) = delete;

		queue & operator = (const queue & other) = delete;

		queue & operator = (queue && other) = delete;
	//----------------------------------------------

	private:
		std::queue<value_type> m_data;
		std::mutex m_mutex;
		std::condition_variable m_variable;
		bool m_interruption_requested;
	//-----------------------------------------------

	public:

		queue(std::queue<value_type> & other)
		{
			m_data = other;
		}


		void enqueue(value_type & value)
		{
			std::unique_lock g(m_mutex);
			m_data.push(value);				
			m_variable.notify_one();

		}

		void enqueue(value_type && value)
		{
			std::unique_lock g(m_mutex);
			m_data.push(std::move(value));
			m_variable.notify_one();
		}

		bool try_enqueue(value_type & value)
		{
			std::unique_lock g(m_mutex, std::try_to_lock);
			if (g.owns_lock()) 
			{
				m_data.push(value);
				m_variable.notify_one();
				return true;
			}
			return false;
		}



		bool try_dequeue(value_type & value)
		{
			std::scoped_lock g(m_mutex);
			if (m_data.size() > 0)
			{
				std::swap(m_data.front(), value);
				m_data.pop();
				return true;
			}
			return false;
		}

		void dequeue(value_type & value)
		{
			std::unique_lock g(m_mutex);
			m_variable.wait(g, [&] {return !m_data.empty();});
			std::swap(m_data.front(), value);
			m_data.pop();
		}

		bool dequeue_ready(value_type& value)
    	{
	        std::unique_lock g(m_mutex);

	        while (!m_interruption_requested)
	        {
	            const std::size_t size = m_data.size();
	            if (size > 0)
	            {
	            	std::swap(m_data.front(), value);
	                m_data.pop();
	                return true;
	            }
	            else
	            {
	                m_variable.wait(g);
	            }
	        }
	        m_interruption_requested = false;

	        return false;
    	}

		bool empty() const
		{
			std::scoped_lock g(m_mutex);
			auto result = m_data.empty();
			return result;
		}
		void interrupt_dequeue()
	    {
	        std::lock_guard g(m_mutex);
	        m_interruption_requested = true;
	        m_variable.notify_one();
	    }

	};
}
