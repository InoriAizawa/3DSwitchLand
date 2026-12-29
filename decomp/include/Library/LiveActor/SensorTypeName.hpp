#pragma once

#include "Library/LiveActor/HitSensorType.hpp"

// 0x8 bytes, as far as is known
class SensorTypeName
{
public:
    const char* mName; // 0
    HitSensorType mType; // 4
};
