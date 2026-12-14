#pragma once
#include <inttypes.h>
#include <CanObjectBase.h>

// Данный объект реализует управляющий параметр, set, toggle, action, request, event
// Если включить таймер SetTimerPeriod, то каждое указанное время будет автоматически проверяться значение от _FuncRequest и пред. значением
//  и при != генерироваться новый event

template <typename T> 
class CanCtrlParam : public CANObjectBase
{
	//using T = uint16_t;
	struct __attribute__((packed)) request_t { uint8_t fId; };
	struct __attribute__((packed)) set_t { uint8_t fId; T val; };
	struct __attribute__((packed)) toggle_t { uint8_t fId; };
	struct __attribute__((packed)) action_t { uint8_t fId; };
	struct __attribute__((packed)) event_ok_t { uint8_t fId = CAN_FUNC_EVENT_OK; T val; };

	static_assert(sizeof(set_t) <= RAW_CAN_FRAME_MAX_PAYLOAD, "set_t does not fit into CAN frame");
	static_assert(sizeof(event_ok_t) <= RAW_CAN_FRAME_MAX_PAYLOAD, "event_ok_t does not fit into CAN frame");

	using function_ctrl_t = void (*)(uint8_t fId, T value);
	using function_req_t = T (*)();
	
	public:

		CanCtrlParam(function_ctrl_t ctrl, function_req_t request) : CANObjectBase(), _FuncControl(ctrl), _FuncRequest(request), _value{}
		{
			return;
		}
		
	protected:
		
		virtual void OnTick(uint32_t time) noexcept override
		{
			return;
		}

		virtual void OnProcessFrame(can_frame_t &can_frame) noexcept override
		{
			uint8_t fId = can_frame.raw_data[0];
			switch(fId)
			{
				case CAN_FUNC_SET_IN:
				{
					if(can_frame.raw_data_length != sizeof(set_t)) break;

					set_t *obj = (set_t *)can_frame.raw_data;
					_FuncControl(fId, obj->val);
					_SendEventOk();
					
					break;
				}
				case CAN_FUNC_TOGGLE_IN:
				{
					//toggle_t *obj = (toggle_t *)can_frame.raw_data;
					_FuncControl(fId, 0);
					_SendEventOk();
					
					break;
				}
				case CAN_FUNC_ACTION_IN:
				{
					//action_t *obj = (action_t *)can_frame.raw_data;
					_FuncControl(fId, 0);
					_SendEventOk();
					
					break;
				}
				case CAN_FUNC_REQUEST_IN:
				{
					//request_t *obj = (request_t *)can_frame.raw_data;
					_SendEventOk();
					
					break;
				}
			}
			
			return;
		}
		
		virtual void OnTimer() noexcept override
		{
			T val = _FuncRequest();
			if(_value != val)
			{
				_SendEventOk(val);
			}

			return;
		}

	private:
		
		void _SendEventOk()
		{
			_SendEventOk(_FuncRequest());
			
			return;
		}
		
		void _SendEventOk(T val)
		{
			event_ok_t answer = {};
			_value = val;
			answer.val = val;
			this->SendFrame((uint8_t *)&answer, sizeof(answer));
			
			return;
		}

		function_ctrl_t _FuncControl;
		function_req_t _FuncRequest;

		T _value;
};
