#pragma once

#include "Types.hpp"

namespace al { class HitSensor; }

// 0x1 bytes, as far as is known
class PlayerBindJudge
{
public:
    bool isEnableBind(al::HitSensor* sensor, al::HitSensor* bindSensor); // 00326CFC

    u8 unk0[0x1];
};
