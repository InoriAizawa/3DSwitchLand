#include "Player/PuppetFunction.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/DokanGuide.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorMultVecPose.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Nerve/CounterTimeLimitNrvCount.hpp"
#include "Library/Nerve/CounterTimeLimitNrvCountEnd.hpp"
#include "Library/Nerve/CounterTimeLimitNrvStop.hpp"
#include "Library/Nerve/DokanGuideNrvEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageSceneNrvPause.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/Se.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

bool al::isSensorHostName(al::HitSensor* sensor, const char* name)
{
    return al::isEqualString(sensor->mParentActor->mActorName, name);
}

bool rp::isPuppetOnGround(PlayerBindPuppet* puppet)
{
    PlayerCollision* collision = puppet->getCollision();
    return collision->isOnGround();
}

void rp::enablePuppetWearBox(PlayerBindPuppet* puppet)
{
    puppet->enableWearBox();
}

al::Se* rp::startPuppetSe(PlayerBindPuppet* puppet, const sead::SafeString& name)
{
    return puppet->startSe(name);
}

void rp::showPuppetModel(PlayerBindPuppet* puppet)
{
    puppet->showModel();
}

void al::calcSlerpKeyQuat(sead::Quatf* quat, al::KeyPoseKeeper* keyPoseKeeper, f32 rate)
{
    al::KeyPose* keyPose = keyPoseKeeper->getCurrentKeyPose();
    al::slerpQuat(quat, keyPose->mQuat, keyPoseKeeper->getNextKeyPose()->mQuat, rate);
}

void al::slerpQuat(sead::Quatf* out, const sead::Quatf& start, const sead::Quatf& end, f32 rate)
{
    s32 isReverse;
    f32 startRate;
    f32 endRate = rate;
    f32 dot = start.x * end.x + start.y * end.y + start.z * end.z + start.w * end.w;
    if (dot > 1.0f) {
        dot = 1.0f;
    } else if (dot < -1.0f) {
        dot = -1.0f;
    }
    if (dot < 0.0f) {
        dot = -dot;
        isReverse = 1;
    } else {
        isReverse = 0;
    }
    f32 angle = acosF(dot);
    f32 sinAngle = sinF(angle);
    f32 absSinAngle = sinAngle;
    if (!(sinAngle > 0.0f)) absSinAngle = -absSinAngle;
    if (absSinAngle < 1.1920929e-7f) {
        startRate = 1.0f - endRate;
    } else {
        f32 invSin = 1.0f / sinAngle;
        startRate = sinF(angle - endRate * angle) * invSin;
        endRate = sinF(endRate * angle) * invSin;
    }
    f32 endX = end.x;
    f32 outX = start.x * startRate;
    if (isReverse != 0) endRate = -endRate;
    out->x = outX + endRate * endX;
    out->y = start.y * startRate + endRate * end.y;
    out->z = start.z * startRate + endRate * end.z;
    out->w = start.w * startRate + endRate * end.w;
}

void al::calcLerpKeyTrans(sead::Vector3f* trans, al::KeyPoseKeeper* keyPoseKeeper, f32 rate)
{
    al::KeyPose* keyPose = keyPoseKeeper->getCurrentKeyPose();
    al::lerpVec(trans, keyPose->mTrans, keyPoseKeeper->getNextKeyPose()->mTrans, rate);
}

void al::lerpVec(sead::Vector3f* out, const sead::Vector3f& start, const sead::Vector3f& end, f32 rate)
{
    f32 startX = start.x;
    out->x = startX + (end.x - startX) * rate;
    f32 startY = start.y;
    out->y = startY + (end.y - startY) * rate;
    f32 startZ = start.z;
    out->z = startZ + (end.z - startZ) * rate;
}

void al::calcTransLocalOffsetY(sead::Vector3f* out, al::LiveActor* actor, f32 offsetY)
{
    sead::Vector3f localOffset;
    localOffset.x = 0.0f;
    localOffset.y = offsetY;
    localOffset.z = 0.0f;
    al::multVecPose(out, actor, localOffset);
}

void rp::hidePuppetSilhouette(PlayerBindPuppet* puppet)
{
    puppet->hideSilhouette();
}

void DokanGuide::tryEnd()
{
    if (al::isNerve((al::LiveActor*)this, &sDokanGuideNrvEnd)) return;
    al::setNerve((al::LiveActor*)this, &sDokanGuideNrvEnd);
}

void rp::restartCounterTimeLimit()
{
    bool isExist = al::isExistSceneObj(cSceneObjId_CounterTimeLimit);
    if (isExist) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CounterTimeLimit);
        al::LiveActor* counter = iSceneObj ? (al::LiveActor*)((u8*)iSceneObj + -0x30) : (al::LiveActor*)iSceneObj;
        bool isStop = al::isNerve(counter, &sCounterTimeLimitNrvStop);
        if (isStop) {
            if ((u32)(s32)counter->mAudioKeeper == (u32)0x14) {
                al::setNerve(counter, &sCounterTimeLimitNrvCount);
                return;
            }
            al::setNerve(counter, &sCounterTimeLimitNrvCountEnd);
        }
    }
}

void rp::setPuppetTrans(PlayerBindPuppet* puppet, const sead::Vector3f& trans)
{
    puppet->setTrans(trans);
}
