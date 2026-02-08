#pragma once
#include <vector>
#include <thread>
class thread_joiner
{
	std::vector<std::thread> & m_threads;
public:
	thread_joiner(std::vector<std::thread>& threads):
	m_threads(threads)
	{
		
	}

	~thread_joiner()
	{
		for(unsigned int i = 0; i < m_threads.size(); i++)
		{
			if (m_threads[i].joinable())
			{
				m_threads[i].join();
			}
		}
	}
};