#include "Boss/PunpunStateBattleFunction.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateBattle.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateBattleVs2.hpp"
#include "Boss/PunpunStateBattleVs2Param.hpp"
#include "Boss/PunpunStateBattleVs2Parts.hpp"
#include "Boss/PunpunStateMove.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/FloaterMapPartsNrvAdvance.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvDieDeathArea.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/FloaterMapParts.hpp"
#include "MapObj/FloaterMapPartsParts.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneUtil.hpp"
#include "Types.hpp"

void PunpunStateBattleVs2::updateDown()
{
    if (!al::isNerve((al::LiveActor*)this, &sPunpunStateBattleVs2NrvDieDeathArea)) {
        if (al::isFirstStep((al::IUseNerve*)this)) goto L18;
    } else if (al::isGreaterStep((al::IUseNerve*)this, *mBattleParam->mDeathAreaDelayStep)) {
        al::startHitReaction(mPunpun, "\223\336\227\216\227\216\211\272\216\200\226\123" /* 奈落落下死亡 */);
        rp::stopBgm(5);
        goto L18;
    }
    return;
L18:;
    kill();
}

void PunpunStateBattle::updateShellAttack(al::Nerve* nextNerve)
{
    sead::Vector3f nextPoint;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        mPunpun->endBattleCamera();
        mPunpun->startShellAttackCamera();
    }
    if (mStateShellAttack->isStartRecoverShell()) {
        sead::Vector3f* point = &mStateMove->decideNextPoint();
        f32 x21 = point->x;
        f32 y = point->y;
        nextPoint.z = point->z;
        nextPoint.x = x21;
        nextPoint.y = y;
        sead::Vector3f* front = al::getFrontPtr(mPunpun);
        al::turnVecToTarget(mPunpun, front, nextPoint, 180.0f);
    }
    if (al::updateNerveStateAndNextNerve((al::IUseNerve*)this, nextNerve)) mStateMove->mIsRecoverShell = true;
}

bool al::tryGetArg4(bool* arg, const al::ByamlIter& iter)
{
    return al::tryGetArgBool(arg, iter, "Arg4");
}

void FloaterMapParts::updateRide()
{
    if (mRideTimer <= 0) {
        s32 timeSinceRide = al::isNerve(this, &sFloaterMapPartsNrvAdvance);
        s32 isAdvance = timeSinceRide;
        if (isAdvance != 0) {
            timeSinceRide = mTimeSinceRide + 1;
            mTimeSinceRide = timeSinceRide;
        } else {
            mTimeSinceRide = 0;
        }
        s32 backDelay = mBackDelay;
        if (isAdvance == 0) timeSinceRide = 0;
        if (timeSinceRide < backDelay) goto L26;
        if (al::isNerve(this, &sFloaterMapPartsNrvAdvance)) {
            al::startNerveAction(this, "Back");
            goto L25;
        }
    } else if (al::isNerve(this, &sFloaterMapPartsNrvAdvance)) {
        goto L25;
    }
    al::startNerveAction(this, "Advance");
L25:;
    mTimeSinceRide = 0;
L26:;
    s32 rideTimer = mRideTimer;
    if (rideTimer > 0) mRideTimer = rideTimer - 1;
}
