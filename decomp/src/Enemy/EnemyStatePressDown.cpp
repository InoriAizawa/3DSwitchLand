#include "Enemy/EnemyStatePressDown.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/EnemyStatePressDownNrvPressDown.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void EnemyStatePressDown::appear()
{
    al::setNerve((al::LiveActor*)this, &sEnemyStatePressDownNrvPressDown);
    mIsDead = false;
    mIsOnGround = false;
}

void EnemyStatePressDownNrvPressDown::execute(al::NerveKeeper* keeper)
{
    EnemyStatePressDown* state = (EnemyStatePressDown*)keeper->mHost;
    al::LiveActor* actor = state->mActor;
    if (al::isFirstStep((al::IUseNerve*)state)) al::tryStartAction(actor, state->mActionName);

    sead::Vector3f target = rp::getPlayerPos();
    target.y += state->mParam->mPlayerOffsetY;
    if (al::getTrans(actor).y > target.y) {
        // Stays below the player: only what goes along gravity counts.
        target.setSub(target, al::getTrans(actor));
        al::setVelocity(actor, target);
        sead::Vector3f* velocity = al::getVelocityPtr(actor);
        al::parallelizeVec(velocity, al::getGravity(actor), *velocity);
    } else if (state->mIsOnGround) {
        al::setVelocityZero(actor);
    } else {
        al::addVelocityToGravity(actor, state->mParam->mGravityAccel);
        al::scaleVelocity(actor, state->mParam->mVelocityScale);
    }

    if (rp::isPlayerOnGround() && !state->mIsOnGround) {
        state->mIsOnGround = true;
        al::startHitReactionOnGround(actor);
    }

    bool isEnd = al::isActionEnd(actor) && state->mOnGroundStep >= state->mParam->mGroundStep;
    if (isEnd || al::isStep((al::IUseNerve*)state, state->mParam->mDownStep)) {
        al::startHitReactionDeath(actor);
        state->kill();
        return;
    }
    if (state->mIsOnGround) state->mOnGroundStep++;
}

EnemyStatePressDown::EnemyStatePressDown(al::LiveActor* actor, EnemyStatePressDownParam* param, const char* actionName)
{
    const char* name = actionName;
    mActor = actor;
    mParam = param;
    if (!name) name = "PressDown";
    f32 dirY = sead::Vector3f::ez.y;
    f32 dirZ = sead::Vector3f::ez.z;
    mDir.x = sead::Vector3f::ez.x;
    mDir.y = dirY;
    mDir.z = dirZ;
    EnemyStatePressDownParam* param2 = mParam;
    mActionName = name;
    mIsOnGround = false;
    mOnGroundStep = 0;
    if (!param2) mParam = &sEnemyStatePressDownParamDefault;
    initNerve(&sEnemyStatePressDownNrvPressDown, 0);
}
