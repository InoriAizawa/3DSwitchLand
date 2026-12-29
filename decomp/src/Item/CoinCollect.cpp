#include "Item/CoinCollectParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Effect/EffectObjLiftLiner.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinCollect.hpp"
#include "Item/CoinCollectFunctor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorGet.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Item/LifeTimer.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/CounterHolder.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/GuideView3DEnable.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/PaneTextBuffer.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/CoinCollectNrvAppearFromEnemy.hpp"
#include "Library/Nerve/CoinCollectNrvMove.hpp"
#include "Library/Nerve/CoinCollectNrvStop.hpp"
#include "Library/Nerve/CoinCollectNrvThrow.hpp"
#include "Library/Nerve/CoinCollectNrvWait.hpp"
#include "Library/Nerve/CounterCollectCoinNrvFlash.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Save/CollectCoinNum.hpp"
#include "Save/GameDataFileCollectCoin.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern s32 data_003B12B8;
extern s32 data_003B12BC;

bool CoinCollect::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f vector;
    if (((!al::isSensorPlayer(other) || !rp::isMsgItemGet(msg)) && !al::isMsg35(msg)) || (al::isNerve(this, &sCoinCollectNrvAppearFromEnemy) ^ 1) == 0) return false;
    al::startHitReaction(this, "\203\122\203\214\203\116\203\147\203\122\203\103\203\223\203\121\203\142\203\147" /* コレクトコインゲット */);
    if (rp::isGotCollectCoin(mCollectCoinIndex)) {
        vector.setAdd(al::getTrans(this), mCoinAppearOffset);
        rp::startCoinCharger(3, mIsFixCoinCount, vector.x, vector.y, vector.z);
    }
    rp::getCollectCoin(mCollectCoinIndex);
    kill();
    return true;
}

