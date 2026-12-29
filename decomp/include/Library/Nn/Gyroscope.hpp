#pragma once

#include "Types.hpp"

namespace nn { namespace hid { class Gyroscope; } }
namespace nn { namespace hid { class GyroscopeLowLifoRing; } }

// 0xc bytes, as far as is known
class nn::hid::Gyroscope
{
public:
    u8 unk0[0x4];
    s32 mEvent; // 4
    nn::hid::GyroscopeLowLifoRing* mRing; // 8
};
