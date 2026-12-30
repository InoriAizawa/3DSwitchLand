#include "Boss/KoopaMovePointSearch.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFire.hpp"
#include "Boss/KoopaKillFires.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Boss/SphereHitInfo.hpp"
#include "Enemy/BombHei.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Action/ActionAnimCtrlPlayingAction.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/LiveActor/ActorHitReactionStart.hpp"
#include "Library/LiveActor/ActorPlayingAnimName.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/ParabolicPath.hpp"
#include "Library/Math/TurnVecOnPlane.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

al::HitSensor* al::getConnectedSensor(const al::SphereHitInfo& info)
{
    return info.mTriangle.mCollisionParts->mConnectedSensor;
}

s32 al::checkStrikeSphere_002673A8(const sead::Vector3f& position, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter, f32 radius)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::CollisionDirector* collisionDirector = liveActorKit->mCollisionDirector;
    collisionDirector->mPartsFilter = partsFilter;
    collisionDirector->mTriangleFilter = triangleFilter;
    return collisionDirector->checkStrikeSphere(position, false, radius);
}

void rp::turnToDirDegree(al::LiveActor* actor, const sead::Vector3f& dir, f32 degree)
{
    sead::Vector3f front;
    sead::Vector3f up;
    sead::Quatf quat;
    al::calcFrontDir(&front, actor);
    f32 cosLimit = cosF(degree * 0.017453292f);
    al::turnVecToVecCosOnPlane(&front, dir, al::getGravity(actor), cosLimit);
    sead::Vector3f* gravity = &al::getGravity(actor);
    f32 upY = -gravity->y;
    f32 upZ = -gravity->z;
    up.x = -gravity->x;
    up.y = upY;
    up.z = upZ;
    al::makeQuatUpFront(&quat, up, front);
    al::updatePoseQuat(actor, quat);
}

KoopaFire* KoopaFires::shoot(const sead::Vector3f& trans, const sead::Vector3f& velocity, s32 lifeTime, const char* effectName)
{
    sead::Vector3f fireVelocity;
    sead::Vector3f fireVelocityTmp;
    KoopaFire** firePtr;
    if (mFireNum <= 0) {
        firePtr = mFires;
    } else {
        s32 firstFireIndex = mFirstFireIndex;
        s32 maxFireNum = mMaxFireNum;
        if (maxFireNum <= firstFireIndex) firstFireIndex -= maxFireNum;
        firePtr = &mFires[firstFireIndex];
    }
    KoopaFire* fire = *firePtr;
    fireVelocityTmp.setMul(velocity, mSpeedRate);
    fireVelocity = fireVelocityTmp;
    fire->shoot(trans, fireVelocity, lifeTime, mScaleRate, effectName);
    s32 fireNum = mFireNum;
    if (fireNum > 0) {
        fireNum--;
        s32 nextFireIndex = mFirstFireIndex + 1;
        s32 fireCapacity = mMaxFireNum;
        mFirstFireIndex = nextFireIndex;
        if (nextFireIndex >= fireCapacity) mFirstFireIndex = 0;
        mFireNum = fireNum;
    }
    s32 capacity = mMaxFireNum;
    if (fireNum < capacity) {
        mFireNum = fireNum + 1;
        s32 lastFireIndex = fireNum + mFirstFireIndex;
        if (lastFireIndex >= capacity) lastFireIndex -= capacity;
        mFires[lastFireIndex] = fire;
    }
    return fire;
}

