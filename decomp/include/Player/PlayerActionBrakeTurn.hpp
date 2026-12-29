#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionBrakeTurn;
class PlayerActionParts;
struct S_0017493C;
struct S_0027C8B4;

// 0x60 bytes, as far as is known
struct S_0017493C
{
    u8 unk0[0xc];
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x18];
    sead::Matrix34f unk30; // 30
};

// 0x30 bytes, as far as is known
struct S_0027C8B4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// The turn after braking; the animation turns the model by itself, so the front is swapped at its end.
// 0x8 bytes, as far as is known
class PlayerActionBrakeTurn : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionBrakeTurn, PlayerAction);
    PlayerActionBrakeTurn(PlayerActionParts* parts); // 001749C0
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 00174854 v0C
    virtual void move(); // 002589E4 v10
    virtual void setup(); // 0017489C v14
    virtual void end(); // 0017493C v18

    PlayerActionParts* mParts; // 4
};

void clearMatrix(sead::Matrix34f* out); // 0027C8B4
