#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00194828;
struct S_00194828_10;
struct S_00194828_C;
namespace al { class PropellerCameraNrvAir; }
namespace al { class PropellerCameraNrvEnd; }
namespace al { class PropellerCameraNrvFallStart; }
namespace al { class PropellerCameraNrvFlyStart; }

// 0x34 bytes, as far as is known
struct S_00194828_C
{
    u8 unk0[0x4];
    sead::Matrix34f unk4; // 4
};

// 0x34 bytes, as far as is known
struct S_00194828_10
{
    u8 unk0[0x4];
    sead::Matrix34f unk4; // 4
};

// 0x14 bytes, as far as is known
struct S_00194828
{
    u8 unk0[0x8];
    u8* unk8; // 8
    S_00194828_C* unkC; // C
    S_00194828_10* unk10; // 10
};

extern al::PropellerCameraNrvAir sPropellerCameraNrvAir;
extern al::PropellerCameraNrvFlyStart sPropellerCameraNrvFlyStart;
extern al::PropellerCameraNrvFallStart sPropellerCameraNrvFallStart;
extern al::PropellerCameraNrvEnd sPropellerCameraNrvEnd;
