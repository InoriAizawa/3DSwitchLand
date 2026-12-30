#include "Player/PlayerFallDistanceParts.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateOpeningNrvPlay.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionBind.hpp"
#include "Player/PlayerActionBindEndSwimStand.hpp"
#include "Player/PlayerActionFallSlowly.hpp"
#include "Player/PlayerActionGraphCurrent.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerActionSwimStand.hpp"
#include "Player/PlayerActionSwimSurface.hpp"
#include "Player/PlayerActionWallSlide.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerFallDistance.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Sequence/ProductStateOpening.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

void PlayerFallDistance::reset()
{
    mIsFalling = false;
    mIsFarFall = false;
}

void PlayerFallDistance::init(PlayerProperty* property, PlayerActionGraph* actionGraph, PlayerCollision* collision)
{
    mProperty = property;
    mActionGraph = actionGraph;
    mCollision = collision;
}

void PlayerFallDistance::update()
{
    sead::Vector3f fallVec;
    if (!mIsFalling) {
        PlayerCollision* collision = mCollision;
        if (!collision->isOnGround()) {
            mIsFalling = true;
            PlayerProperty* property = mProperty;
            mStartPosition = property->mPosition;
        }
        return;
    }
    PlayerAction* currentAction = mActionGraph->getCurrentAction();
    PlayerCollision* collision2 = mCollision;
    if (!collision2->isOnGround()) {
        if (!sead::IsDerivedFrom<PlayerActionFallSlowly>(currentAction)) {
            if (!sead::IsDerivedFrom<PlayerActionWallSlide>(currentAction)) {
                if (!sead::IsDerivedFrom<PlayerActionBind>(currentAction)) {
                    if (!sead::IsDerivedFrom<PlayerActionSwimStand>(currentAction)) {
                        if (!sead::IsDerivedFrom<PlayerActionBindEndSwimStand>(currentAction)) {
                            if (!sead::IsDerivedFrom<PlayerActionSwimSurface>(currentAction)) {
                                if (!sead::IsDerivedFrom<PlayerActionSwimDive>(currentAction)) {
                                    PlayerConst* playerConst = rp::getPlayerConst();
                                    PlayerProperty* property2 = mProperty;
                                    PlayerConst* playerConst2 = playerConst;
                                    fallVec.setSub(property2->mPosition, mStartPosition);
                                    f32 fallDistance = property2->mGravity.x * fallVec.x + property2->mGravity.y * fallVec.y + property2->mGravity.z * fallVec.z;
                                    if (fallDistance > playerConst2->getFarFallDistance()) mIsFarFall = true;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    reset();
}

PlayerFallDistance::PlayerFallDistance()
{
    mIsFarFall = false;
    mIsFalling = false;
    mProperty = NULL;
    mActionGraph = NULL;
    mCollision = NULL;
}

bool PlayerFallDistance::isFar()
{
    bool isFarFall = mIsFarFall;
    if (isFarFall != 1) isFarFall = false;
    return isFarFall;
}

bool ProductStateOpening::isEnableSoftReset()
{
    bool v = al::isNerve((al::LiveActor*)this, &sProductStateOpeningNrvPlay);
    if (v) v = true;
    return v;
}
