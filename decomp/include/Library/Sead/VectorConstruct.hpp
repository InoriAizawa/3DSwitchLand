#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace sead { class Plane3f; }
namespace sead { class ProcessMeterSection; }
namespace sead { class ProcessMeterSectionBuffer; }

// 0x8 bytes, as far as is known
class sead::ProcessMeterSectionBuffer
{
public:
    ProcessMeterSectionBuffer(); // 0039AAAC

    s32 mSize; // 0
    sead::ProcessMeterSection* mBuffer; // 4
};

// 0x10 bytes, as far as is known
class sead::Plane3f
{
public:
    Plane3f(); // 0039AABC

    sead::Vector3f mNormal; // 0
    f32 mDistance; // C
};

void constructQuatf(sead::Quatf* quat); // 0039AAA8
void constructVector2f(sead::Vector2f* vector); // 0039AADC
void constructVector3f(sead::Vector3f* vector); // 0039AAE0
