#pragma once

#include "Player/PlayerActionAir.hpp"
#include "System/RuntimeTypeInfo.hpp"

class PlayerActionParts;

// The player falls after something that held them let go of them without a jump.
// 0x58 bytes, as far as is known
class PlayerActionBindEndFall : public PlayerActionAir
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionBindEndFall, PlayerActionAir);
    PlayerActionBindEndFall(PlayerActionParts* parts, PlayerActionFlag_4* flag); // 001962F8
    virtual void moveCollision(); // 001962F0 v0C
    virtual void move(); // 001962F4 v10

};
