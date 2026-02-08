#pragma once
#include <threadsafe/queue.hpp>
#include <threadsafe/details/thread_joiner.hpp>
#include <threadsafe/details/function_wrapper.hpp>
#include <threadsafe/details/work_stealing_deque.hpp>
#include <threadsafe/details/interruptible_thread.hpp>


#include <mutex>
#include <thread>
#include <future>
#include <deque>
#include <type_traits>

namespace threadsafe
{
	class thread_pool
	{

		using local_queue_type = std::queue<function_wrapper>;


		std::atomic_bool m_done;
		threadsafe::queue<function_wrapper> m_work_queue;
		std::vector<
			std::unique_ptr<
			threadsafe::work_stealing_deque<
			function_wrapper
			>>> m_deques;
		std::vector<std::thread> m_threads;
		thread_joiner m_joiner;



	 	static thread_local inline work_stealing_deque<function_wrapper> * m_local_work_deque;
	 	static thread_local inline unsigned m_index;


	 	void worker_thread(unsigned int index)
	 	{ 		
	 		m_index = index;
	 		m_local_work_deque = m_deques[m_index].get();
	 		while(!m_done)
	 		{
	 			run_pending_task();
	 		}

	 	}



	 	bool pop_task_from_local_deque(function_wrapper& task)
	 	{
	 		return m_local_work_deque && m_local_work_deque->try_pop(task);
	 	}

	 	bool pop_task_from_pool_deque (function_wrapper& task)
	 	{
	 		return m_work_queue.try_dequeue(task);
	 	}

	 	bool pop_task_from_other_thread_deque(function_wrapper & task)
	 	{
	 		for (long unsigned int i = 0; i< m_deques.size(); i++)
	 		{
	 			auto const index = (m_index + i + 1) % m_deques.size();
	 			if (m_deques[index]->try_steal(task))
	 			{
	 				return true;
	 			}
	 		}
	 		return false;
	 	}

	 public:
	 	thread_pool():
	 	m_done(false), m_joiner(m_threads)
	 	{
	 		unsigned const thread_count = std::thread::hardware_concurrency();
	 		try
	 		{
	 			for(unsigned i=0; i<thread_count; i++)
	 			{
	 				m_deques.push_back(std::unique_ptr<work_stealing_deque<function_wrapper>>
	 					(new work_stealing_deque<function_wrapper>));
	 			}
	 			for (unsigned i = 0; i < thread_count; i++)
	 			{
	 				m_threads.push_back(std::thread(&thread_pool::worker_thread, this, i));
	 			}
	 		}
	 		catch(...)
	 		{
	 			std::cout << "error"<< std::endl;	 			
	 			m_done = true;
	 			throw;
	 		}
	 	}

	 	~thread_pool()
	 	{
	 		m_done = true;
	 	}

		template<typename FunctionType>
		std::future<std::invoke_result_t<FunctionType>> submit(FunctionType f)
		{
			std::packaged_task<std::invoke_result_t<FunctionType>()> task(f);
			std::future<std::invoke_result_t<FunctionType>> result(task.get_future());
			if (m_local_work_deque)
			{			
				m_local_work_deque->push(std::move(task));
			}
			else
			{			
				m_work_queue.enqueue(std::move(task));
			}
			return result;
		}

		void run_pending_task()
		{
			function_wrapper task;
			if(pop_task_from_local_deque(task) ||
				pop_task_from_pool_deque(task) ||
				pop_task_from_other_thread_deque(task))
			{			
				task();
			}
			else
			{
				std::this_thread::yield();
			}
		}

	};

}





// int a = 1000;


// int minus()
// {
//     return a -= 1;
// }

// int main ()
// {

//     threadsafe::thread_pool pool{};


//     std::vector<int> numbers(1000);
//     for (auto &x: numbers)
//     {
//         x = minus();
//     }

//     std::vector<int> neg_numbers(1000);

//     for (auto &x: neg_numbers)
//     {
//         x = minus();
//     }

//     auto future1 = pool.submit([&numbers]() {
//     f(numbers);
//     });

//     auto future2 = pool.submit([&neg_numbers]() {
//     f(neg_numbers);
//     });

//     future1.get();
//     future2.get();



// }