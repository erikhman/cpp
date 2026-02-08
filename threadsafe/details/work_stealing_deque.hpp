#pragma once
#include <mutex>
#include <deque>

namespace threadsafe
{
	template<typename T>
	class work_stealing_deque
	{
	private:
		std::deque<T> m_deque;
		mutable std::mutex m_mutex;

	public:
		work_stealing_deque()
		{
			
		}
		work_stealing_deque(const work_stealing_deque& other) = delete;
		work_stealing_deque& operator = (const work_stealing_deque& other) = delete;

		void push(T data)
		{
			std::lock_guard<std::mutex> lock(m_mutex);
			m_deque.push_front (std::move(data));
		}

		bool empty() const
		{
			std::lock_guard<std::mutex> lock(m_mutex);
			return m_deque.empty();
		}

		bool try_pop(T& res)
		{
			std::lock_guard<std::mutex> lock(m_mutex);
			if (m_deque.empty())
			{
				return false;
			}
			res = std::move(m_deque.front());
			m_deque.pop_front();
			return true;
		}

		bool try_steal(T& res)
		{
			std::lock_guard<std::mutex> lock(m_mutex);
			if(m_deque.empty())
			{
				return false;
			}
			res = std::move(m_deque.back());
			m_deque.pop_back();
			return true;
		}

	};
}