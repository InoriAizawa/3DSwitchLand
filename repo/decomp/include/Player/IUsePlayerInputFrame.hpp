#pragma once

#include "Types.hpp"

// 0x4 bytes, as far as is known
class IUsePlayerInputFrame
{
public:
    virtual void resetTriggerFrames() = 0; // v00
    virtual void setInvalidFrame(s32 frame) = 0; // v04

};
