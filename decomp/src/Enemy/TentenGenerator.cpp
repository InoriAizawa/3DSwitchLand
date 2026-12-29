#include "Enemy/TentenGeneratorParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/Tenten.hpp"
#include "Enemy/TentenGenerator.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionStrikeSphere.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TentenGeneratorNrvStandBy.hpp"
#include "Library/Nerve/TentenGeneratorNrvWalk.hpp"
#include "Library/Nerve/TentenNrvTurn.hpp"
#include "Library/Nerve/TentenNrvWalk.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "Types.hpp"

extern u8 data_003D66AC[];

void TentenGenerator::init(const al::ActorInitInfo& info)
{
    const char* objectName;
    sead::Vector3f railPos;
    void* tenten_;
    al::initActorPoseTFSV(this);
    al::initActorSRT(this, info);
    al::initActorClipping(this, info);
    al::initGroupClipping(this, info, 64);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    if (!al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) {
        al::initNerve(this, &sTentenGeneratorNrvWalk, 0);
    } else {
        al::initNerve(this, &sTentenGeneratorNrvStandBy, 0);
    }
    al::initExecutorEnemyMovement(this, info);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
    }
    al::tryGetArg0(&mTentenNum, info);
    al::tryGetArg1(&mDistance, info);
    al::tryGetArg2(&mSpeed, info);
    al::tryGetArg3(&mColorOffset, info);
    al::tryGetArg4(&mOneUpType, info);
    al::initRailClippingInfo(&mClippingCenter, this, 100.0f, 100.0f);
    void* group = operator new(0x14);
    if (group) {
        new (group) al::LiveActorGroup("TentenGroup", mTentenNum);
        field<s32>(group, 0x0) = (s32)data_003D66AC;
    }
    mTentenGroup = (al::LiveActorGroup*)group;
    al::tryGetObjectName(&objectName, info);
    for (s32 i = 0; mTentenNum > i; i++) {
        if (!al::isEqualString(objectName, "TentenGenerator")) {
            if (al::isEqualString(objectName, "TentenWingGenerator")) {
                tenten_ = new Tenten("TentenWing");
            }
        } else {
            tenten_ = new Tenten("Tenten");
        }
        s32 oneUpType = mOneUpType;
        if (oneUpType == 2 || (oneUpType == 1 && (i & (s32)0x80000001) == 1)) ((Tenten*)tenten_)->initOneUp(info);
        vcall<void>(tenten_, 0x4, (s32)&info);
        al::LiveActorGroup* tentenGroup = mTentenGroup;
        tentenGroup->registerActor((al::LiveActor*)tenten_);
        al::startMclAnim((al::LiveActor*)tenten_, "Color");
        s32 colorIndex = mColorOffset + i;
        s32 v52 = (s32)(((s64)0x66666667 * colorIndex) >> 32);
        s32 v53 = -((v52 >> 1) - (v52 >> 0x1F));
        al::setMclAnimFrame((al::LiveActor*)tenten_, (f32)(colorIndex + v53 * 5));
        al::setMclAnimFrameRate((al::LiveActor*)tenten_, 0.0f);
        ((Tenten*)tenten_)->setSpeed(mSpeed);
        al::calcRailPosAtCoord(&railPos, (al::LiveActor*)tenten_, (f32)(mTentenNum - i - 1) * mDistance);
        al::moveToNearestRail((al::LiveActor*)tenten_, railPos);
        al::resetPosition((al::LiveActor*)tenten_);
    }
    makeActorAppeared();
}

void TentenGeneratorNrvWalk::execute(al::NerveKeeper* a1)
{
    TentenGenerator* host = (TentenGenerator*)a1->mHost;
    if (al::isFirstStep(host)) {
        for (s32 i = 0; host->mTentenGroup->mActorNum > i; i++) {
            al::LiveActor* tenten = host->mTentenGroup->mActors[i];
            if (!isTentenDefeated(tenten)) ((Tenten*)tenten)->startWalk();
        }
    }
    s32 isTurn = 0;
    s32 walkIndex = isTurn;
    if (host->mTentenGroup->mActorNum > 0) {
        for (;;) {
            al::LiveActor* walkingTenten = host->mTentenGroup->mActors[walkIndex];
            if (!isTentenDefeated(walkingTenten) && ((Tenten*)walkingTenten)->isWalkEnd()) break;
            walkIndex++;
            if (host->mTentenGroup->mActorNum <= walkIndex) goto L33;
        }
        isTurn = 1;
    }
L33:;
    for (s32 j = 0; host->mTentenGroup->mActorNum > j; j++) {
        if (!isTentenDefeated(host->mTentenGroup->mActors[j])) goto L48;
    }
    host->kill();
L48:;
    if (isTurn != 0) {
        for (s32 k = 0; host->mTentenGroup->mActorNum > k; k++) {
            al::LiveActor* turningTenten = host->mTentenGroup->mActors[k];
            if (!isTentenDefeated(turningTenten)) ((Tenten*)turningTenten)->startTurn();
        }
    }
}

TentenGenerator::TentenGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mTentenNum = 5;
    mDistance = 150.0f;
    mSpeed = 6.0f;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mColorOffset = 0;
    mOneUpType = 0;
    mClippingCenter.x = x5;
    mClippingCenter.y = y;
    mClippingCenter.z = z;
}

bool al::tryGetArg2(f32* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgF32(arg, *info.mPlacementInfo, "Arg2");
}

bool al::tryGetArg0(s32* arg, const al::ActorInitInfo& info)
{
    s32 b18;
    s32 v3;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (placementInfo->isValid() && placementInfo->tryGetIntByKey(&b18, "Arg0")) {
        s32 v2 = b18;
        if (v2 != -1) {
            v3 = 1;
            *arg = v2;
            return v3;
        }
    }
    v3 = 0;
    return v3;
}

void TentenGenerator::startClipped()
{
    for (s32 i = 0; mTentenGroup->mActorNum > i; i++) {
        al::LiveActor* actors = mTentenGroup->mActors[i];
        if (!isTentenDefeated(actors)) actors->startClipped();
    }
    al::LiveActor::startClipped();
}

void TentenGenerator::endClipped()
{
    for (s32 i = 0; mTentenGroup->mActorNum > i; i++) {
        al::LiveActor* actors = mTentenGroup->mActors[i];
        if (!isTentenDefeated(actors)) actors->endClipped();
    }
    al::LiveActor::endClipped();
}

bool Tenten::isWalkEnd()
{
    s32 v3;
    if (al::isRailReachedEdge(this) && al::isNerve(this, &sTentenNrvWalk)) {
        v3 = 1;
    } else {
        v3 = 0;
    }
    return v3;
}

void Tenten::initOneUp(const al::ActorInitInfo& info)
{
    rp::initItemOneUp(this, info, 1);
    mIsOneUp = true;
}

void Tenten::startTurn()
{
    al::setNerve(this, &sTentenNrvTurn);
}

void Tenten::startWalk()
{
    al::setNerve(this, &sTentenNrvWalk);
}

void Tenten::setSpeed(const f32& speed)
{
    mSpeed = speed;
}

void TentenGeneratorNrvStandBy::execute(al::NerveKeeper* a1)
{
    TentenGenerator* host = (TentenGenerator*)a1->mHost;
    if (!al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) return;
    al::setNerve(host, &sTentenGeneratorNrvWalk);
}
