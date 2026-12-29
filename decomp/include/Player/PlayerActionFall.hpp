#pragma once

#include "Player/PlayerActionAir.hpp"
#include "System/RuntimeTypeInfo.hpp"

class PlayerActionParts;

// 0x58 bytes, as far as is known
class PlayerActionFall : public PlayerActionAir
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionFall, PlayerActionAir);
    PlayerActionFall(PlayerActionParts* parts, PlayerActionFlag_4* a2); // 00171D5C
    virtual void moveCollision(); // 002592D4 v0C
    virtual void move(); // 00258CCC v10
    virtual void setup(); // 00171CF8 v14

};
