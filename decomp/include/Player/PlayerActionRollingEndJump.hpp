#pragma once

#include "Player/PlayerActionJump.hpp"
#include "System/RuntimeTypeInfo.hpp"

class PlayerActionFlag_4;
class PlayerActionMove_8;
class PlayerActionParts;
class PlayerGroundSpeedAverage;
class PlayerMoveDistance;

// The common jump that ends a roll when squat isn't held; it begins with no more than dash speed.
// 0x70 bytes, as far as is known
class PlayerActionRollingEndJump : public PlayerActionJump
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionRollingEndJump, PlayerActionJump);
    PlayerActionRollingEndJump(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerJumpCounter* jumpCounter, PlayerGroundSpeedAverage* groundSpeedAverage, PlayerActionMove_8* moveFrameResetter, PlayerMoveDistance* moveDistance); // 001BAE80
    virtual void setup(); // 001BAD88 v14

};
