#pragma once

#include "Player/PlayerActionAir.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionBindEndJump;
class PlayerActionParts;
class PlayerBindPuppetInfo;
struct S_001963D4;
struct S_001963D4_0;

// 0x10 bytes, as far as is known
struct S_001963D4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001963D4
{
    S_001963D4_0* unk0; // 0
};

// The player jumps off something that held them; the holder gives the animation, gravity and what the pad may do.
// 0x5c bytes, as far as is known
class PlayerActionBindEndJump : public PlayerActionAir
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionBindEndJump, PlayerActionAir);
    PlayerActionBindEndJump(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerBindPuppetInfo* bindPuppetInfo); // 001963D4
    virtual void setup(); // 00196310 v14
    virtual f32 getGravityAccel(); // 0032CA10 v20

    PlayerBindPuppetInfo* mBindPuppetInfo; // 58
};
