#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PunpunBoomerangNrvBrake;
class PunpunBoomerangNrvCatch;
class PunpunBoomerangNrvHold;
class PunpunBoomerangNrvReturn;
class PunpunBoomerangNrvStop;
struct S_001664F8_0;
struct S_0025CC48_84;
namespace al { class LiveActor; }

// 0x8 bytes, as far as is known
struct S_001664F8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0025CC48_84
{
    u8 unk0[0x4];
};

namespace rp { void tryAppearPopCoin(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Vector3f& dir); } // 0025CB8C
namespace rp { void appearCountUpCoinAt(al::LiveActor* actor, const sead::Vector3f& trans); } // 0025CBF0

extern PunpunBoomerangNrvHold sPunpunBoomerangNrvHold;
extern PunpunBoomerangNrvBrake sPunpunBoomerangNrvBrake;
extern PunpunBoomerangNrvStop sPunpunBoomerangNrvStop;
extern PunpunBoomerangNrvReturn sPunpunBoomerangNrvReturn;
extern PunpunBoomerangNrvCatch sPunpunBoomerangNrvCatch;