void rp::appearCoinCollectFromEnemy(al::LiveActor* actor)
{
    sead::Vector3f* vector3f = &al::getTrans(actor);
    sead::Quatf* quatf = &al::getQuat(actor);
    (((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCoinCollect(actor))->appearFromEnemy(*vector3f, *quatf);
}

void CoinCollect::appearFromEnemy(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    al::updatePoseQuat(this, quat);
    al::setTrans(this, trans);
    al::moveTransLocalAxis(this, 1, 150.0f);
    al::invalidateClipping(this);
    sead::Vector3f* vector3f = &al::getTrans(this);
    mClippingCenter.x = vector3f->x;
    mClippingCenter.y = vector3f->y;
    mClippingCenter.z = vector3f->z;
    al::setNerve(this, &sCoinCollectNrvAppearFromEnemy);
    appear();
}

void CoinCollect::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    LifeTimer* lifeTimer = mLifeTimer;
    if (!lifeTimer) return;
    lifeTimer->start(mLifeTime);
}

void CoinCollect::initAfterPlacement()
{
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 z;
    f32 y;
    if (mIsConnect) {
        vector5.x = 0.0f;
        vector5.y = 1.0f;
        vector5.z = 0.0f;
        al::calcUpDirByQuat(&vector5, this);
        vector.setMul(vector5, -200.0f);
        vector2 = vector;
        sead::Vector3f* vector3f = &al::getTrans(this);
        vector6.setMul(vector5, 50.0f);
        vector4 = vector6;
        vector7.setAdd(*vector3f, vector4);
        vector3 = vector7;
        al::attachMtxConnectorToCollision(mMtxConnector, this, vector3, vector2);
    }
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    f32 x19 = vector3f2->x;
    y = vector3f2->y;
    mInitTrans.z = vector3f2->z;
    mInitTrans.x = x19;
    mInitTrans.y = y;
    sead::Quatf* quatf = &al::getQuat(this);
    f32 w = quatf->w;
    f32 y2 = quatf->y;
    z = quatf->z;
    mInitQuat.x = quatf->x;
    mInitQuat.w = w;
    mInitQuat.y = y2;
    mInitQuat.z = z;
    if (al::isExistRail(this)) return;
    sead::Vector3f* vector3f3 = al::getShadowSize(this, 0);
    al::expandClippingRadiusToGround(this, &mClippingCenter, vector3f3->y);
}

void CoinCollect::init(const al::ActorInitInfo& info)
{
    sead::Vector3f coinAppearHeight2;
    s32 shadowLength;
    f32 coinAppearHeight;
    const char* objectName;
    s32 fixCoinCount;
    al::FunctorBase functorBase;
    const char* suffix;
    const char* archiveName;
    f32 y;
    al::tryGetObjectName(&objectName, info);
    bool isMystery = al::isEqualString(objectName, "CoinCollectMystery");
    if (isMystery) mIsMystery = true;
    al::tryGetArg0(&mCollectCoinIndex, info);
    if (mCollectCoinIndex == -1) mCollectCoinIndex = 1;
    if ((u32)(mCollectCoinIndex - 1) >= 3) mCollectCoinIndex = 1;
    s32 coinIndex = mCollectCoinIndex - 1;
    mCollectCoinIndex = coinIndex;
    bool isGot = rp::isGotCollectCoin(coinIndex);
    if (!isGot) {
        archiveName = "CoinCollect";
        if (mIsMystery) goto L2A;
    } else {
        archiveName = "CoinCollectEmpty";
        if (mIsMystery) goto L2A;
    }
    suffix = NULL;
    goto L2D;
L2A:;
    suffix = "Mystery";
L2D:;
    al::initActorWithArchiveName(this, info, archiveName, suffix);
    al::moveTransLocalAxis(this, 1, 150.0f);
    al::tryGetArg1(&mIsConnect, info);
    if (mIsConnect) {
        mMtxConnector = new al::MtxConnector();
    }
    shadowLength = -1;
    bool isShadowLengthGiven = al::tryGetArg2(&shadowLength, info);
    if (isShadowLengthGiven) {
        sead::Vector3f* vector3f = al::getShadowSize(this, 0);
        f32 x17 = vector3f->x;
        y = vector3f->y;
        coinAppearHeight2.z = vector3f->z;
        coinAppearHeight2.x = x17;
        coinAppearHeight2.y = y;
        coinAppearHeight2.y = (f32)shadowLength;
        al::setShadowSize(this, coinAppearHeight2, 0);
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        mClippingCenter.x = vector3f2->x;
        mClippingCenter.y = vector3f2->y;
        mClippingCenter.z = vector3f2->z;
        al::setClippingInfo(this, &mClippingCenter, coinAppearHeight2.y);
    }
    al::tryGetArg3(&mLifeTime, info);
    if (mLifeTime != -1) {
        al::invalidateClipping(this);
        al::onDrawClipping(this);
        mLifeTimer = new LifeTimer(this, true, false);
    }
    bool isRail = al::isExistRail(info);
    if (!isRail) {
        al::initNerve(this, &sCoinCollectNrvWait, 0);
    } else {
        initRailKeeper(info);
        al::setSyncRailToStart(this);
        al::initRailClippingInfo(&mClippingCenter, this, 100.0f, 100.0f);
        al::initNerve(this, &sCoinCollectNrvMove, 0);
    }
    al::tryGetArg4(&mRailSpeed, info);
    al::tryGetArg5(&mIsStopAtRailEnd, info);
    if (mIsMystery) {
        coinAppearHeight = 0.0f;
        bool isHeightGiven = al::tryGetArg6(&coinAppearHeight, info);
        if (isHeightGiven) mCoinAppearOffset.y += coinAppearHeight;
    }
    fixCoinCount = -1;
    al::tryGetArg7(&fixCoinCount, info);
    mIsFixCoinCount = fixCoinCount != -1 ? 1 : 0;
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::tryStartAction(this, "Wait");
    s32 v55 = data_003B12BC;
    functorBase.mFunction = data_003B12B8;
    functorBase.mFunctionAdjustment = v55;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5ADC;
    functorBase.mObject = this;
    bool isListening = al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase);
    if (isListening) al::setNerve(this, &sCoinCollectNrvWait);
    al::trySyncStageSwitchAppear(this);
}

void rp::setGotCollectCoin(s32 index)
{
    PlaySession* playSession = getPlaySession();
    s32 v = index;
    if (v < 0) {
        v = 0;
    } else if (v > 2) {
        v = 2;
    }
    playSession->mCollectCoins[v] = true;
}

static void startGet(CounterCollectCoin* counter, s32 index)
{
    if (!counter->mIsAlive) counter->appear();

    al::Se* se = al::startSeByName(counter, "SeSyGetCollectCoin");
    s32 gotNum = 0;
    for (s32 i = 0; i < 3; i++) {
        if (counter->mIsGot[i]) gotNum++;
    }
    switch (gotNum) {
    case 0:
        al::setSeParam(se, 0, 0);
        break;
    case 1:
        al::setSeParam(se, 0, 1);
        break;
    case 2:
        al::setSeParam(se, 0, 2);
        al::startSeByName(counter, "SeSyCollectCoinComplete");
        break;
    }
    counter->mIsGot[index] = true;

    al::IUseEffectKeeper* effectUser = counter;
    switch (rp::getCollectCoinNum()) {
    case 1:
        al::emitEffect(effectUser, "Get1", NULL);
        break;
    case 2: {
        const char* effectNames[] = { "GetRare0", "GetRare1" };
        al::emitEffect(effectUser, effectNames[index], NULL);
        break;
    }
    case 3: {
        const char* effectNames[] = { "Get0", "Get1", "Get2" };
        al::emitEffect(effectUser, effectNames[index], NULL);
        break;
    }
    }
    rp::replaceTextChar(counter, "TxtCoin", index, true);
    al::setNerve((al::LiveActor*)counter, &sCounterCollectCoinNrvFlash);
}

