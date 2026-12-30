#pragma once

#include "Math/Vector.hpp"

namespace nn { namespace hid { class Direction; } }

// 0x24 bytes, as far as is known
class nn::hid::Direction
{
public:
    sead::Vector3f x; // 0
    sead::Vector3f y; // C
    sead::Vector3f z; // 18
};
