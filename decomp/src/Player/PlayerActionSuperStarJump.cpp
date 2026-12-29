#include "Player/PlayerActionSuperStarJump.hpp"

#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionJump.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollisionSizeChanger.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerJumpSpeed.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionSuperStarJump::setup()
{
    s32 string[2];
    resetJumpHoldTimer();
    PlayerProperty* property = mParts->mProperty;
    f32 x = rp::calcJumpSpeed(property->mVelocity, property->mUpVec, 1.0f);
    PlayerActionParts* parts = mParts;
    rp::startPlayerJump(parts->mProperty, parts->mInput, parts->mCollision, x);
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string)) sead::SafeString("JumpSuperStar");
    animator->startAnim((*(sead::SafeString*)string));
    PlayerActionAir::setup();
}

void PlayerActionSuperStarJump::end()
{
    PlayerActionAir::end();
}

PlayerActionSuperStarJump::PlayerActionSuperStarJump(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerCollisionSizeChanger* collisionSizeChanger)
    : PlayerActionAir(parts, flag)
{
    mCollisionSizeChanger = collisionSizeChanger;
    PlayerConst* playerConst = rp::getPlayerConst();
    createJumpHoldTimer(playerConst->getSuperStarJumpHoldFrame());
}
