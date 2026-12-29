#include "Enemy/BombHeiTail.hpp"
#include "Enemy/BombHeiTailGenerator.hpp"
#include "Enemy/BombHeiTailGeneratorFunctor.hpp"
#include "Enemy/BombHeiTailTargetQueue.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/Ceil.hpp"
#include "Library/Nerve/BombHeiTailGeneratorNrvGenerate.hpp"
#include "Library/Nerve/BombHeiTailGeneratorNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

extern s32 data_003BA840;
extern s32 data_003BA844;
extern s32 data_003BA848;
extern s32 data_003BA84C;
extern u8 data_003D661C[];

void BombHeiTailGenerator::init(const al::ActorInitInfo& info)
{
    s32 b70[17];
    sead::Vector3f* target;
    s32 count2;
    al::initActorPoseTFSV(this);
    al::initActorSRT(this, info);
    al::initActorClipping(this, info);
    al::initGroupClipping(this, info, 64);
    al::initExecutorEnemyMovement(this, info);
    al::tryGetArg0(&mInterval, info);
    al::tryGetArg1(&mLaunchSpeed, info);
    al::tryGetArg2(&mBombLifeTime, info);
    if (al::calcLinkChildNum(info) > 0) {
        void* targetQueue = operator new(16);
        if (targetQueue) {
            field<s32>(targetQueue, 0x0) = 0;
            field<s32>(targetQueue, 0x4) = 0;
            field<s32>(targetQueue, 0x8) = 0;
            field<s32>(targetQueue, 0xC) = 0;
        }
        mTargets = (BombHeiTailTargetQueue*)targetQueue;
        s32 targetNum = al::calcLinkChildNum(info);
        if (targetNum > 0) {
            void* targetBuffer = allocFromHeap(targetNum * 0xC, NULL, 4);
            if (targetBuffer) {
                field<s32>(targetQueue, 0xC) = 0;
                field<s32>(targetQueue, 0x0) = (s32)targetBuffer;
                field<s32>(targetQueue, 0x4) = targetNum;
                field<s32>(targetQueue, 0x8) = 0;
            }
        }
        s32 i = 0;
        if (al::calcLinkChildNum(info) > 0) {
            do {
                al::tryGetChildTrans((sead::Vector3f*)((s32)b70 + 0xC), info, i);
                BombHeiTailTargetQueue* targets = mTargets;
                s32 count = targets->mCount;
                if (count < targets->mCapacity) {
                    targets->mCount = count + 1;
                    s32 capacity = targets->mCapacity;
                    sead::Vector3f* buffer = targets->mBuffer;
                    s32 ringIndex = count + targets->mFirst;
                    if (ringIndex >= capacity) ringIndex -= capacity;
                    s32 v26 = ringIndex * 3;
                    field<s32>(buffer, v26 * 4) = field<s32>(b70, 0xC);
                    s32 v27 = (s32)((u8*)buffer + v26 * 4);
                    field<s32>(v27, 0x4) = field<s32>(b70, 0x10);
                    field<s32>(v27, 0x8) = field<s32>(b70, 0x14);
                }
                i++;
            } while (al::calcLinkChildNum(info) > i);
        }
    }
    sead::Vector3f* vector3f = &al::getTrans(this);
    ((sead::Vector3f*)((s32)b70 + 0x34))->setMul(al::getGravity(this), 200.0f);
    copy<3>((void*)((s32)b70 + 4), (void*)((s32)b70 + 0x34));
    ((sead::Vector3f*)((s32)b70 + 0x34))->setAdd(*vector3f, *(sead::Vector3f*)((s32)b70 + 4));
    copy<3>((void*)((s32)b70 + 0x28), (void*)((s32)b70 + 0x34));
    ((sead::Vector3f*)((s32)b70 + 0x28))->setSub(*(sead::Vector3f*)((s32)b70 + 0x28), al::getTrans(this));
    f32 x45 = field<f32>(b70, 0x28);
    f32 x46 = field<f32>(b70, 0x2C);
    f32 x47 = field<f32>(b70, 0x30);
    f32 clippingRadius = __builtin_sqrtf(x45 * x45 + x46 * x46 + x47 * x47);
    f32 flyFrame = ceilF(clippingRadius / mLaunchSpeed);
    BombHeiTailTargetQueue* targets2 = mTargets;
    f32 lifeFrame = flyFrame + (f32)mBombLifeTime + 2.0f;
    if (targets2) {
        s32 j = 0;
        if (targets2->mCount > 0) {
            do {
                BombHeiTailTargetQueue* targets3 = mTargets;
                if ((u32)targets3->mCount <= (u32)j) {
                    target = NULL;
                } else {
                    s32 capacity2 = targets3->mCapacity;
                    sead::Vector3f* buffer2 = targets3->mBuffer;
                    s32 targetRingIndex = targets3->mFirst + j;
                    if (capacity2 <= targetRingIndex) targetRingIndex -= capacity2;
                    target = &buffer2[targetRingIndex];
                }
                s32 x53 = bits(target->x);
                s32 y = bits(target->y);
                field<s32>(b70, 0x30) = bits(target->z);
                field<s32>(b70, 0x28) = x53;
                field<s32>(b70, 0x2C) = y;
                ((sead::Vector3f*)((s32)b70 + 0x28))->setSub(*(sead::Vector3f*)((s32)b70 + 0x28), al::getTrans(this));
                f32 x58 = field<f32>(b70, 0x28);
                f32 x59 = field<f32>(b70, 0x2C);
                f32 x60 = field<f32>(b70, 0x30);
                f32 targetDistance = __builtin_sqrtf(x58 * x58 + x59 * x59 + x60 * x60);
                f32 targetFlyFrame = ceilF(targetDistance / mLaunchSpeed);
                j++;
                count2 = mTargets->mCount;
                f32 targetLifeFrame = (f32)mBombLifeTime + targetFlyFrame + 2.0f;
                if (lifeFrame < targetLifeFrame) {
                    lifeFrame = targetLifeFrame;
                    clippingRadius = targetDistance;
                }
            } while (count2 > j);
        }
    }
    al::setClippingInfo(this, al::getTransPtr(this), clippingRadius);
    s32 bombNum = toInt(ceilF(lifeFrame / (f32)mInterval));
    void* bombGroup = operator new(0x14);
    if (bombGroup) {
        new (bombGroup) al::LiveActorGroup("BombHeiTailGroup", bombNum);
        field<s32>(bombGroup, 0x0) = (s32)data_003D661C;
    }
    mBombs = (al::LiveActorGroup*)bombGroup;
    for (s32 k = 0; mBombs->mMaxActorNum > k; k++) {
        void* bomb = NULL;
        void* p6 = operator new(0x98);
        if (p6) {
            new (p6) BombHeiTail("\202\265\202\301\202\333\203\173\203\200\202\326\202\242" /* しっぽボムへい */);
            bomb = p6;
        }
        field<s32>(bomb, 0x80) = (s32)this;
        al::initCreateActorNoPlacementInfo((al::LiveActor*)bomb, info);
        al::LiveActorGroup* bombs = mBombs;
        bombs->registerActor((al::LiveActor*)bomb);
    }
    rp::initItemCountUpCoin(this, info, 3);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    s32 v51 = data_003BA840;
    s32 v52 = data_003BA844;
    field<s32>(b70, 0x1C) = (s32)this;
    field<s32>(b70, 0x18) = (s32)data_003D5D7C;
    field<s32>(b70, 0x20) = v51;
    field<s32>(b70, 0x24) = v52;
    if (!al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), *(al::FunctorBase*)((s32)b70 + 0x18))) {
        al::initNerve(this, &sBombHeiTailGeneratorNrvGenerate, 0);
    } else {
        al::initNerve(this, &sBombHeiTailGeneratorNrvWait, 0);
    }
    al::initStageSwitchB(&((al::IUseStageSwitch&)*this), info);
    s32 v60 = data_003BA848;
    s32 v61 = data_003BA84C;
    field<s32>(b70, 0x1C) = (s32)this;
    field<s32>(b70, 0x18) = (s32)data_003D5D7C;
    field<s32>(b70, 0x20) = v60;
    field<s32>(b70, 0x24) = v61;
    al::listenStageSwitchOnB(&((al::IUseStageSwitch&)*this), *(al::FunctorBase*)((s32)b70 + 0x18));
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

BombHeiTailGenerator::BombHeiTailGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mInterval = 0x64;
    mLaunchSpeed = 10.0f;
    mTargets = NULL;
    mBombLifeTime = 0x3C;
    mTargetIndex = 0;
    mCoinNum = 0;
}

void BombHeiTailGeneratorNrvWait::execute(al::NerveKeeper* a1)
{

}
