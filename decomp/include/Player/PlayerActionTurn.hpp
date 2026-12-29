#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerActionConditionActionEndFall.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerActionTurn;
class PlayerGroundSpeedAverage;
struct S_C_003CD920_10;

// 0x4 bytes, as far as is known
struct S_C_003CD920_10
{
    u8 unk0[0x4];
};

// The player turns around on the spot, sliding a little.
// 0x20 bytes, as far as is known
class PlayerActionTurn : public PlayerAction, public IUsePlayerActionEnd
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionTurn, PlayerAction);
    PlayerActionTurn(PlayerActionParts* parts, PlayerGroundSpeedAverage* groundSpeedAverage); // 001818F4
    virtual bool isEnd(); // v08
    virtual void moveCollision(); // 00181568 v0C
    virtual void move(); // 00181648 v10
    virtual void setup(); // 0018157C v14
    virtual void end(); // 001818C4 v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C

    PlayerActionParts* mParts; // 8
    PlayerGroundSpeedAverage* mGroundSpeedAverage; // C
    s32 mFrame; // 10
    sead::Vector3f mTargetFront; // 14
};
