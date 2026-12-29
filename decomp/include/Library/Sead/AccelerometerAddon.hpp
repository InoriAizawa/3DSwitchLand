#pragma once

#include "Library/Sead/ControllerAddon.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class AccelerometerAddon; }

// 0x4 bytes, as far as is known
class sead::AccelerometerAddon : public sead::ControllerAddon
{
public:
    SEAD_RTTI_OVERRIDE(sead::AccelerometerAddon, sead::ControllerAddon);
};
