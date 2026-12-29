#include "Item/CoinRing.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinCharger.hpp"
#include "Item/CoinRingState.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemGathering.hpp"
#include "Item/LifeTimer.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/CoinRingNrvAppear.hpp"
#include "Library/Nerve/CoinRingNrvChargeCoin.hpp"
#include "Library/Nerve/CoinRingNrvGot.hpp"
#include "Library/Nerve/CoinRingNrvTimeUp.hpp"
#include "Library/Nerve/CoinRingNrvWait.hpp"
#include "Library/Nerve/CoinRingNrvWaitTimer.hpp"
#include "Library/Nerve/CollapseBreakMapPartsNrvSign.hpp"
#include "Library/Nerve/CollapseBreakMapPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/CollapseBreakMapParts.hpp"
#include "MapObj/CollapseMapPartsFallSign.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/TimerSe.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CollapseBreakMapParts::startFall()
{
    if (!al::isNerve(this, &sCollapseBreakMapPartsNrvWait) && !al::isNerve(this, &sCollapseBreakMapPartsNrvSign)) return;
    if (mBreakModel->mFlags.mIsDead) {
        al::LiveActor* breakModel = mBreakModel;
        breakModel->appear();
    }
    al::tryStartActionIfExist(mBreakModel, "Break");
    al::startNerveAction(this, "Fall");
    al::invalidateClipping(this);
}

void CollapseBreakMapParts::startBreak()
{
    if (al::isNerve(this, &sCollapseBreakMapPartsNrvBreak)) return;
    al::invalidateCollisionParts(this);
    if (mBreakModel->mFlags.mIsDead) {
        al::LiveActor* breakModel = mBreakModel;
        breakModel->appear();
    }
    al::tryStartActionIfExist(mBreakModel, "Fall");
    al::startNerveAction(this, "Break");
    al::invalidateClipping(this);
}

bool CoinRing::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Matrix34f invMtx;
    sead::Vector3f localPos;
    if (al::isSensorPlayer(other) && rp::isMsgItemGet(msg) && (al::isNerve(this, &sCoinRingNrvAppear) || al::isNerve(this, &sCoinRingNrvWait) || al::isNerve(this, &sCoinRingNrvWaitTimer))) {
        f32 bodyRadius = al::getSensorRadius(this, "Body");
        sead::Vector3f* velocity = &al::getVelocity(other->mParentActor);
        f32 velocityX = velocity->x;
        f32 velocityY = velocity->y;
        f32 velocityZ = velocity->z;
        if (!(bodyRadius < __builtin_sqrtf(velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ))) {
            invertMatrix(&invMtx, getBaseMtx());
            f32 posX = other->mPosition.x;
            f32 posY = other->mPosition.y;
            localPos.z = other->mPosition.z;
            localPos.x = posX;
            localPos.y = posY;
            transformVector(&localPos, &invMtx, &localPos);
            f32 distance = localPos.z;
            if (!(distance > 0.0f)) distance = -distance;
            if (distance >= 20.0f) return false;
        } else if (!rp::isSensorPassThroughRing(this, other)) {
            return false;
        }
        al::startHitReactionGet(this);
        al::setNerve(this, &sCoinRingNrvGot);
        return true;
    }
    return false;
}

void CoinRing::setGathering(ItemGathering* gathering)
{
    mGathering = gathering;
}

void CoinRing::init(const al::ActorInitInfo& info)
{
    s32 isFixedCoinCounter;
    al::initActor(this, info);
    al::initNerve(this, &sCoinRingNrvWait, 0);
    mCoinCharger = new CoinCharger(*info.mLayoutInitInfo);
    bool isRingShadow = rp::tryInitRingShadowByArg(this, info, &mShadowMtx, 0);
    if (!isRingShadow) {
        rp::tryInitShadowLengthByArg(this, info, &mClippingTrans, 2);
    } else {
        rp::tryInitShadowLengthRateByArg(this, info, &mClippingTrans, 2);
    }
    isFixedCoinCounter = -1;
    al::tryGetArg3(&isFixedCoinCounter, info);
    mIsFixedCoinCounter = isFixedCoinCounter != -1 ? 1 : 0;
    bool isWaitAppear = al::trySyncStageSwitchAppearOnly(this);
    if (isWaitAppear) {
        mLifeTimer = new LifeTimer(this, true, false);
        al::invalidateClipping(this);
        al::setNerve(this, &sCoinRingNrvAppear);
    }
}

