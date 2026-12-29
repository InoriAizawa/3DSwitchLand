#include "Item/CoinRailMoveGenerator.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/Coin.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemGathering.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionStrikeSphere.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/CoinRailMoveGeneratorNrvDelay.hpp"
#include "Library/Nerve/CoinRailMoveGeneratorNrvMove.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Rail/RailPointArg.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/RailDrawer.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D66A0[];

void CoinRailMoveGenerator::endClipped()
{
    al::LiveActor::endClipped();
    for (s32 i = 0; mCoinGroup->mActorNum > i; i++) {
        al::LiveActor* actors = mCoinGroup->mActors[i];
        if (!actors->mFlags.mIsDead) actors->endClipped();
    }
}

void CoinRailMoveGenerator::startClipped()
{
    al::LiveActor::startClipped();
    for (s32 i = 0; mCoinGroup->mActorNum > i; i++) {
        al::LiveActor* actors = mCoinGroup->mActors[i];
        if (!actors->mFlags.mIsDead) actors->startClipped();
    }
}

// The first coin in the direction of travel that nobody has taken yet.
al::LiveActor* CoinRailMoveGenerator::findTopCoin()
{
    al::LiveActor* actors;
    bool isReachedEdge = al::isRailReachedEdge(mTopCoin);
    al::LiveActor* topCoin = mTopCoin;
    if (!isReachedEdge) {
        bool isLoop = al::isLoopRail(topCoin);
        s32 i = 0;
        s32 actorNum = mCoinGroup->mActorNum;
        if (!isLoop) {
            if (actorNum <= 0) return NULL;
            for (;;) {
                s32* p = &mCoinGroup->mActorNum;
                actors = (al::LiveActor*)field<s32>(p[1], *p * 4 - i * 4 - 0x4);
                if (!actors->mFlags.mIsDead) break;
                i++;
                if (mCoinGroup->mActorNum <= i) return NULL;
            }
        } else {
            if (actorNum <= 0) return NULL;
            for (;;) {
                actors = mCoinGroup->mActors[i];
                if (!actors->mFlags.mIsDead) break;
                i++;
                if (mCoinGroup->mActorNum <= i) return NULL;
            }
        }
    } else {
        bool isLoop2 = al::isLoopRail(topCoin);
        s32 j = 0;
        s32 actorNum2 = mCoinGroup->mActorNum;
        if (!isLoop2) {
            if (actorNum2 <= 0) return NULL;
            for (;;) {
                actors = mCoinGroup->mActors[j];
                if (!actors->mFlags.mIsDead) break;
                j++;
                if (mCoinGroup->mActorNum <= j) return NULL;
            }
        } else {
            if (actorNum2 <= 0) return NULL;
            for (;;) {
                s32* p2 = &mCoinGroup->mActorNum;
                actors = (al::LiveActor*)field<s32>(p2[1], *p2 * 4 - j * 4 - 0x4);
                if (!actors->mFlags.mIsDead) break;
                j++;
                if (mCoinGroup->mActorNum <= j) return NULL;
            }
        }
    }
    return actors;
}

void CoinRailMoveGenerator::setGathering(ItemGathering* gathering)
{
    mGathering = gathering;
}

void CoinRailMoveGenerator::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    for (s32 i = 0; mCoinGroup->mActorNum > i; i++) {
        al::LiveActor* actors = mCoinGroup->mActors[i];
        actors->appear();
        if (!actors->mFlags.mIsDead) al::emitEffect(actors ? &((al::IUseEffectKeeper&)*actors) : NULL, "Track", NULL);
        al::invalidateClipping(actors);
    }
    s32 j = 0;
    if (mCoinGroup->mActorNum > 0) {
        while (mCoinGroup->mActors[j]->mFlags.mIsDead) {
            j++;
            if (mCoinGroup->mActorNum <= j) return;
        }
        if (mDelay <= 0) {
            al::setNerve(this, &sCoinRailMoveGeneratorNrvMove);
            return;
        }
        al::setNerve(this, &sCoinRailMoveGeneratorNrvDelay);
    }
}

