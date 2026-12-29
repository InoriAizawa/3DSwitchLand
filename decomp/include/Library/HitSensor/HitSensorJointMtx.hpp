#pragma once

#include "Types.hpp"

struct S_001DEA74;
struct S_001DEB04;
namespace al { class LayoutActor; }
namespace al { class LiveActor; }

// 0x8 bytes, as far as is known
struct S_001DEA74
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001DEB04
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

namespace al { void setHitSensorJointMtx(al::LiveActor* actor, const char* sensorName, const char* jointName); } // 001DEA40
namespace al { void setPaneNumberDigit2(al::LayoutActor* layout, const char* paneName, s32 number, s32 start); } // 001DEA74
namespace al { void setPaneNumberDigit3(al::LayoutActor* layout, const char* paneName, s32 number, s32 start); } // 001DEB04
