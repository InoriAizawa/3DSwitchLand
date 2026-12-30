#pragma once

#include "Player/PlayerActionConditionActionCancelMove.hpp"
#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;

// 0x14 bytes, as far as is known
class PlayerActionLand : public PlayerAction, public IUsePlayerActionEnd, public IUsePlayerActionCancel
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionLand, PlayerAction);
    PlayerActionLand(PlayerActionParts* parts); // 00173F04
    virtual bool isEnd(); // v08
    virtual void moveCollision(); // 00173BC0 v0C
    virtual void move(); // 00173EDC v10
    virtual void setup(); // 00173BD4 v14
    virtual void end(); // 00173EE0 v18
    virtual bool isEnableCancel(); // v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20

    PlayerActionParts* mParts; // C
    bool mIsAttackValid; // 10
    u8 unk11[0x3];
};
