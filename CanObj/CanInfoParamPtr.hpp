#pragma once
#include <inttypes.h>
#include "CanInfoParamBase.hpp"

// Данный объект реализует информационный параметр, который отправляется по request > event, timer.
// Принимает 1 или более указателей на переменную со значением

template <typename T, uint8_t N = 1> 
class CanInfoParamPtr : public CanInfoParamBase<T, N>
{
	public:

		template <typename ...Args> 
		CanInfoParamPtr(can_object_id_t id, uint16_t timer, Args ...args) : CanInfoParamBase<T, N>(id, timer), _value_ptr{args...}
		{
			static_assert(sizeof...(Args) == N, "Wrong number of parameters");
			
			return;
		}
		
	protected:
		
		virtual T GetValue(uint8_t idx) noexcept override
		{
			return *_value_ptr[idx];
		}
		
	private:
		
		const T *_value_ptr[N];
};
