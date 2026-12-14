#pragma once

#include "CanCommon.h"

class CanManagerInterface
{
public:
    virtual ~CanManagerInterface() = default;

    virtual uint32_t GetTime() const noexcept = 0;

    virtual bool PushFrameToTX(can_frame_t &can_frame) noexcept = 0;
    virtual bool PushFrameToTX(can_object_id_t id, uint8_t *data = nullptr, uint8_t length = 0) noexcept = 0;
    virtual uint16_t GetTXQueueLength() const noexcept = 0;
};