void KoopaMovePointKeeper::setPoint(s32 index)
{
    mPointIndex = index;
    sead::Quatf* hostQuat = &al::getQuat(mHost);
    mStartQuat.x = hostQuat->x;
    mStartQuat.y = hostQuat->y;
    mStartQuat.z = hostQuat->z;
    mStartQuat.w = hostQuat->w;
    sead::Vector3f* hostTrans = &al::getTrans(mHost);
    mStartTrans.x = hostTrans->x;
    mStartTrans.y = hostTrans->y;
    mStartTrans.z = hostTrans->z;
    sead::PtrArrayImpl* points = mPoints;
    sead::Quatf* pointQuat = &al::getQuat((u32)points->mPtrNum > (u32)index ? (al::LiveActor*)points->mPtrs[index] : NULL);
    mEndQuat.x = pointQuat->x;
    mEndQuat.y = pointQuat->y;
    mEndQuat.z = pointQuat->z;
    mEndQuat.w = pointQuat->w;
    sead::PtrArrayImpl* pointsForTrans = mPoints;
    sead::Vector3f* pointTrans = &al::getTrans((u32)pointsForTrans->mPtrNum > (u32)index ? (al::LiveActor*)pointsForTrans->mPtrs[index] : NULL);
    mEndTrans.x = pointTrans->x;
    mEndTrans.y = pointTrans->y;
    mEndTrans.z = pointTrans->z;
    mPath->initFromUpVectorAddHeight(mStartTrans, mEndTrans, sead::Vector3f::ey, 400.0f);
}

// The first other point in whose range this position is; -1 if none.
s32 KoopaMovePointKeeper::findPointInRange(const sead::Vector3f& trans)
{
    s32 i = 0;
    for (;;) {
        sead::PtrArrayImpl* points = mPoints;
        s32 ptrNum = points->mPtrNum;
        if (ptrNum <= i) break;
        if (mPointIndex != i) {
            void* point = (u32)ptrNum > (u32)i ? points->mPtrs[i] : NULL;
            if (field<u8>(point, 0x70) != 0 && ((KoopaMovePoint*)point)->isInRange(trans)) return i;
        }
        i++;
    }
    return -1;
}

al::AreaObj* rp::tryFindPlayerAreaObj(al::AreaObjGroup* group)
{
    sead::Vector3f* playerTrans = &rp::tryGetPlayerTrans((al::LiveActor*)group);
    if (!group) return NULL;
    return group->findAreaObj(*playerTrans);
}

// Turns from one direction to the other by at most the limit; true when it gets there.
bool al::makeQuatRotationLimit(sead::Quatf* quat, const sead::Vector3f& from, const sead::Vector3f& to, f32 limitRadian)
{
    sead::Vector3f axis;
    s32 angleWork[2];
    field<f32>(angleWork, 0x0) = 0.0f;
    bool isValid = al::calcRotationAxisAngle(&axis, (f32*)angleWork, from, to);
    if (!isValid) {
        *quat = *&sead::Quatf::unit;
        return false;
    }
    f32 angle = field<f32>(angleWork, 0x0);
    f32 rate = limitRadian / angle;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    makeQuat(quat, &axis, angle * rate);
    return !(limitRadian > angle) ? 0 : 1;
}

void al::calcJointPos(sead::Vector3f* outPos, al::LiveActor* actor, const char* jointName)
{
    sead::Matrix34f* jointMtxPtr = actor->mModelKeeper->getJointMtxPtr(jointName);
    outPos->x = jointMtxPtr->m[0][3];
    outPos->y = jointMtxPtr->m[1][3];
    outPos->z = jointMtxPtr->m[2][3];
}

// For the area and the kind, -2 means any.
bool KoopaMovePointKeeper::selectNearestPoint(const sead::Vector3f& trans, s32 areaId, s32 kind, bool isIncludeCurrent)
{
    s32 isFound;
    s32 i = 0;
    f32 nearestDistance = 3.40282347e38f;
    f32 x2 = -1.0f;
    for (;;) {
        sead::PtrArrayImpl* points = mPoints;
        s32 pointNum = points->mPtrNum;
        s32 index = i;
        if (pointNum <= index) break;
        void* point = (u32)pointNum > (u32)index ? points->mPtrs[i] : NULL;
        if (field<u8>(point, 0x70) != 0 && (areaId == -2 || field<s32>(point, 0x60) == areaId) && (kind == -2 || field<s32>(point, 0x64) == kind) && (isIncludeCurrent || mPointIndex != i)) {
            sead::Vector3f* pointTrans = &al::getTrans((al::LiveActor*)point);
            f32 diffX = trans.x - pointTrans->x;
            f32 x4 = trans.y - pointTrans->y;
            f32 diffZ = trans.z - pointTrans->z;
            f32 distance = diffX * diffX + x4 * x4 + diffZ * diffZ;
            if (!(distance > nearestDistance)) {
                nearestDistance = distance;
                x2 = (f32)i;
            }
        }
        i++;
    }
    if (bits(x2) + 0x40800000 == 0) {
        isFound = 0;
    } else {
        setPoint(toInt(x2));
        isFound = 1;
    }
    return isFound;
}

