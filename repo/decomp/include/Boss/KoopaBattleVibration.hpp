#pragma once

#include "Library/Effect/Effect.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class KoopaBattleVibration;
class KoopaSequenceLastNrvDash;
class KoopaSequenceLastNrvDashAttack;
class KoopaSequenceLastNrvDecide;
class KoopaSequenceLastNrvDemoBlowDamage;
class KoopaSequenceLastNrvDemoEnd;
class KoopaSequenceLastNrvFireLong;
class KoopaSequenceLastNrvFireNear;
class KoopaSequenceLastNrvFirePlayer;
class KoopaSequenceLastNrvJumpHorizontal;
class KoopaSequenceLastNrvReappear;
class KoopaSequenceLastNrvTailAttack;
class KoopaSequenceLastNrvThrow;
class KoopaSequenceLastNrvThrowBarrel;
class KoopaSequenceLastNrvTurn;
struct S_001420E4_68;
struct S_001420E4_68_14;
struct S_001420E4_68_18;
struct S_0014222C_64;
struct S_00142268_64;
struct S_00142268_68;
struct S_00189224_0;
struct S_001892F0;
struct S_00326820_68;
namespace al { class LiveActor; }

// 0x8 bytes, as far as is known
struct S_0014222C_64
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x14 bytes, as far as is known
struct S_00142268_68
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x8 bytes, as far as is known
struct S_00142268_64
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00189224_0
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_001892F0
{
    u8 unk0[0x4];
    S_001EA314 unk4; // 4
};

// 0x14 bytes, as far as is known
struct S_00326820_68
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x1c bytes, as far as is known
struct S_001420E4_68
{
    u8 unk0[0x14];
    S_001420E4_68_14* unk14; // 14
    S_001420E4_68_18* unk18; // 18
};

// 0x18 bytes, as far as is known
struct S_001420E4_68_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
    f32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_001420E4_68_18
{
    u8 unk0[0x10];
    f32 unk10; // 10
    f32 unk14; // 14
};

// Shakes the room of the last fight from time to time and lets debris fall.
// 0x1c bytes, as far as is known
class KoopaBattleVibration
{
public:
    KoopaBattleVibration(al::LiveActor* koopa); // 001892F0
    void update(al::LiveActor* koopa); // 00189224

    s32 mStep; // 0
    sead::Vector3f mDebrisTrans; // 4
    sead::Vector3f mSmallDebrisTrans; // 10
};

extern KoopaSequenceLastNrvDecide sKoopaSequenceLastNrvDecide;
extern KoopaSequenceLastNrvTurn sKoopaSequenceLastNrvTurn;
extern KoopaSequenceLastNrvJumpHorizontal sKoopaSequenceLastNrvJumpHorizontal;
extern KoopaSequenceLastNrvFirePlayer sKoopaSequenceLastNrvFirePlayer;
extern KoopaSequenceLastNrvFireNear sKoopaSequenceLastNrvFireNear;
extern KoopaSequenceLastNrvFireLong sKoopaSequenceLastNrvFireLong;
extern KoopaSequenceLastNrvTailAttack sKoopaSequenceLastNrvTailAttack;
extern KoopaSequenceLastNrvThrow sKoopaSequenceLastNrvThrow;
extern KoopaSequenceLastNrvThrowBarrel sKoopaSequenceLastNrvThrowBarrel;
extern KoopaSequenceLastNrvDash sKoopaSequenceLastNrvDash;
extern KoopaSequenceLastNrvDashAttack sKoopaSequenceLastNrvDashAttack;
extern KoopaSequenceLastNrvDemoBlowDamage sKoopaSequenceLastNrvDemoBlowDamage;
extern KoopaSequenceLastNrvReappear sKoopaSequenceLastNrvReappear;
extern KoopaSequenceLastNrvDemoEnd sKoopaSequenceLastNrvDemoEnd;
