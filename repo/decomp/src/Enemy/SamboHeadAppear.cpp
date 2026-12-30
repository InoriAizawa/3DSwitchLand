#include "Enemy/SamboHeadAppear.hpp"

#include "Enemy/SamboBody.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/SamboHead.hpp"
#include "Enemy/SamboHeadParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SamboBodyNrvMove.hpp"
#include "Library/Nerve/SamboHeadNrvAppear.hpp"
#include "Library/Nerve/SamboHeadNrvBlowDown.hpp"
#include "Library/Nerve/SamboHeadNrvMoveRail.hpp"
#include "Library/Nerve/SamboHeadNrvRise.hpp"
#include "Library/Nerve/SamboHeadNrvStand.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void SamboHead::disappearBySwitch()
{
    if (al::isNerve(this, &sSamboHeadNrvBlowDown)) return;
    al::setNerve(this, &sSamboHeadNrvRise);
    makeActorDead();
}

void SamboHead::updateBodyTrans()
{
    sead::Vector3f headTrans;
    sead::Vector3f bodyTrans;
    s32 aliveNum = 0;
    sead::Vector3f* trans = &al::getTrans(this);
    f32 transX = trans->x;
    f32 transY = trans->y;
    headTrans.z = trans->z;
    headTrans.x = transX;
    f32 baseY = transY;
    if (al::isExistRail(this)) {
        sead::Vector3f* railPos = &al::getRailPos(this);
        baseY = railPos->y;
    }
    for (s32 j = 0; mBodyNum > j; j++) {
        if (!mBodies[j]->isBlowDownOrDead()) {
            f32 transZ = headTrans.z;
            bodyTrans.x = headTrans.x;
            bodyTrans.y = baseY + (f32)aliveNum * 115.0f;
            bodyTrans.z = transZ;
            al::setTrans(mBodies[j], bodyTrans);
            aliveNum++;
        }
    }
    headTrans.y = baseY + (f32)aliveNum * 115.0f;
    al::setTrans(this, headTrans);
    mPrevTrans = headTrans;
}

void SamboHead::appearBySwitch()
{
    sead::Vector3f headTrans;
    sead::Vector3f bodyTrans;
    sead::Vector3f* trans = &al::getTrans(this);
    f32 transX = trans->x;
    f32 transY = trans->y;
    headTrans.z = trans->z;
    headTrans.x = transX;
    s32 bodyNum = mBodyNum;
    for (s32 i = 0; bodyNum > i; i++) {
        f32 transZ = headTrans.z;
        bodyTrans.x = headTrans.x;
        bodyTrans.y = transY + (f32)(i - bodyNum - 1) * 115.0f;
        bodyTrans.z = transZ;
        al::setTrans(mBodies[i], bodyTrans);
        al::rotateQuatYDirDegree(mBodies[i], (f32)(i * 0x32));
        SamboBody* bodies = mBodies[i];
        bodies->makeActorAppeared();
        bodyNum = mBodyNum;
    }
    headTrans.y = transY - 115.0f;
    al::setTrans(this, headTrans);
    al::setNerve(this, &sSamboHeadNrvRise);
    al::invalidateClipping(this);
    makeActorAppeared();
}

void SamboHeadNrvRise::execute(al::NerveKeeper* a1)
{
    sead::Vector3f bodyTrans;
    sead::Vector3f bodyVelocity;
    sead::Vector3f headTrans;
    sead::Vector3f riseVelocity;
    SamboHead* host = (SamboHead*)a1->mHost;
    if (al::isFirstStep(host)) {
        riseVelocity.x = 0.0f;
        riseVelocity.y = 60.0f;
        riseVelocity.z = 0.0f;
        al::setVelocity(host, riseVelocity);
        for (s32 i = 0; host->mBodyNum > i; i++) {
            bodyVelocity.x = 0.0f;
            bodyVelocity.y = 60.0f;
            bodyVelocity.z = 0.0f;
            al::setVelocity(host->mBodies[i], bodyVelocity);
        }
    }
    sead::Vector3f* trans = &al::getTrans(host);
    f32 transX = trans->x;
    f32 transY = trans->y;
    headTrans.z = trans->z;
    headTrans.x = transX;
    headTrans.y = transY;
    s32 bodyNum = host->mBodyNum;
    if (host->mInitTrans.y + (f32)bodyNum * 115.0f - 60.0f < transY) {
        s32 j = 0;
        if (bodyNum > 0) {
            do {
                al::setVelocityZero(host->mBodies[j]);
                f32 baseY = host->mInitTrans.y;
                f32 transZ = headTrans.z;
                bodyTrans.x = headTrans.x;
                bodyTrans.y = baseY + (f32)j * 115.0f;
                bodyTrans.z = transZ;
                al::setTrans(host->mBodies[j], bodyTrans);
                host->mBodies[j]->startWait();
                j++;
            } while (host->mBodyNum > j);
        }
        al::setVelocityZero(host);
        headTrans.y = host->mInitTrans.y + (f32)host->mBodyNum * 115.0f;
        al::setTrans(host, headTrans);
        al::setNerve(host, &sSamboHeadNrvAppear);
    }
}

void SamboBodyNrvLand::execute(al::NerveKeeper* a1)
{
    SamboBody* host = (SamboBody*)a1->mHost;
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sSamboBodyNrvMove);
}

void SamboHeadNrvAppear::execute(al::NerveKeeper* a1)
{
    SamboHead* host = (SamboHead*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::validateClipping(host);
        al::tryStartAction(host, "Appear");
    }
    if (!al::isActionEnd(host)) return;
    for (s32 i = 0; host->mBodyNum > i; i++) {
        if (!host->mBodies[i]->isBlowDownOrDead()) host->mBodies[i]->startMove(i, sSamboBodyMoveInterval);
    }
    al::tryStartAction(host, "Move");
    al::setSklAnimFrame(host, 0, (f32)(host->mBodyNum * sSamboBodyMoveInterval));
    if (!al::isExistRail(host)) {
        al::setNerve(host, &sSamboHeadNrvStand);
        return;
    }
    al::setNerve(host, &sSamboHeadNrvMoveRail);
}