void CoinRailMoveGenerator::init(const al::ActorInitInfo& info)
{
    s32 string[3];
    Coin* p6;
    al::initExecutorEnemyMovement(this, info);
    al::initActorSRT(this, info);
    al::initActorClipping(this, info);
    al::initGroupClipping(this, info, 64);
    al::tryGetArg0(&mCoinNum, info);
    if (al::tryGetArg1(&mInterval, info)) mInterval *= 0.1f;
    if (al::tryGetArg2(&mMoveSpeed, info)) mMoveSpeed *= 0.1f;
    al::tryGetArg3(&mIsDrawRail, info);
    al::tryGetArg4(&mDelay, info);
    initRailKeeper(info);
    al::initRailClippingInfo(&mClippingTrans, this, 100.0f, 100.0f);
    if (mIsDrawRail) {
        void* p = operator new(0x6C);
        if (p) {
            new (((sead::SafeString*)string)) sead::SafeString("RailDrawer");
            new (p) RailDrawer("RailDrawer");
        }
        mRailDrawer = (RailDrawer*)p;
        vcall<void>(p, 0x4, (s32)&info);
    }
    void* p2 = operator new(0x14);
    if (p2) {
        new (p2) al::LiveActorGroup("CoinGroup", mCoinNum);
        field<s32>(p2, 0x0) = (s32)data_003D66A0;
    }
    void* p4 = p2;
    mCoinGroup = (al::LiveActorGroup*)p2;
    s32 i = 0;
    if (field<s32>(p2, 0x8) > 0) {
        do {
            p6 = new Coin("Coin");
            al::initCreateActorNoPlacementInfo((al::LiveActor*)p6, info);
            vcall<void>(p4, 0x0, (s32)p6);
            i++;
        } while (field<s32>(p4, 0x8) > i);
    }
    mRailPointNos = (s32*)operator new[](mCoinGroup->mActorNum << 2);
    al::LiveActorGroup* coinGroup = mCoinGroup;
    s32 j = 0;
    mTopCoin = *coinGroup->mActors;
    if (coinGroup->mActorNum > 0) {
        do {
            al::LiveActor* actors = mCoinGroup->mActors[j];
            actors->initRailKeeper(info);
            f32 coordSum = 0.0f;
            f32 coord = coordSum;
            s32 intervalNum = mCoinGroup->mActorNum - j - 1;
            if (intervalNum > 0) {
                if ((intervalNum & 1) != 0) coord = mInterval + coord;
                s32 pairNum = intervalNum >> 1;
                if (pairNum != 0) {
                    f32 interval = mInterval;
                    do {
                        coordSum = interval + coordSum;
                        pairNum--;
                        coord = interval + coord;
                    } while (pairNum != 0);
                }
                coord += coordSum;
            }
            al::calcRailPosAtCoord((sead::Vector3f*)((sead::SafeString*)string), actors, coord);
            al::moveToNearestRail(actors, *(sead::Vector3f*)((sead::SafeString*)string));
            al::resetPosition(actors);
            actors->makeActorDead();
            mRailPointNos[j] = al::getRailPointNo(actors);
            j++;
        } while (mCoinGroup->mActorNum > j);
    }
    al::initNerve(this, &sCoinRailMoveGeneratorNrvDelay, 0);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

void CoinRailMoveGenerator::kill()
{
    al::LiveActor::kill();
    for (s32 i = 0; mCoinGroup->mActorNum > i; i++) {
        al::LiveActor* actors = mCoinGroup->mActors[i];
        actors->kill();
    }
}

void CoinRailMoveGeneratorNrvMove::execute(al::NerveKeeper* a1)
{
    ((CoinRailMoveGenerator*)a1->mHost)->exeMove();
}

CoinRailMoveGenerator::CoinRailMoveGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mGathering = NULL;
    mCoinGroup = NULL;
    mCoinNum = 3;
    mInterval = 125.0f;
    mMoveSpeed = 10.0f;
    mTopCoin = NULL;
    mRailDrawer = NULL;
    mIsDrawRail = false;
    f32 clippingX = sead::Vector3f::zero.x;
    f32 clippingY = sead::Vector3f::zero.y;
    f32 clippingZ = sead::Vector3f::zero.z;
    mDelay = 0;
    mClippingTrans.x = clippingX;
    mClippingTrans.y = clippingY;
    mClippingTrans.z = clippingZ;
}

void CoinRailMoveGeneratorNrvDelay::execute(al::NerveKeeper* a1)
{
    s32 i = 0;
    CoinRailMoveGenerator* host = (CoinRailMoveGenerator*)a1->mHost;
    if (host->mCoinGroup->mActorNum > 0) {
        while (host->mCoinGroup->mActors[i]->mFlags.mIsDead) {
            i++;
            if (host->mCoinGroup->mActorNum <= i) goto L13;
        }
        if (!al::isGreaterEqualStep(host, host->mDelay)) return;
        al::setNerve(host, &sCoinRailMoveGeneratorNrvMove);
        return;
    }
L13:;
    host->kill();
}
