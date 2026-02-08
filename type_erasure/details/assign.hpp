#pragma once

namespace details
{
	template <typename T>
	void assign(void * left, void * right)
	{
		T* l = static_cast<T*>(left);
		T* r = static_cast<T*>(right);
		*l = *r;
	}	
}
