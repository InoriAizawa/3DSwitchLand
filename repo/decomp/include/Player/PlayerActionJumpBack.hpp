#pragma once

#include "Player/PlayerActionAir.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;
class PlayerActionSquat_4;
class PlayerCollisionSizeChanger;
class PlayerTrigger;

// The backward somersault out of a squat; a charged squat makes it higher.
// 0x64 bytes, as far as is known
class PlayerActionJumpBack : public PlayerActionAir
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionJumpBack, PlayerActionAir);
    PlayerActionJumpBack(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerTrigger* trigger, PlayerCollisionSizeChanger* collisionSizeChanger, PlayerActionSquat_4* jumpCharge); // 0019DC40
    virtual void move(); // 0019DB70 v10
    virtual void setup(); // 0019D96C v14
    virtual void end(); // 0019DC1C v18
    virtual f32 getGravityAccel(); // 0032DBD4 v20

    PlayerTrigger* mTrigger; // 58
    PlayerCollisionSizeChanger* mCollisionSizeChanger; // 5C
    PlayerActionSquat_4* mJumpCharge; // 60
};
