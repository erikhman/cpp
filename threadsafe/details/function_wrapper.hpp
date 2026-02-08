#pragma once
#include <memory>

class function_wrapper
{
	struct impl_base
	{
		virtual void call()
		{

		}
		virtual ~impl_base()
		{

		}
	};

	template <typename F>
	struct impl_type: impl_base
	{
		F m_f;

		impl_type(F&& f)
		{
			m_f = std::move(f);
		}

		void call()
		{
			m_f();
		}
	};

	std::unique_ptr<impl_base> m_impl;

public:
	template <typename F>
	function_wrapper(F&& f)
	{
		m_impl.reset(new impl_type<F>(std::move(f)));
	}
	void operator() ()
	{
		m_impl->call();
	}

	function_wrapper(function_wrapper && other)
	{
		m_impl = std::move(other.m_impl);
	}

	function_wrapper() = default;

	function_wrapper & operator = (function_wrapper && other)
	{
		m_impl = std::move(other.m_impl);
		return *this; 
	}

	function_wrapper (const function_wrapper & other) = delete;

	function_wrapper & operator = (const function_wrapper & other) = delete;


};