bool al::isActionPlaying(al::LiveActor* actor, const char* actionName)
{
    const char* playingName;
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActionAnimCtrl* animCtrl = actorActionKeeper->mAnimCtrl;
        if (animCtrl) {
            playingName = animCtrl->getPlayingActionName();
            if (playingName) return al::isEqualString(playingName, actionName);
        }
    }
    playingName = al::getPlayingAnimName(actor);
    return al::isEqualString(playingName, actionName);
}

void al::setVelocityBlowDir(al::LiveActor* actor, const sead::Vector3f& dir, f32 speedH, f32 speedV)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    al::calcVelocityBlowDir((sead::Vector3f*)vcall<s32>(poseKeeper, 0x20), actor, dir, speedH, speedV);
}

void al::calcVelocityBlowDir(sead::Vector3f* velocity, al::LiveActor* actor, const sead::Vector3f& dir, f32 speedH, f32 speedV)
{
    sead::Vector3f velocityTmp;
    sead::Vector3f velocityVTmp;
    sead::Vector3f velocityV;
    sead::Vector3f velocityH;
    sead::Vector3f dirH;
    sead::Vector3f velocityHTmp;
    al::verticalizeVec(&dirH, al::getGravity(actor), dir);
    al::normalizeOrZero(&dirH);
    velocityHTmp.setMul(dirH, speedH);
    velocityH = velocityHTmp;
    velocityVTmp.setMul(al::getGravity(actor), speedV);
    velocityV = velocityVTmp;
    velocityTmp.setSub(velocityH, velocityV);
    *velocity = velocityTmp;
}

bool Koopa::isPlayerInBattleArea()
{
    return rp::isPlayerInAreaGroup(mAreaGroup);
}

bool rp::isPlayerInAreaGroup(al::AreaObjGroup* group)
{
    s32 isInArea;
    sead::Vector3f* playerTrans = &rp::tryGetPlayerTrans((al::LiveActor*)group);
    if (!group) {
        isInArea = 0;
    } else {
        isInArea = (s32)group->findAreaObj(*playerTrans);
        if (isInArea != 0) isInArea = 1;
    }
    return isInArea;
}

f32 Koopa::calcDashPathRate(const sead::Vector3f& trans)
{
    sead::Vector3f stopTransTmp;
    sead::Vector3f stopOffsetTmp;
    sead::Vector3f stopTrans;
    sead::Vector3f stopOffset;
    sead::Vector3f start;
    sead::Vector3f end;
    sead::Vector3f endToStartTmp;
    sead::Vector3f endToStart;
    sead::Vector3f dir;
    sead::Vector3f closestPos;
    sead::Vector3f* switchTrans = &al::getTrans(mParts->mLastSwitch);
    f32 switchX = switchTrans->x;
    f32 switchY = switchTrans->y;
    start.z = switchTrans->z;
    start.x = switchX;
    start.y = switchY;
    sead::Vector3f* endTrans = &mMovePointKeeper->mEndTrans;
    f32 endX = endTrans->x;
    f32 endY = endTrans->y;
    end.z = endTrans->z;
    end.x = endX;
    end.y = endY;
    endToStartTmp.setSub(start, end);
    endToStart = endToStartTmp;
    al::normalize(&dir, endToStart);
    stopOffsetTmp.setMul(dir, 650.0f);
    stopOffset = stopOffsetTmp;
    stopTransTmp.setSub(start, stopOffset);
    stopTrans = stopTransTmp;
    return al::calcClosestSegmentPoint(&closestPos, trans, end, stopTrans);
}

