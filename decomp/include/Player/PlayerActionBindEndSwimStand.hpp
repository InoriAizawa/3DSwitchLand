#pragma once

#include "Player/PlayerActionSwimStand.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerActionBindEndSwimStand;
class PlayerActionParts;
class PlayerAttack;
class PlayerBindPuppetInfo;
class PlayerBodyTilt;
class PlayerTrigger;
class PlayerVerticalLimitSkipFlag;
class PlayerWaterFlow;
struct S_C_003D1784_34;
struct S_C_003D1784_34_0;
struct S_C_003D1784_3C;

// 0x10 bytes, as far as is known
struct S_C_003D1784_34_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x80 bytes, as far as is known
struct S_C_003D1784_3C
{
    u8 unk0; // 0
    u8 unk1[0x7e];
    u8 unk7F; // 7F
};

// 0x4 bytes, as far as is known
struct S_C_003D1784_34
{
    S_C_003D1784_34_0* unk0; // 0
};

// Swims in place after an object let go of the player under water; the object may give the animation that starts it.
// 0xc4 bytes, as far as is known
class PlayerActionBindEndSwimStand : public PlayerActionSwimStand
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionBindEndSwimStand, PlayerActionSwimStand);
    PlayerActionBindEndSwimStand(PlayerActionParts* parts, PlayerAttack* attack, PlayerTrigger* trigger, PlayerWaterFlow* waterFlow, PlayerBodyTilt* bodyTilt, PlayerVerticalLimitSkipFlag* upperPunchFlag, PlayerBindPuppetInfo* bindPuppetInfo); // 002D2324
    virtual void setup(); // 002D2064 v14

    PlayerBindPuppetInfo* mBindPuppetInfo; // 34
    sead::FixedSafeString<128> mBindEndAnimName; // 38
};
