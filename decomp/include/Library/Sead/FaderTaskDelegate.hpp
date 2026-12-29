#pragma once

#include "Types.hpp"

namespace sead { class FaderTaskBase; }
namespace sead { class FaderTaskDelegate; }

// 0x10 bytes, as far as is known
class sead::FaderTaskDelegate
{
public:
    virtual void invoke(); // 0039AB34 v00

    sead::FaderTaskBase* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
