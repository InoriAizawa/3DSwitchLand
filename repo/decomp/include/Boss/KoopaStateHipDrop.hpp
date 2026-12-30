#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class Koopa;
class KoopaStateHipDrop;
class KoopaStateHipDropNrvStart;
class KoopaStateHipDropParam;
struct S_001429B4_6C;
struct S_C_003CD650_10_10;
struct S_C_003CD650_10_14;
struct S_C_003CD650_10_18;
struct S_C_003CD650_10_1C;
struct S_C_003CD650_14;

// 0x38 bytes, as far as is known
struct S_001429B4_6C
{
    u8 unk0[0x2c];
    sead::Vector3f unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_C_003CD650_10_14
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CD650_14
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CD650_10_18
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CD650_10_1C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CD650_10_10
{
    s32 unk0; // 0
};

// 0x20 bytes, as far as is known
class KoopaStateHipDropParam
{
public:
    f32* mJumpHeight; // 0
    f32* mPredictDistance; // 4
    f32* mGoAroundDistance; // 8
    f32* mTurnDegree; // C
    s32* mTakeoffStep; // 10
    s32* mLandStep; // 14
    s32* mLandVibrationStep; // 18
    s32* mBeamVibrationStep; // 1C
};

// Jumps up and comes down on the player; the landing sends a ring of fire over the floor.
// 0x18 bytes
class KoopaStateHipDrop : public al::NerveStateBase
{
public:
    KoopaStateHipDrop(Koopa* koopa); // 001807C4
    virtual void appear(); // 001807AC v10
    void updateJump(); // 00180608
    void selectMovePoint(); // 001806A4

    Koopa* mKoopa; // C
    KoopaStateHipDropParam* mParam; // 10
    s32 mJumpStep; // 14
};

extern KoopaStateHipDropNrvStart sKoopaStateHipDropNrvStart;