void CoinRing::appear()
{
    al::LiveActor::appear();
    LifeTimer* lifeTimer = mLifeTimer;
    if (!lifeTimer) return;
    lifeTimer->start(0x12C);
}

CoinRing::CoinRing(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mGathering = NULL;
    mCoinCharger = NULL;
    mLifeTimer = NULL;
    nn::math::MTX34Copy(&mShadowMtx, &sIdentityMatrix34);
    f32 clippingY = sead::Vector3f::zero.y;
    f32 clippingZ = sead::Vector3f::zero.z;
    mClippingTrans.x = sead::Vector3f::zero.x;
    mClippingTrans.y = clippingY;
    mClippingTrans.z = clippingZ;
    mIsFixedCoinCounter = false;
}

void CoinRingNrvAppear::execute(al::NerveKeeper* a1)
{
    CoinRing* host = (CoinRing*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) al::tryStartAction(host, "Appear");
    rp::holdTimerSe(host->mLifeTimer->mTime > 0x5A ? 0 : 1);
    LifeTimer* lifeTimer = host->mLifeTimer;
    lifeTimer->update();
    if (host->mLifeTimer->mIsEnd) {
        al::setNerve(host, &sCoinRingNrvTimeUp);
        return;
    }
    bool isAnimEnd = al::isActionEnd(host);
    if (!isAnimEnd) return;
    al::setNerve(host, &sCoinRingNrvWaitTimer);
}

void CoinRingNrvTimeUp::execute(al::NerveKeeper* a1)
{
    CoinRing* host = (CoinRing*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    ItemGathering* gathering = host->mGathering;
    if (gathering) gathering->checkFail();
    rp::startTimeUpSe();
    host->kill();
}

void CoinRingNrvChargeCoin::execute(al::NerveKeeper* a1)
{
    sead::Vector3f offset;
    sead::Vector3f startPos;
    sead::Vector3f vector;
    CoinRing* host = (CoinRing*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* playerPos = &rp::getPlayerTrans();
        offset.x = 0.0f;
        offset.y = 80.0f;
        offset.z = 0.0f;
        vector.setAdd(*playerPos, offset);
        startPos = vector;
        host->mCoinCharger->start(startPos, 5, host->mIsFixedCoinCounter);
    }
    host->mCoinCharger->updateNerve();
    if (!host->mCoinCharger->isEnd()) return;
    host->kill();
}

void CoinRingNrvGot::execute(al::NerveKeeper* a1)
{
    CoinRing* host = (CoinRing*)a1->mHost;
    if (al::isFirstStep(host)) {
        ItemGathering* gathering = host->mGathering;
        if (gathering) gathering->checkComplete();
        al::tryStartAction(host, "Disappear");
        al::invalidateClipping(host);
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sCoinRingNrvChargeCoin);
}

void CoinRingNrvWaitTimer::execute(al::NerveKeeper* a1)
{
    CoinRing* host = (CoinRing*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) al::tryStartAction(host, "Wait");
    bool isTimer = al::isNerve(host, &sCoinRingNrvWaitTimer);
    if (isTimer) {
        rp::holdTimerSe(host->mLifeTimer->mTime > 0x5A ? 0 : 1);
        LifeTimer* lifeTimer = host->mLifeTimer;
        lifeTimer->update();
        if (host->mLifeTimer->mIsEnd) al::setNerve(host, &sCoinRingNrvTimeUp);
    }
}

void CoinRingNrvWait::execute(al::NerveKeeper* a1)
{
    CoinRing* host = (CoinRing*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) al::tryStartAction(host, "Wait");
    bool isTimer = al::isNerve(host, &sCoinRingNrvWaitTimer);
    if (isTimer) {
        rp::holdTimerSe(host->mLifeTimer->mTime > 0x5A ? 0 : 1);
        LifeTimer* lifeTimer = host->mLifeTimer;
        lifeTimer->update();
        if (host->mLifeTimer->mIsEnd) al::setNerve(host, &sCoinRingNrvTimeUp);
    }
}
