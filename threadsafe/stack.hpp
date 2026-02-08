#pragma once
#include <mutex>
#include <stack>
#include <memory>


namespace threadsafe
{
	template <typename T>
	class stack
	  {
	  public:
	    
	    using value_type = T;

	    stack () = default;

	    stack (const stack & other) = delete;

	    stack (stack && other) = default;

	    stack & operator = (const stack & other) = delete;

	    stack & operator = (stack && other) = default;

	    bool pop (value_type & result)
	    {
	      std::scoped_lock g(m_mutex);
	      bool success = false;
	      if (not m_data.empty())
	      {
	        auto t = std::move(m_data.top());
	        m_data.pop();
	        result = std::move(t);
	        success = true;
	      }
	      return success;
	    }

	    void push (value_type value)
	    {
	      std::scoped_lock g(m_mutex);
	      m_data.push(std::move(value));
	    }

	    bool empty()
	    {
	      std::scoped_lock g(m_mutex);
	      return m_data.empty();
	    }


	    std::shared_ptr<value_type> pop ()
	    {
	      std::scoped_lock g (m_mutex);
	      std::shared_ptr<value_type> p = nullptr;

	      if ( not m_data.empty())
	      {
	        p.reset(std::make_shared<value_type>(std::move(m_data.top())));
	        m_data.pop();
	      }
	      return p;
	    }

	  private:
	    std::stack<value_type> m_data;
	    std::mutex m_mutex;
	  };

}
