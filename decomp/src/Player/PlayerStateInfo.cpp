#include "Player/C_003F37E8.hpp"
#include "Player/PlayerActionBindEndSwimStand.hpp"
#include "Player/PlayerActionFallDown.hpp"
#include "Player/PlayerActionGraphCurrent.hpp"
#include "Player/PlayerActionHipDrop.hpp"
#include "Player/PlayerActionMove.hpp"
#include "Player/PlayerActionStatue.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerActionSwimHipDrop.hpp"
#include "Player/PlayerActionSwimSquat.hpp"
#include "Player/PlayerActionSwimStand.hpp"
#include "Player/PlayerActionSwimSurface.hpp"
#include "Player/PlayerActionSwimTrample.hpp"
#include "Player/PlayerActionWait.hpp"
#include "Player/PlayerActionWallSlide.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerFigureBlinker.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerStateInfo.hpp"
#include "System/Heap.hpp"

bool PlayerStateInfo::isBindAction()
{
    return mActionGraph->isCurrentActionBind();
}

PlayerStateInfo::PlayerStateInfo(PlayerParts* parts, PlayerActionGraph* actionGraph, PlayerCollision* collision, PlayerFigureBlinker* figureBlinker, PlayerAttack* attack)
{
    mCollision = collision;
    mParts = parts;
    mActionGraph = actionGraph;
    mBindFrameCounter = new PlayerBindFrameCounter(actionGraph);
    mIsJump = false;
    mFigureBlinker = figureBlinker;
    mIsFallSlowly = false;
    mAttack = attack;
}

bool PlayerStateInfo::isBind()
{
    return rp::isActionBind(mActionGraph->getCurrentAction());
}

bool PlayerStateInfo::isBindLong()
{
    return mBindFrameCounter->mFrame > 0x5A ? 1 : 0;
}

bool PlayerStateInfo::isJumpStart()
{
    return mIsJump && mParts->mIsActionChanged ? 1 : 0;
}

bool PlayerStateInfo::isOnGround()
{
    PlayerCollision* collision = mCollision;
    return collision->isOnGround();
}

bool PlayerStateInfo::isBlinkFigure()
{
    PlayerFigureBlinker* figureBlinker = mFigureBlinker;
    return figureBlinker->isBlink();
}

bool PlayerStateInfo::isWallSlide()
{
    PlayerAction* currentAction = mActionGraph->getCurrentAction();
    return sead::IsDerivedFrom<PlayerActionWallSlide>(currentAction) ? 1 : 0;
}

bool PlayerStateInfo::isHipDrop()
{
    PlayerAction* action = mActionGraph->getCurrentAction();
    if (sead::IsDerivedFrom<PlayerActionHipDrop>(action)) return true;
    if (sead::IsDerivedFrom<PlayerActionStatue>(action)) {
        PlayerProperty* property = mParts->mProperty;
        if (0.0f > property->mVelocity.x * property->mOppositeGravity.x + property->mVelocity.y * property->mOppositeGravity.y + property->mVelocity.z * property->mOppositeGravity.z) return true;
    }
    return sead::IsDerivedFrom<PlayerActionSwimDive>(action) || sead::IsDerivedFrom<PlayerActionSwimHipDrop>(action);
}

bool PlayerStateInfo::isSwim()
{
    PlayerAction* currentAction = mActionGraph->getCurrentAction();
    if (!sead::IsDerivedFrom<PlayerActionSwimStand>(currentAction)) {
        if (!sead::IsDerivedFrom<PlayerActionBindEndSwimStand>(currentAction)) {
            if (!sead::IsDerivedFrom<PlayerActionSwimHipDrop>(currentAction)) {
                if (!sead::IsDerivedFrom<PlayerActionSwimDive>(currentAction)) {
                    if (!sead::IsDerivedFrom<PlayerActionSwimSquat>(currentAction)) {
                        if (!sead::IsDerivedFrom<PlayerActionSwimTrample>(currentAction)) return false;
                    }
                }
            }
        }
    }
    return true;
}

bool PlayerStateInfo::isStatue()
{
    PlayerAction* currentAction = mActionGraph->getCurrentAction();
    return sead::IsDerivedFrom<PlayerActionStatue>(currentAction) ? 1 : 0;
}

bool PlayerStateInfo::isWaitOrMove()
{
    PlayerAttack* attack = mAttack;
    if (!attack->isAttacking()) {
        PlayerAction* currentAction = mActionGraph->getCurrentAction();
        if (!sead::IsDerivedFrom<PlayerActionMove>(currentAction)) {
            if (!sead::IsDerivedFrom<PlayerActionWait>(currentAction)) {
                if (!sead::IsDerivedFrom<PlayerActionSwimStand>(currentAction)) {
                    if (!sead::IsDerivedFrom<PlayerActionBindEndSwimStand>(currentAction)) return false;
                }
            }
        }
        return true;
    }
    return false;
}

bool PlayerStateInfo::isSwimSurface()
{
    PlayerAction* currentAction = mActionGraph->getCurrentAction();
    if (!sead::IsDerivedFrom<C_003F37E8>(currentAction)) {
        if (!sead::IsDerivedFrom<PlayerActionSwimSurface>(currentAction)) return false;
    }
    return true;
}

bool PlayerStateInfo::isFallDown()
{
    PlayerAction* currentAction = mActionGraph->getCurrentAction();
    return sead::IsDerivedFrom<PlayerActionFallDown>(currentAction) ? 1 : 0;
}
