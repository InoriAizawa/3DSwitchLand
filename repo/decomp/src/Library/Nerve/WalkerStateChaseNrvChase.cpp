#include "Library/Nerve/WalkerStateChaseNrvChase.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerStateChaseTypes.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateChaseNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Util/IsFallNextMove.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

void WalkerStateChaseNrvChase::execute(al::NerveKeeper* a1)
{
    sead::Vector3f chaseVelocity2;
    sead::Vector3f vector2;
    sead::Vector3f chaseVelocity;
    sead::Vector3f vector;
    WalkerStateChase* host = (WalkerStateChase*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        const char* actionName = host->mChaseParam->mChaseActionName.cstr();
        al::tryStartAction(host->mActor, actionName);
    }
    s32 v5 = rp::isPlayerInWalkerSight(host->mActor, *host->mFront, host->mParam);
    if (!host->mIsEndWhenLost) {
        if (v5 == 0) {
            sead::Vector3f* playerTrans = &rp::getPlayerPos();
            al::turnVecToTarget(host->mActor, host->mFront, *playerTrans, host->mChaseParam->mTurnSpeedDegree * 0.66f);
        } else {
            sead::Vector3f* playerTrans2 = &rp::getPlayerPos();
            al::turnVecToTarget(host->mActor, host->mFront, *playerTrans2, host->mChaseParam->mTurnSpeedDegree);
        }
        if (al::isOnGround(host->mActor, 0)) {
            vector.setMul(*host->mFront, host->mChaseParam->mChaseAccel);
            chaseVelocity = vector;
            al::addVelocity(host->mActor, chaseVelocity);
        }
    } else if (v5 == 0) {
        s32 lostFrame = host->mLostStep + 1;
        host->mLostStep = lostFrame;
        if (lostFrame > 8) al::setNerve((al::LiveActor*)host, &sWalkerStateChaseNrvEnd);
    } else {
        sead::Vector3f* playerTrans3 = &rp::getPlayerPos();
        al::turnVecToTarget(host->mActor, host->mFront, *playerTrans3, host->mChaseParam->mTurnSpeedDegree);
        if (al::isOnGround(host->mActor, 0)) {
            vector2.setMul(*host->mFront, host->mChaseParam->mChaseAccel);
            chaseVelocity2 = vector2;
            al::addVelocity(host->mActor, chaseVelocity2);
        }
        host->mLostStep = 0;
    }
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    if (!host->mChaseParam->mIsEndByStatue || !rp::isPlayerStatueOnGround()) {
        if (!host->mChaseParam->mIsEndless) {
            if (al::isFallNextMove(host->mActor, 50.0f, 150.0f, host->mParam->mFallCheckDistance)) {
                sead::Vector3f* velocity = al::getVelocityPtr(host->mActor);
                al::verticalizeVec(velocity, *host->mFront, *velocity);
            }
            if (al::isGreaterStep((al::IUseNerve*)host, host->mChaseParam->mChaseTimeMax) || (al::isGreaterStep((al::IUseNerve*)host, host->mChaseParam->mChaseTimeOutOfSight) & ~v5) != 0) goto L94;
        }
        return;
    }
L94:;
    al::setNerve((al::LiveActor*)host, &sWalkerStateChaseNrvEnd);
}
