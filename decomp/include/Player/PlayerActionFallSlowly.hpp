#pragma once

#include "Player/PlayerActionAir.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionFallSlowly;
class PlayerActionParts;
class PlayerFallSlowlyState;
struct S_001B9040_0;

// 0x8 bytes, as far as is known
struct S_001B9040_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// A raccoon's fall with the tail wagging.
// 0x60 bytes, as far as is known
class PlayerActionFallSlowly : public PlayerActionAir
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionFallSlowly, PlayerActionAir);
    PlayerActionFallSlowly(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerFallSlowlyState* state); // 001B9040
    virtual void move(); // 001B8EE8 v10
    virtual void setup(); // 001B8E54 v14
    virtual void updateFront(); // 001B8C18 v1C
    virtual f32 getGravityAccel(); // 0032EBD4 v20
    virtual f32 getMaxFallSpeed(); // 0032EBDC v24
    virtual const char* getFallAnimName(); // 0032EC40 v2C

    PlayerFallSlowlyState* mState; // 58
    f32 mGravityAccel; // 5C
};