void rp::startCollectCoinGet(s32 index)
{
    CounterHolder* counterHolder = (CounterHolder*)al::getSceneObj(cSceneObjId_CounterHolder);
    startGet(counterHolder->mCounterCollectCoin, index);
}

CoinCollect::CoinCollect(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y;
    f32 z;
    mMtxConnector = NULL;
    mLifeTimer = NULL;
    mInitTrans = *&sead::Vector3f::zero;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mInitQuat.x = sead::Quatf::unit.x;
    mInitQuat.y = x5;
    mInitQuat.z = x6;
    mInitQuat.w = x7;
    mCollectCoinIndex = -1;
    mLifeTime = -1;
    mRailSpeed = 3.0f;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mClippingCenter.x = sead::Vector3f::zero.x;
    mClippingCenter.y = y;
    mClippingCenter.z = z;
    mIsConnect = false;
    mIsMystery = false;
    mIsStopAtRailEnd = false;
    mIsFixCoinCount = false;
    mCoinAppearOffset = *&sead::Vector3f::zero;
    f32 x8 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    mThrowStartTrans.z = sead::Vector3f::zero.z;
    mThrowStartTrans.x = x8;
    mThrowStartTrans.y = y2;
}

void rp::getCollectCoin(s32 index)
{
    if (rp::isGotCollectCoin(index)) return;
    rp::startCollectCoinGet(index);
    rp::setGotCollectCoin(index);
}

void rp::replaceTextChar(al::LayoutActor* layout, const char* paneName, s32 index, bool isGot)
{
    const char16* p = al::getPaneStringBuffer(layout, paneName);
    if (p) {
        sead::WFormatFixedSafeString<4> wFormatFixedSafeString2(p);
        sead::WFormatFixedSafeString<2> wFormatFixedSafeString(L"%c", rp::getCollectCoinIconChar(isGot));
        copyStringAt(&wFormatFixedSafeString2, index, wFormatFixedSafeString, -1);
        rp::setPaneStringWithTag(layout, paneName, wFormatFixedSafeString2.cstr());
    }
}

void CoinCollectNrvMove::execute(al::NerveKeeper* a1)
{
    CoinCollect* host = (CoinCollect*)a1->mHost;
    if (!host->mIsStopAtRailEnd || !al::isRailReachedEnd(host)) {
        al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvCollectCoinMove", 2);
        al::moveSyncRailTurn(host, host->mRailSpeed);
        LifeTimer* lifeTimer = host->mLifeTimer;
        if (lifeTimer) {
            lifeTimer->update();
            if (host->mLifeTimer->mIsEnd) host->kill();
        }
    } else {
        al::setNerve(host, &sCoinCollectNrvStop);
    }
}

void CoinCollectNrvStop::execute(al::NerveKeeper* a1)
{
    CoinCollect* host = (CoinCollect*)a1->mHost;
    LifeTimer* lifeTimer = host->mLifeTimer;
    if (lifeTimer) {
        lifeTimer->update();
        if (host->mLifeTimer->mIsEnd) host->kill();
    }
}

void CoinCollectNrvWait::execute(al::NerveKeeper* a1)
{
    CoinCollect* host = (CoinCollect*)a1->mHost;
    LifeTimer* lifeTimer = host->mLifeTimer;
    if (lifeTimer) {
        lifeTimer->update();
        if (host->mLifeTimer->mIsEnd) host->kill();
    }
    if (!host->mMtxConnector) return;
    al::setTrans(host, host->mInitTrans);
    al::setQuat(host, host->mInitQuat);
    al::connectPoseQT(host, host->mMtxConnector);
}

void CoinCollectNrvAppearFromEnemy::execute(al::NerveKeeper* a1)
{
    CoinCollect* host = (CoinCollect*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AppearFromEnemy");
    if (!al::isActionEnd(host)) return;
    al::validateClipping(host);
    al::tryStartAction(host, "Wait");
    al::setNerve(host, &sCoinCollectNrvWait);
}

void CoinCollectNrvThrow::execute(al::NerveKeeper* a1)
{
    CoinCollect* host = (CoinCollect*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Throw");
    f32 rate = al::calcNerveRate(host, 0x96);
    al::lerpVec(al::getTransPtr(host), host->mThrowStartTrans, host->mInitTrans, rate);
    f32* transY = &al::getTransPtr(host)->y;
    f32 heightDiff = host->mThrowStartTrans.y - host->mInitTrans.y;
    if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
    f32 arc = sinF(rate * 180.0f * 0.017453292f);
    *transY = *transY + heightDiff * 0.6f * arc;
    if (!al::isStep(host, 0x96)) return;
    al::validateClipping(host);
    al::tryStartAction(host, "Wait");
    al::setNerve(host, &sCoinCollectNrvWait);
}
