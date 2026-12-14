#pragma once
#include <inttypes.h>
#include <CanObjectBase.h>

// Данный объект реализует информационный параметр, который отправляется по request > event, timer.
// Самостоятельно не используется, - только через классы - наследники

template <typename T, uint8_t N = 1> 
class CanInfoParamBase : public CANObjectBase
{
	//using T = uint16_t; static constexpr uint8_t N = 1;
	struct __attribute__((packed)) request_t { uint8_t fId; };
	struct __attribute__((packed)) timer_t { uint8_t fId = CAN_FUNC_TIMER_NORMAL; T val[N]; };
	struct __attribute__((packed)) event_ok_t { uint8_t fId = CAN_FUNC_EVENT_OK; T val[N]; };

	static_assert(sizeof(timer_t) <= RAW_CAN_FRAME_MAX_PAYLOAD, "timer_t does not fit into CAN frame");
	static_assert(sizeof(event_ok_t) <= RAW_CAN_FRAME_MAX_PAYLOAD, "event_ok_t does not fit into CAN frame");

	using function_classifier_t = uint8_t (*)(uint8_t idx, const T value);
	
	public:

		CanInfoParamBase(uint16_t timer) : CANObjectBase(), _FuncClassifier(nullptr)
		{
			this->SetTimerPeriod(timer);
			
			return;
		}

		void SetValueClassifier(function_classifier_t function)
		{
			_FuncClassifier = function;
			
			return;
		}
		
	protected:
		
		virtual T GetValue(uint8_t idx) noexcept = 0;
		
		virtual void OnTick(uint32_t time) noexcept override
		{
			return;
		}

		virtual void OnProcessFrame(can_frame_t &can_frame) noexcept override
		{
			uint8_t fId = can_frame.raw_data[0];
			switch(fId)
			{
				case CAN_FUNC_REQUEST_IN:
				{
					//request_t *obj = (request_t *)can_frame.raw_data;
					
					event_ok_t answer = {};
					for(uint8_t i = 0; i < N; ++i)
					{
						answer.val[i] = GetValue(i);
					}
					this->SendFrame((uint8_t *)&answer, sizeof(answer));
					
					break;
				}
			}

			return;
		}

		virtual void OnTimer() noexcept override
		{
			timer_t answer = {};
			for(uint8_t i = 0; i < N; ++i)
			{
				const T val = GetValue(i);
				if(_FuncClassifier != nullptr)
				{
					uint8_t fId = _FuncClassifier(i, val);
					if(fId > answer.fId)
						answer.fId = fId;
				}
				answer.val[i] = val;
			}
			this->SendFrame((uint8_t *)&answer, sizeof(answer));

			return;
		}
		
	private:
		
		function_classifier_t _FuncClassifier;
};
