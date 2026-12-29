#include "Enemy/KillerGeneratorParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/Killer.hpp"
#include "Enemy/KillerBase.hpp"
#include "Enemy/KillerGenerator.hpp"
#include "Enemy/KillerKind.hpp"
#include "Enemy/KillerMagnum.hpp"
#include "Enemy/KillerTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/Ceil.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/KillerGeneratorNrvFirstGenerate.hpp"
#include "Library/Nerve/KillerGeneratorNrvGenerate.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D6610[];

void KillerBase::setInitFront(const sead::Vector3f& front)
{
    sead::Vector3f up;
    mInitFront.x = front.x;
    mInitFront.y = front.y;
    mInitFront.z = front.z;
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 x5 = -gravity->y;
    f32 x6 = -gravity->z;
    up.x = -gravity->x;
    up.y = x5;
    up.z = x6;
    if (al::isParallelDirection(front, up, 0.01f)) up = sead::Vector3f::ez;
    al::makeQuatFrontUp(al::getQuatPtr(this), front, up);
}

void KillerBase::setInitTrans(const sead::Vector3f& trans)
{
    mInitTrans.x = trans.x;
    mInitTrans.y = trans.y;
    mInitTrans.z = trans.z;
}

void KillerGeneratorNrvGenerate::execute(al::NerveKeeper* a1)
{
    al::LiveActor* killer;
    KillerGenerator* host = (KillerGenerator*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (host->mSubKillerKind > cKillerKind_None && host->mGenerateCount % (host->mSubKillerInterval + 1) == 0) {
            killer = host->mSubKillerGroup->getDeadActor();
            if (!killer) goto L3C;
        } else {
            killer = host->mKillerGroup->getDeadActor();
            if (!killer) goto L3C;
        }
        s32 prepareStep = host->mPrepareStep;
        s32 killerPrepareStep = toInt(0.5f * (f32)prepareStep);
        field<s32>(killer, 0x7C) = killerPrepareStep;
        s32 killerShakeStep = toInt(0.25f * (f32)prepareStep);
        field<s32>(killer, 0x80) = killerShakeStep;
        field<s32>(killer, 0x84) = prepareStep - (killerPrepareStep + killerShakeStep);
        field<u8>(killer, 0x90) = host->mIsKillerCollide;
        vcall<void>(killer, 0x60);
        host->mGenerateCount++;
    }
L3C:;
    if (!al::isGreaterEqualStep(host, host->mInterval)) return;
    al::setNerve(host, &sKillerGeneratorNrvGenerate);
}

KillerGenerator::KillerGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mKillerLifeStep = 0x78;
    mInterval = 0x64;
    mKillerSpeed = 20.0f;
    mKillerGroup = NULL;
    mSubKillerKind = cKillerKind_None;
    mSubKillerGroup = NULL;
    mFirstInterval = 0;
    mFirstPrepareStep = 0x28;
    mGenerateCount = 0;
    mSuperLeafCount = 0;
    mKillerKind = cKillerKind_Killer;
    mPrepareStep = 0x28;
    mSubKillerInterval = 3;
    mIsKillerCollide = false;
    mSuperLeafInterval = 1;
    mAppearedSuperLeafNum = 0;
    mMaxSuperLeafNum = 1;
    mAppearedCoinNum = 0;
    mMaxCoinNum = 3;
}

bool al::tryGetArg8(s32* arg, const al::ActorInitInfo& info)
{
    s32 b18;
    s32 isExist;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (placementInfo->isValid() && placementInfo->tryGetIntByKey(&b18, "Arg8")) {
        s32 v2 = b18;
        if (v2 != -1) {
            isExist = 1;
            *arg = v2;
            return isExist;
        }
    }
    isExist = 0;
    return isExist;
}

