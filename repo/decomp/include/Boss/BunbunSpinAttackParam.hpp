#pragma once

#include "Types.hpp"

class BunbunSpinAttackParam;
struct S_C_003CF634_18_10;
struct S_C_003CF634_18_4;
namespace al { class ActorParamMove; }

// 0x14 bytes, as far as is known
class BunbunSpinAttackParam
{
public:
    s32* mAttackTime; // 0
    al::ActorParamMove* mSignMove; // 4
    al::ActorParamMove* mNearMove; // 8
    al::ActorParamMove* mFarMove; // C
    al::ActorParamMove* mStopMove; // 10
};

// 0x10 bytes, as far as is known
struct S_C_003CF634_18_4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_C_003CF634_18_10
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};
