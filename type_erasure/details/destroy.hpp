#pragma once

namespace details
{
	template <typename T>
	void destroy(void * pointer)
	{
		auto p = static_cast<T*>(pointer);
		p->~T();
	}	
}

