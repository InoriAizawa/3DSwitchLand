#include "Player/PlayerActionDamageSmall.hpp"

#include "Player/PlayerCollision.hpp"
#include "Player/PlayerDamageKeeper.hpp"
#include "Player/PlayerGravityAdd.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSound.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionDamageSmall::moveCollision()
{
    PlayerCollision* collision = mCollision;
    bool v = collision->isOnGround();
    PlayerCollision* collision2 = mCollision;
    if (!v) {
        collision2->moveInAir();
        return;
    }
    collision2->moveOnGround();
}

void PlayerActionDamageSmall::setup()
{
    s32 actionName[2];
    PlayerProperty* property = mProperty;
    property->mVelocity.x = 0.0f;
    property->mVelocity.y = 0.0f;
    property->mVelocity.z = 0.0f;
    IUsePlayerAnimator* animator = mAnimator;
    new (((sead::SafeString*)actionName)) sead::SafeString("DamageSmall");
    animator->startAnim((*(sead::SafeString*)actionName));
    PlayerDamageKeeper* damageKeeper = mDamageKeeper;
    damageKeeper->damage();
}

void PlayerActionDamageSmall::move()
{
    rp::addPlayerGravity(mProperty);
}

void PlayerActionDamageSmall::end()
{
    PlayerDamageKeeper* damageKeeper = mDamageKeeper;
    damageKeeper->startInvalid();
}

PlayerActionDamageSmall::PlayerActionDamageSmall(IUsePlayerAnimator* animator, PlayerProperty* property, PlayerInput* input, PlayerCollision* collision, PlayerSound* sound, PlayerDamageKeeper* damageKeeper)
{
    mAnimator = animator;
    mProperty = property;
    mInput = input;
    mCollision = collision;
    mSound = sound;
    mDamageKeeper = damageKeeper;
}
