#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class KoopaFire;
class KoopaFires;
struct S_0014CC28_68;
struct S_0014CC28_68_14_0;
struct S_0014CC28_68_14_0_0;
struct S_0014CC28_68_14_0_0_0;
namespace al { class ActorInitInfo; }

// 0x18 bytes, as far as is known
struct S_0014CC28_68
{
    u8 unk0[0x14];
    KoopaFires* unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_0014CC28_68_14_0
{
    S_0014CC28_68_14_0_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_0014CC28_68_14_0_0_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_0014CC28_68_14_0_0
{
    S_0014CC28_68_14_0_0_0* unk0; // 0
};

// The flames that Bowser can shoot, in a ring: the first is taken out and comes back at the end.
// 0x18 bytes, as far as is known
class KoopaFires
{
public:
    KoopaFires(void* parts, const al::ActorInitInfo& info, const char* fireName, s32 num); // 0025A838
    KoopaFire* shoot(const sead::Vector3f& trans, const sead::Vector3f& velocity, s32 lifeTime, const char* effectName); // 002674A4

    KoopaFire** mFires; // 0
    s32 mMaxFireNum; // 4
    s32 mFirstFireIndex; // 8
    s32 mFireNum; // C
    f32 mScaleRate; // 10
    f32 mSpeedRate; // 14
};
