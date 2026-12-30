#pragma once

#include "Player/PlayerActionBrakeAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"

class PlayerActionParts;

// 0x10 bytes, as far as is known
class PlayerActionSquatEnd : public PlayerActionBrakeAnim
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionSquatEnd, PlayerActionBrakeAnim);
    PlayerActionSquatEnd(PlayerActionParts* parts); // 00196EAC
    virtual void setup(); // 00196E74 v14
    virtual void end(); // 00196E98 v18

};
