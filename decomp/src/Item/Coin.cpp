#include "Item/Collider.hpp"

#include "Boss/SphereHitInfo.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/Utsubo.hpp"
#include "Item/Coin.hpp"
#include "Item/CoinFunctor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemGathering.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Item/LifeTimer.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/ClockMapPartsNrvWait.hpp"
#include "Library/Nerve/CoinNrvGot.hpp"
#include "Library/Nerve/CoinNrvTimeUp.hpp"
#include "Library/Nerve/CoinNrvWait.hpp"
#include "Library/Nerve/ItemGatheringNrvComplete.hpp"
#include "Library/Nerve/ItemGatheringNrvFail.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/Billboard.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "Sequence/CourseIdUtil.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern s32 data_003BD468;
extern s32 data_003BD46C;
extern u8 data_003BD470[];

f32 Coin::getColliderRadius()
{
    return 60.0f;
}

void ItemGathering::tryAppear()
{
    if (!mFlags.mIsDead || al::isNerve(this, &sItemGatheringNrvComplete) || al::isNerve(this, &sItemGatheringNrvFail)) return;
    appear();
}

al::Collider::Collider(sead::Matrix34f* mtx, sead::Vector3f* trans, sead::Vector3f* gravity, f32 radius, f32 offsetY, s32 num)
{
    mTriangleFilter = NULL;
    mGravityPtr = gravity;
    mPartsFilter = NULL;
    mBaseMtx = mtx;
    mTransPtr = trans;
    mRadius = radius;
    mOffsetY = offsetY;
    mOffset = NULL;
    mMaxHitInfoNum = num;
    mHitInfoNum = 0;
    mHitInfos = NULL;
    mFixVector.x = 0.0f;
    mFixVector.y = 0.0f;
    mFixVector.z = 0.0f;
    mFloorDepth = 0.0f;
    mWallDepth = 0.0f;
    mCeilingDepth = 0.0f;
    mTimeInAir = 0;
    mLastFloorNormal.x = 0.0f;
    mLastFloorNormal.y = 1.0f;
    mLastFloorNormal.z = 0.0f;
    mPreviousPosition = *trans;
    mPreviousRadius = radius;
    u32 maxHitInfoNum = mMaxHitInfoNum;
    if ((s32)maxHitInfoNum == 0) {
        mHitInfos = NULL;
    } else {
        void* p4 = operator new[](maxHitInfoNum * 0x88);
        if (p4) constructArray(p4, (void*)&al::constructSphereHitInfo, 0x88, maxHitInfoNum);
        mHitInfos = (al::SphereHitInfo*)p4;
    }
    mHitInfoNum = 0;
    mFloorDepth = -99999.0f;
    mWallDepth = -99999.0f;
    mCeilingDepth = -99999.0f;
    mFixVector.x = 0.0f;
    mFixVector.y = 0.0f;
    mFixVector.z = 0.0f;
    mFlags = mFlags & ~0x3C | 3;
}

void al::LiveActor::initCollider(s32 num, f32 radius, f32 offsetY)
{
    void* p = operator new(0x200);
    void* p2 = p;
    if (p2) {
        sead::Vector3f* vector3f = &al::getGravity(this);
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        new (p2) al::Collider(getBaseMtx(), vector3f2, vector3f, radius, offsetY, num);
        p = p2;
    }
    mCollider = (al::Collider*)p;
    mFlags.mIsCollideOff = false;
}

Coin::Coin(const char* name)
    : al::MapObjActor(name)
{
    f32 y;
    f32 z;
    mGathering = NULL;
    mMtxConnector = NULL;
    mLifeTimer = NULL;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mInitialQuat.x = sead::Quatf::unit.x;
    mInitialQuat.y = x5;
    mInitialQuat.z = x6;
    mInitialQuat.w = x7;
    mIsNoCollider = true;
    mIsInWater = false;
    mLifeTime = -1;
    mInitialTrans = *&sead::Vector3f::zero;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mClippingCenter.x = sead::Vector3f::zero.x;
    mClippingCenter.y = y;
    mClippingCenter.z = z;
    rp::createCoinRotater();
}

bool Coin::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v = rp::isMsgItemGetByPlayer(msg, other);
    if (v) {
        if (!al::isNerve(this, &sCoinNrvGot) && !al::isNerve(this, &sCoinNrvTimeUp)) {
            rp::getCoin(this);
            al::setNerve(this, &sCoinNrvGot);
            ItemGathering* gathering = mGathering;
            if (gathering) gathering->checkComplete();
            al::tryOnSwitchDeadOn(&((al::IUseStageSwitch&)*this));
            kill();
            return true;
        }
        v = false;
    }
    return v;
}

