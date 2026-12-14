#pragma once
#include "CanStream.hpp"

template <typename T, uint8_t _count> 
class CanStreamObj : public CanStream<T>
{
	static_assert(_count > 0, "collection size must be > 0");
	
	public:

		CanStreamObj(T def_value) : CanStream<T>(_storage, _count, def_value)
		{

		};

	private:
		
		T _storage[_count];
};
