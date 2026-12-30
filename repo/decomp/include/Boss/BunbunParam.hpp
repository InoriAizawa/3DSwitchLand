#pragma once

#include "Types.hpp"

class BunbunParam;
struct S_C_003D287C_78_0;
namespace al { class ActorParamMove; }

// 0x4 bytes, as far as is known
struct S_C_003D287C_78_0
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
class BunbunParam
{
public:
    s32* mAfterDieTime; // 0
    al::ActorParamMove* mStopMove; // 4
};

// 0x10 bytes, as far as is known
class al::ActorParamMove
{
public:
    f32 mMoveAccel; // 0
    f32 mGravity; // 4
    f32 mMoveFriction; // 8
    f32 mTurnSpeedDegree; // C
};