void KillerGenerator::init(const al::ActorInitInfo& info)
{
    void* newKiller;
    void* killer_;
    void* subKiller;
    void* newSubKiller;
    al::initNerve(this, &sKillerGeneratorNrvFirstGenerate, 0);
    al::initActorPoseTFSV(this);
    al::initActorSRT(this, info);
    al::initExecutorEnemyMovement(this, info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::tryGetArg0(&mInterval, info);
    al::tryGetArg1(&mKillerLifeStep, info);
    if (al::tryGetArg2(&mKillerSpeed, info)) mKillerSpeed *= 0.1f;
    al::tryGetArg3(&mFirstPrepareStep, info);
    al::tryGetArg4((s32*)&mSubKillerKind, info);
    al::tryGetArg5(&mSubKillerInterval, info);
    al::tryGetArg6(&mPrepareStep, info);
    al::tryGetArg7(&mIsKillerCollide, info);
    al::tryGetArg8(&mSuperLeafInterval, info);
    s32 interval = mInterval;
    s32 prepareStep = mPrepareStep;
    s32 firstInterval = interval - prepareStep + mFirstPrepareStep;
    mFirstInterval = firstInterval;
    s32 killerStep = prepareStep + mKillerLifeStep + 0x14;
    if (firstInterval <= 0) firstInterval = 0;
    mFirstInterval = firstInterval;
    s32 killerNum = toInt(ceilF((f32)killerStep / (f32)interval));
    void* newGroup = operator new(0x14);
    if (newGroup) {
        new (newGroup) al::LiveActorGroup("KillerGroup", killerNum);
        field<s32>(newGroup, 0x0) = (s32)data_003D6610;
    }
    mKillerGroup = (al::LiveActorGroup*)newGroup;
    if (al::isObjectName(info, "KillerTailGenerator")) mKillerKind = cKillerKind_Tail;
    if (al::isObjectName(info, "KillerMagnumGenerator")) {
        mMaxCoinNum = 9;
        mKillerKind = cKillerKind_Magnum;
    }
    for (s32 i = 0; i < mKillerGroup->mMaxActorNum; i++) {
        KillerKind killerKind = mKillerKind;
        if (killerKind == cKillerKind_Killer) {
            newKiller = new Killer("\203\114\203\211\201\133" /* キラー */);
        } else {
            if (killerKind != cKillerKind_Tail) {
                if (killerKind == cKillerKind_Magnum) {
                    void* newMagnum = operator new(0xA0);
                    if (newMagnum) {
                        new (newMagnum) KillerMagnum("\203\114\203\211\201\133\203\175\203\117\203\151\203\200" /* キラーマグナム */);
                        killer_ = newMagnum;
                        goto L95;
                    }
                }
                killer_ = NULL;
                goto L95;
            }
            newKiller = operator new(0xB0);
            void* p4 = newKiller;
            if (p4) {
                new (p4) KillerTail("\203\114\203\211\201\133\203\145\203\103\203\213" /* キラーテイル */);
                newKiller = p4;
            }
        }
        killer_ = newKiller;
    L95:;
        al::initCreateActorNoPlacementInfo((al::LiveActor*)killer_, info);
        al::LiveActorGroup* killerGroup = mKillerGroup;
        killerGroup->registerActor((al::LiveActor*)killer_);
    }
    for (s32 j = 0; mKillerGroup->mActorNum > j; j++) {
        al::LiveActor* groupKiller = mKillerGroup->mActors[j];
        field<s32>(groupKiller, 0x60) = (s32)this;
        ((KillerBase*)groupKiller)->setInitTrans(al::getTrans(this));
        ((KillerBase*)groupKiller)->setInitFront(al::getFront(this));
        field<s32>(groupKiller, 0x88) = mKillerLifeStep;
        field<f32>(groupKiller, 0x8C) = mKillerSpeed;
        field<u8>(groupKiller, 0x90) = mIsKillerCollide;
    }
    KillerKind subKillerKind = mSubKillerKind;
    if (subKillerKind > cKillerKind_None && mKillerKind != subKillerKind) {
        void* newSubGroup = operator new(0x14);
        if (newSubGroup) {
            new (newSubGroup) al::LiveActorGroup("SubKillerGroup", killerNum);
            field<s32>(newSubGroup, 0x0) = (s32)data_003D6610;
        }
        mSubKillerGroup = (al::LiveActorGroup*)newSubGroup;
        for (s32 k = 0; k < mSubKillerGroup->mMaxActorNum; k++) {
            KillerKind subKillerKind2 = mSubKillerKind;
            if (subKillerKind2 == cKillerKind_Killer) {
                newSubKiller = new Killer("\203\114\203\211\201\133" /* キラー */);
            } else if (subKillerKind2 == cKillerKind_Tail) {
                newSubKiller = new KillerTail("\203\114\203\211\201\133\203\145\203\103\203\213" /* キラーテイル */);
            } else {
                if (subKillerKind2 != cKillerKind_Magnum) {
                    subKiller = NULL;
                    goto LFA;
                }
                newSubKiller = new KillerMagnum("\203\114\203\211\201\133\203\175\203\117\203\151\203\200" /* キラーマグナム */);
            }
            subKiller = newSubKiller;
        LFA:;
            al::initCreateActorNoPlacementInfo((al::LiveActor*)subKiller, info);
            al::LiveActorGroup* subKillerGroup = mSubKillerGroup;
            subKillerGroup->registerActor((al::LiveActor*)subKiller);
        }
        for (s32 m = 0; mSubKillerGroup->mActorNum > m; m++) {
            al::LiveActor* groupSubKiller = mSubKillerGroup->mActors[m];
            field<s32>(groupSubKiller, 0x60) = (s32)this;
            ((KillerBase*)groupSubKiller)->setInitTrans(al::getTrans(this));
            ((KillerBase*)groupSubKiller)->setInitFront(al::getFront(this));
            field<s32>(groupSubKiller, 0x88) = mKillerLifeStep;
            field<f32>(groupSubKiller, 0x8C) = mKillerSpeed;
        }
    }
    if (mKillerKind == cKillerKind_Tail || mSubKillerKind == cKillerKind_Tail) rp::initItemSuperLeaf(this, info);
    rp::initItemCoin(this, info, mMaxCoinNum);
    al::trySyncStageSwitchAppear(this);
}

void KillerGeneratorNrvFirstGenerate::execute(al::NerveKeeper* a1)
{
    KillerGenerator* host = (KillerGenerator*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::LiveActor* killer = host->mKillerGroup->getDeadActor();
        if (killer) {
            s32 firstPrepareStep = host->mFirstPrepareStep;
            s32 killerPrepareStep = toInt(0.5f * (f32)firstPrepareStep);
            field<s32>(killer, 0x7C) = killerPrepareStep;
            s32 killerShakeStep = toInt(0.25f * (f32)firstPrepareStep);
            field<s32>(killer, 0x80) = killerShakeStep;
            field<s32>(killer, 0x84) = firstPrepareStep - (killerPrepareStep + killerShakeStep);
            vcall<void>(killer, 0x60);
        }
    }
    if (!al::isGreaterEqualStep(host, host->mFirstInterval)) return;
    al::setNerve(host, &sKillerGeneratorNrvGenerate);
}
