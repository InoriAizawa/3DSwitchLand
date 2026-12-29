#include "Player/PlayerActionWallHitLand.hpp"

#include "Player/PlayerActionLand.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollisionSizeChanger.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerStandUpChecker.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionWallHitLand::setup()
{
    s32 string2[2];
    s32 string[3];
    s32 v5;
    PlayerActionLand::setup();
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string2)) sead::SafeString("WallHitLand");
    if (animator->isAnim((*(sead::SafeString*)string2))) {
        PlayerStandUpChecker* standUpChecker = mStandUpChecker;
        if (!standUpChecker->isEnableStandUp()) {
            v5 = 1;
            goto L18;
        }
    }
    v5 = 0;
L18:;
    if (v5 != 0) {
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        new (((sead::SafeString*)string)) sead::SafeString("WallHitLandSquat");
        animator2->startAnim((*(sead::SafeString*)string));
    }
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->startSquat();
}

void PlayerActionWallHitLand::end()
{
    PlayerActionLand::end();
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->endSquat();
}

PlayerActionWallHitLand::PlayerActionWallHitLand(PlayerActionParts* parts, PlayerCollisionSizeChanger* collisionSizeChanger, PlayerStandUpChecker* standUpChecker)
    : PlayerActionLand(parts)
{
    mIsAttackValid = false;
    mCollisionSizeChanger = collisionSizeChanger;
    mStandUpChecker = standUpChecker;
}
