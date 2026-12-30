#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class Koopa;
class KoopaFires;
class KoopaStateFire;
class KoopaStateFireNrvStart;
struct S_0014292C_68;
struct S_0014295C_68;
struct S_0014298C_68;
struct S_0014D248;
struct S_C_003C9044_10;

// 0x18 bytes, as far as is known
struct S_0014292C_68
{
    u8 unk0[0x14];
    KoopaFires* unk14; // 14
};

// 0x1c bytes, as far as is known
struct S_0014295C_68
{
    u8 unk0[0x18];
    KoopaFires* unk18; // 18
};

// 0x18 bytes, as far as is known
struct S_0014298C_68
{
    u8 unk0[0x14];
    KoopaFires* unk14; // 14
};

// 0xc bytes, as far as is known
struct S_0014D248
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_003C9044_10
{
    u8 unk0[0x4];
};

// Shoots a few fires in a row: straight ahead from afar, or at the player when near.
// 0x20 bytes
class KoopaStateFire : public al::NerveStateBase
{
public:
    KoopaStateFire(Koopa* koopa, bool isNear, sead::Vector3f* mouthOffset); // 0014D248
    virtual void appear(); // 0014D1F4 v10
    void shoot(); // 0014D0CC

    Koopa* mKoopa; // C
    s32 mFireCount; // 10
    s32 mFireNum; // 14
    bool mIsNear; // 18
    u8 unk19[0x3];
    sead::Vector3f* mMouthOffset; // 1C
};

extern KoopaStateFireNrvStart sKoopaStateFireNrvStart;
