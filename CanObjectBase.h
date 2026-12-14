#pragma once

#include "CanCommon.h"
#include "CanManagerInterface.h"

class CANObjectBase
{
public:
    static constexpr uint16_t TIMER_DISABLED = UINT16_MAX;

private:
    // assigned by the manager in AddObject(); the value is meaningful
    // only while HasParent() is true
    can_object_id_t _id = (can_object_id_t)CAN_OBJECT_ID_INVALID;
    CanManagerInterface *_parent = nullptr;

    uint16_t _timer_period_ms = TIMER_DISABLED;
    uint32_t _last_timer = 0;

    // the manager drives the object lifecycle (SetId / SetParent / ClearParent)
    template<uint8_t, uint8_t, uint8_t, uint8_t> friend class CANManager;

protected:
    // will be called from tick() method; use it if you need to do something independently from timers or incoming CAN frames
    virtual void OnTick(uint32_t time) noexcept {}

    // will be called if the object received CAN frame; you need to do all the stuff with CAN Frame here
    virtual void OnProcessFrame(can_frame_t &can_frame) noexcept {}

    // will be called when it is time to send timer's CAN frame
    // your responsobility not only to prepare the data but also to send it
    virtual void OnTimer() noexcept {}

    bool SendFrame(can_frame_t &can_frame) noexcept;
    bool SendFrame(uint8_t *data, uint8_t data_length) noexcept;

    // object lifecycle - manager-only API, not callable from user code
    void SetId(can_object_id_t id) noexcept { _id = id; }
    void SetParent(CanManagerInterface &parent) noexcept { _parent = &parent; }
    void ClearParent() noexcept { _parent = nullptr; }

public:
    CANObjectBase() = default;
    CANObjectBase(const CANObjectBase &) = delete;
    CANObjectBase &operator=(const CANObjectBase &) = delete;

    virtual ~CANObjectBase() = default;

    can_object_id_t GetId() const noexcept { return _id; }
    bool HasParent() const noexcept { return _parent != nullptr; }
    CanManagerInterface *GetParent() const noexcept { return _parent; }

    void SetTimerPeriod(uint16_t period_ms) noexcept { _timer_period_ms = period_ms; }
    uint16_t GetTimerPeriod() const noexcept { return _timer_period_ms; }
    bool IsTimerEnabled() const noexcept { return _timer_period_ms != TIMER_DISABLED; }

    void Tick(uint32_t time) noexcept;

    void ProcessFrame(can_frame_t &can_frame) noexcept;
};
