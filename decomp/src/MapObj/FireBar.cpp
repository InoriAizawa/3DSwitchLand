#include "MapObj/FireBar.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyAttackCylinder.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Layout/CourseSelectLayoutUpdate.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Shadow/ShadowShapeType.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/ShadowObj.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003F3144[];

void al::ShadowKeeper::allocBuffer(s32 maxShadowNum)
{
    if (maxShadowNum > 0) {
        void* p = allocFromHeap(maxShadowNum << 2, NULL, 4);
        if (p) {
            mShadowNum = 0;
            mFirstIndex = 0;
            mShadows = (al::ShadowMask**)p;
            mMaxShadowNum = maxShadowNum;
        }
    }
}

void al::ShadowKeeper::add(al::ShadowMask* shadow)
{
    s32 shadowNum = mShadowNum;
    s32 maxShadowNum = mMaxShadowNum;
    if (shadowNum < maxShadowNum) {
        mShadowNum = shadowNum + 1;
        al::ShadowMask** shadows = mShadows;
        s32 v = shadowNum + mFirstIndex;
        if (v >= maxShadowNum) v -= maxShadowNum;
        shadows[v] = shadow;
    }
}

void al::addShadowMaskCylinder(al::LiveActor* actor, const al::ActorInitInfo& info, const char* name, sead::Matrix34f* baseMtx, f32 radius, f32 height, f32 offsetX, f32 offsetY, f32 offsetZ)
{
    sead::Vector3f rotateDegree;
    s32 size[8];
    sead::Vector3f offset;
    sead::Vector3f* transPtr = NULL;
    field<f32>(size, 0x18) = radius;
    field<f32>(size, 0x1C) = height;
    offset.x = offsetX;
    offset.y = offsetY;
    offset.z = offsetZ;
    field<f32>(size, 0x0) = radius;
    field<f32>(size, 0x4) = height;
    field<f32>(size, 0x8) = radius;
    if (!baseMtx) transPtr = al::getTransPtr(actor);
    rotateDegree.x = 0.0f;
    rotateDegree.y = 0.0f;
    rotateDegree.z = 0.0f;
    al::ShadowMask* shadowMask = al::createShadowMaskCylinder(name, info, (sead::Vector3f*)size, baseMtx, 0.0f, transPtr, al::getScalePtr(actor), &offset, &rotateDegree);
    vcall<void>(shadowMask, 0x64, (s32)&info, (s32)"\211\145\203\173\203\212\203\205\201\133\203\200" /* 影ボリューム */);
    actor->mShadowKeeper->add(shadowMask);
}

al::ShadowMask* al::createShadowMaskCylinder(const char* name, const al::ActorInitInfo& info, sead::Vector3f* size, sead::Matrix34f* baseMtx, f32 dropLength, sead::Vector3f* transPtr, sead::Vector3f* scalePtr, sead::Vector3f* offset, sead::Vector3f* rotateDegree)
{
    f32 z;
    al::ShadowMaskInfo shadowMaskInfo;
    shadowMaskInfo.mShapeType = cShadowShapeType_Cylinder;
    shadowMaskInfo.mSize.x = size->x;
    shadowMaskInfo.mSize.y = size->y;
    shadowMaskInfo.mSize.z = size->z;
    shadowMaskInfo.mOffset.x = offset->x;
    shadowMaskInfo.mOffset.y = offset->y;
    shadowMaskInfo.mOffset.z = offset->z;
    shadowMaskInfo.mRotateDegree.x = rotateDegree->x;
    shadowMaskInfo.mRotateDegree.y = rotateDegree->y;
    z = rotateDegree->z;
    shadowMaskInfo.mShadowName = name;
    shadowMaskInfo.mBaseMtx = baseMtx;
    shadowMaskInfo.mRotateDegree.z = z;
    shadowMaskInfo.mDropLength = dropLength;
    shadowMaskInfo.mTransPtr = transPtr;
    shadowMaskInfo.mScalePtr = scalePtr;
    return al::createShadowVolume(shadowMaskInfo, info);
}

void al::initShadowKeeper(al::LiveActor* actor, s32 maxShadowNum)
{
    al::ShadowKeeper* p2;
    p2 = new al::ShadowKeeper();
    (p2)->allocBuffer(maxShadowNum);
    actor->mShadowKeeper = p2;
}

