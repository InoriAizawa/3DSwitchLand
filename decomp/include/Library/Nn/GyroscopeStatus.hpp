#pragma once

#include "Library/Nn/Direction.hpp"
#include "Math/Vector.hpp"

namespace nn { namespace hid { class GyroscopeStatus; } }

// 0x3c bytes, as far as is known
class nn::hid::GyroscopeStatus
{
public:
    GyroscopeStatus(); // 001F479C

    sead::Vector3f speed; // 0
    sead::Vector3f angle; // C
    nn::hid::Direction direction; // 18
};
