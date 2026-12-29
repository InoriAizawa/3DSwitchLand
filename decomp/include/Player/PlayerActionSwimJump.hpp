#pragma once

#include "Player/PlayerActionAir.hpp"
#include "System/RuntimeTypeInfo.hpp"

class PlayerActionParts;

// The jump out of the water from the surface.
// 0x58 bytes, as far as is known
class PlayerActionSwimJump : public PlayerActionAir
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionSwimJump, PlayerActionAir);
    PlayerActionSwimJump(PlayerActionParts* parts, PlayerActionFlag_4* flag); // 001974B8
    virtual void setup(); // 00197348 v14

};