void al::setHitSensorMtxPtr(al::LiveActor* actor, const char* name, sead::Matrix34f* mtx)
{
    actor->mHitSensorKeeper->getSensor(name)->setFollowMtxPtr(mtx);
}

void FireBar::endClipped()
{
    s32 lengthType = mLengthType;
    if (lengthType == 0) {
        al::tryEmitEffect(&((al::IUseEffectKeeper&)*this), "FireBar", NULL);
    } else if (lengthType == 1) {
        al::tryEmitEffect(&((al::IUseEffectKeeper&)*this), "FireBar8M", NULL);
    }
    al::LiveActor::endClipped();
}

void FireBar::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    al::calcFrontDirByQuat(&mFrontDir, this);
    if (!al::isHitCylinderSensor(other, self, mFrontDir, 20.0f)) return;
    al::sendMsg50(other, self);
}

void FireBar::startClipped()
{
    s32 lengthType = mLengthType;
    if (lengthType == 0) {
        al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "FireBar");
    } else if (lengthType == 1) {
        al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "FireBar8M");
    }
    al::LiveActor::startClipped();
}

void FireBar::control()
{
    al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeOjLvFireBarFire", 2);
}

FireBar::FireBar(const sead::SafeString& name, al::ActorInitInfo* info, sead::Matrix34f* localMtx, sead::Matrix34f* baseMtx, s32* lengthType)
    : al::MapObjActor(name)
{
    sead::Vector3f sensorOffset8M;
    s32 isUseShadow[1];
    sead::Vector3f sensorOffset4M;
    mFrontDir = *&sead::Vector3f::ez;
    nn::math::MTX34Copy(&mLocalMtx, localMtx);
    nn::math::MTX34Copy(&mMtx, &sIdentityMatrix34);
    mLengthType = *lengthType;
    al::initActorPoseTQSV(this);
    al::initActorSRT(this, *info);
    al::initHitSensor(this, 1);
    s32 lengthType2 = *lengthType;
    s32 shadowNum = 0;
    if (lengthType2 == 0) {
        sensorOffset4M.x = 0.0f;
        sensorOffset4M.y = 0.0f;
        sensorOffset4M.z = 230.0f;
        shadowNum = 4;
        al::addHitSensorEnemy(this, "Body", 8, sensorOffset4M, 200.0f);
        al::initActorEffectKeeper(this, *info, "FireBar");
        al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "FireBar", &mMtx);
        al::emitEffect(&((al::IUseEffectKeeper&)*this), "FireBar", NULL);
        al::initActorSeKeeper(this, sead::SafeString("FireBar4M"), 3, al::getTransPtr(this), &mMtx);
    } else if (lengthType2 == 1) {
        sensorOffset8M.x = 0.0f;
        sensorOffset8M.y = 0.0f;
        shadowNum = 8;
        sensorOffset8M.z = 460.0f;
        al::addHitSensorEnemy(this, "Body", shadowNum, sensorOffset8M, 390.0f);
        al::initActorEffectKeeper(this, *info, "FireBar8M");
        al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "FireBar8M", &mMtx);
        al::emitEffect(&((al::IUseEffectKeeper&)*this), "FireBar8M", NULL);
        al::initActorSeKeeper(this, sead::SafeString("FireBar8M"), 3, al::getTransPtr(this), &mMtx);
    }
    al::setHitSensorMtxPtr(this, "Body", &mMtx);
    al::multMtx(&mMtx, *baseMtx, mLocalMtx);
    field<u8>(isUseShadow, 0x0) = 1;
    al::tryGetArg2((bool*)isUseShadow, *info);
    if (field<u8>(isUseShadow, 0x0) != 0) {
        al::initShadowKeeper(this, shadowNum);
        for (s32 i = 0; i < shadowNum; i++) {
            al::addShadowMaskCylinder(this, *info, (const char*)data_003F3144[i], &mMtx, 80.0f, 900.0f, 0.0f, 0.0f, (f32)(i + 1) * 100.0f);
        }
    }
    al::initExecutorMapObjMovement(this, *info);
    al::LiveActor::makeActorAppeared();
}