bool al::isFaceToTargetDegreeH(al::LiveActor* actor, const sead::Vector3f& target, const sead::Vector3f& front, f32 degree)
{
    sead::Vector3f toTargetH;
    sead::Vector3f frontH;
    f32 targetX = target.x;
    f32 targetY = target.y;
    toTargetH.z = target.z;
    toTargetH.x = targetX;
    toTargetH.y = targetY;
    toTargetH.setSub(toTargetH, al::getTrans(actor));
    al::verticalizeVec(&toTargetH, al::getGravity(actor), toTargetH);
    al::verticalizeVec(&frontH, al::getGravity(actor), front);
    return al::isNearAngleDegree(toTargetH, frontH, degree);
}

KoopaMovePoint* KoopaMovePointKeeper::getCurrentPoint()
{
    sead::PtrArrayImpl* points = mPoints;
    s32 pointIndex = mPointIndex;
    return (u32)points->mPtrNum > (u32)pointIndex ? (KoopaMovePoint*)points->mPtrs[pointIndex] : NULL;
}

s32 al::getAreaObjArg0(al::AreaObj* areaObj)
{
    s32 value;
    s32 arg;
    al::ByamlIter* placementInfo = areaObj->mPlacementInfo;
    if (placementInfo) {
        value = -1;
        if (placementInfo->tryGetIntByKey(&value, "Arg0")) {
            arg = value;
            return arg;
        }
    }
    arg = -1;
    return arg;
}

// Turns a direction towards another one, by no more than the angle of cosLimit; true once it is there. If the target is right behind, it goes a bit (sideRate) to the side.
bool al::turnVecToVecCos(sead::Vector3f* out, const sead::Vector3f& vec, const sead::Vector3f& target, const sead::Vector3f& up, f32 cosLimit, f32 sideRate)
{
    s32 work[12];
    f32 vecZ = vec.z;
    f32 vecX = vec.x;
    f32 vecY = vec.y;
    if (!(vecX * vecX + vecY * vecY + vecZ * vecZ < 1.0000001e-6f)) {
        f32 targetX = target.x;
        f32 targetY = target.y;
        f32 targetZ = target.z;
        if (!(targetX * targetX + targetY * targetY + targetZ * targetZ < 1.0000001e-6f)) {
            if (vecX * targetX + vecY * targetY + vecZ * targetZ > cosLimit) {
                out->x = targetX;
                out->y = targetY;
                out->z = targetZ;
                out->normalize();
                return true;
            }
            ((sead::Vector3f*)((s32)work + 0x14))->setMulAdd(-(vecZ * targetZ + (vecX * targetX + vecY * targetY)), vec, target);
            f32 sideX = field<f32>(work, 0x14);
            f32 sideY = field<f32>(work, 0x18);
            f32 sideZ = field<f32>(work, 0x1C);
            if (!(sideX * sideX + sideY * sideY + sideZ * sideZ < 1.0000001e-6f)) {
                ((sead::Vector3f*)((s32)work + 0x14))->normalize();
                out->setMul(vec, cosLimit);
                out->setMulAdd(__builtin_sqrtf(1.0f - cosLimit * cosLimit), *(sead::Vector3f*)((s32)work + 0x14), *out);
                out->normalize();
                return false;
            }
            crossProduct((sead::Vector3f*)work, (sead::Vector3f*)&vec, (sead::Vector3f*)&up);
            ((sead::Vector3f*)work)->normalize();
            out->setMulAdd(sideRate, *(sead::Vector3f*)work, vec);
            out->normalize();
            return false;
        }
    }
    return false;
}

void al::normalize(sead::Vector3f* outVec, const sead::Vector3f& vec)
{
    outVec->x = vec.x;
    outVec->y = vec.y;
    outVec->z = vec.z;
    outVec->normalize();
}

void rp::setPuppetAnimRate(PlayerBindPuppet* puppet, f32 rate)
{
    puppet->setAnimRate(rate);
}
