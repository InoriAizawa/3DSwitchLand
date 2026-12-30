#pragma once

#include "Boss/ThrowObjQueue.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class Koopa;
class KoopaStateThrowGorori;
class KoopaStateThrowGororiNrvThrow;
class KoopaStateThrowGororiNrvThrowBig;
class KoopaStateThrowGororiNrvThrowStart;
class KoopaStateThrowGororiNrvThrowStartBig;
class KoopaStateThrowGororiNrvWait;
struct S_00305EB8_0;
struct S_C_003CAA78_10;
struct S_C_003CAA78_18;
struct S_C_003CAA78_1C;
struct S_C_003CAA78_20;
namespace al { class ActorInitInfo; }

// 0x4 bytes, as far as is known
struct S_C_003CAA78_10
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_00305EB8_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_C_003CAA78_18
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CAA78_20
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003CAA78_1C
{
    u8 unk0[0x4];
};

// Bowser throws rolling rocks at the player until the player is in the range of the move point; every third one is a big one.
// 0x30 bytes
class KoopaStateThrowGorori : public al::NerveStateBase
{
public:
    KoopaStateThrowGorori(Koopa* koopa, const al::ActorInitInfo& info); // 0015F21C
    virtual void appear(); // 0015EFE8 v10
    void throwToPlayer(f32 speed, f32 offsetX, f32 offsetY, f32 offsetZ); // 0015F008

    Koopa* mKoopa; // C
    ThrowObjQueue mGororis; // 10
    s32 mThrowCount; // 20
    sead::Vector3f mHoldOffset; // 24
};

extern KoopaStateThrowGororiNrvWait sKoopaStateThrowGororiNrvWait;
extern KoopaStateThrowGororiNrvThrowStart sKoopaStateThrowGororiNrvThrowStart;
extern KoopaStateThrowGororiNrvThrow sKoopaStateThrowGororiNrvThrow;
extern KoopaStateThrowGororiNrvThrowStartBig sKoopaStateThrowGororiNrvThrowStartBig;
extern KoopaStateThrowGororiNrvThrowBig sKoopaStateThrowGororiNrvThrowBig;
extern f32 sGororiThrowOffset[3];
extern sead::Vector3f sGororiThrowTargetOffset;
extern sead::Vector3f sGororiBigHoldOffsetStart;
extern sead::Vector3f sGororiBigHoldOffsetEnd;
