#pragma once

#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class IUsePlayerAnimator;
class PlayerAreaChecker;
class PlayerAttack;
class PlayerCameraPosition;
class PlayerCollision;
class PlayerInput;
class PlayerProperty;
class PlayerWearBox;

// The player has died: hangs still in front of the camera and plays the animation, in the water one of its own.
// 0x24 bytes, as far as is known
class PlayerActionDead : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionDead, PlayerAction);
    PlayerActionDead(IUsePlayerAnimator* animator, PlayerProperty* property, PlayerInput* input, PlayerCollision* collision, PlayerCameraPosition* cameraPosition, PlayerAreaChecker* areaChecker, PlayerWearBox* wearBox, PlayerAttack* attack); // 0019D948
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 0019D7AC v0C
    virtual void move(); // 0019D8C4 v10
    virtual void setup(); // 0019D7E0 v14
    virtual void end(); // 0019D938 v18

    IUsePlayerAnimator* mAnimator; // 4
    PlayerProperty* mProperty; // 8
    PlayerInput* mInput; // C
    PlayerCollision* mCollision; // 10
    PlayerCameraPosition* mCameraPosition; // 14
    PlayerAreaChecker* mAreaChecker; // 18
    PlayerWearBox* mWearBox; // 1C
    PlayerAttack* mAttack; // 20
};