void Coin::initPlaced(const al::ActorInitInfo& info)
{
    sead::Vector3f shadowSize;
    al::FunctorBase offFunctor;
    s32 shadowLength;
    al::FunctorBase onFunctor;
    const char* objectName;
    s32 placeType;
    s32 lifeTime;
    objectName = NULL;
    al::tryGetObjectName(&objectName, info);
    if (!al::isEqualString(objectName, "CoinSensorSmall")) {
        al::initActor(this, info);
    } else {
        al::initActorWithArchiveName(this, info, "Coin", "SensorSmall");
    }
    sead::Quatf* quatf = &al::getQuat(this);
    f32 x13 = quatf->x;
    f32 y = quatf->y;
    f32 z = quatf->z;
    mInitialQuat.w = quatf->w;
    mInitialQuat.x = x13;
    mInitialQuat.y = y;
    mInitialQuat.z = z;
    rp::moveTransLocalUp70(this);
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x18 = vector3f->x;
    f32 y2 = vector3f->y;
    mInitialTrans.z = vector3f->z;
    mInitialTrans.x = x18;
    mInitialTrans.y = y2;
    placeType = -1;
    if (al::tryGetArg0(&placeType, info)) {
        s32 placeType2 = placeType;
        if (placeType2 == 0) {
            initCollider(0, Coin::getColliderRadius(), 0.0f);
            mIsNoCollider = false;
        } else if (placeType2 == 1) {
            mMtxConnector = new al::MtxConnector();
        }
    }
    lifeTime = -1;
    if (al::tryGetArg1(&lifeTime, info)) {
        mLifeTimer = new LifeTimer(this, true, false);
        mLifeTime = lifeTime;
        al::invalidateClipping(this);
        al::onDrawClipping(this);
    }
    shadowLength = -1;
    if (al::tryGetArg2(&shadowLength, info)) {
        sead::Vector3f* vector3f2 = al::getShadowSize(this, 0);
        f32 x43 = vector3f2->x;
        f32 y3 = vector3f2->y;
        shadowSize.z = vector3f2->z;
        shadowSize.x = x43;
        shadowSize.y = y3;
        shadowSize.y = (f32)shadowLength;
        al::setShadowSize(this, shadowSize, 0);
        al::expandClippingRadiusByShadowLength(this, &mClippingCenter, shadowSize.y);
    }
    copy<2>(&offFunctor.mFunction, (void*)data_003BD470);
    field<s32>(&offFunctor, 0x0) = (s32)data_003D5DCC;
    offFunctor.mObject = this;
    s32 v27 = data_003BD468;
    s32 v28 = data_003BD46C;
    field<s32>(&onFunctor, 0x0) = (s32)data_003D5DCC;
    onFunctor.mObject = this;
    onFunctor.mFunction = v27;
    onFunctor.mFunctionAdjustment = v28;
    if (!al::listenStageSwitchOnOffAppear(&((al::IUseStageSwitch&)*this), onFunctor, offFunctor)) {
        makeActorAppeared();
        return;
    }
    makeActorDead();
}

void Coin::setGathering(ItemGathering* gathering)
{
    mGathering = gathering;
}

void Coin::makeActorAppeared()
{
    if (!al::isNerve(this, &sCoinNrvGot) && !al::isNerve(this, &sCoinNrvTimeUp)) {
        al::LiveActor::makeActorAppeared();
        LifeTimer* lifeTimer = mLifeTimer;
        if (lifeTimer) {
            lifeTimer->start(mLifeTime);
            ItemGathering* gathering = mGathering;
            if (gathering) gathering->tryAppear();
        }
    }
}

void Coin::initAfterPlacement()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f upDir;
    sead::Vector3f rayStart;
    sead::Vector3f rayDir;
    sead::Vector3f vector;
    if (mMtxConnector) {
        al::calcUpDirByQuat(&upDir, this);
        sead::Vector3f* vector3f = &al::getTrans(this);
        vector.setMul(upDir, 50.0f);
        vector2 = vector;
        vector3.setAdd(*vector3f, vector2);
        rayStart = vector3;
        vector4.setMul(upDir, -250.0f);
        rayDir = vector4;
        al::attachMtxConnectorToCollision(mMtxConnector, this, rayStart, rayDir);
    }
    if (!mCollider) mIsInWater = al::isInWater(al::getTrans(this));
}

void Coin::init(const al::ActorInitInfo& info)
{
    al::initNerve(this, &sCoinNrvWait, 0);
    if (al::isPlaced(info)) {
        initPlaced(info);
        return;
    }
    al::initChildActorWithArchiveNameNoPlacementInfo(this, info, "Coin", NULL);
    makeActorDead();
}

void Coin::kill()
{
    al::LiveActor::kill();
}

void CoinNrvTimeUp::execute(al::NerveKeeper* a1)
{

}

void CoinNrvGot::execute(al::NerveKeeper* a1)
{

}

bool Coin::isGot()
{
    if (!mLifeTimer) return false;
    return al::isNerve(this, &sCoinNrvGot);
}
