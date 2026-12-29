#pragma once

#include "Player/PlayerActionDead.hpp"
#include "System/RuntimeTypeInfo.hpp"

class IUsePlayerAnimator;
class IUsePlayerBind;
class PlayerAreaChecker;
class PlayerAttack;
class PlayerCameraPosition;
class PlayerCollision;
class PlayerInput;
class PlayerProperty;
class PlayerWearBox;

// The player dies while an object holds it: gets away from that first.
// 0x28 bytes, as far as is known
class PlayerActionBindDead : public PlayerActionDead
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionBindDead, PlayerActionDead);
    PlayerActionBindDead(IUsePlayerAnimator* animator, PlayerProperty* property, PlayerInput* input, PlayerCollision* collision, PlayerCameraPosition* cameraPosition, PlayerAreaChecker* areaChecker, IUsePlayerBind* bindable, PlayerWearBox* wearBox, PlayerAttack* attack); // 001B71F8
    virtual void setup(); // 0019D7BC v14

    IUsePlayerBind* mBindable; // 24
};
