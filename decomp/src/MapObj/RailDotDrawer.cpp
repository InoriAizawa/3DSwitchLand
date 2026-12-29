#include "MapObj/RailDotDrawer.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/RailDotDrawerNrvWait.hpp"
#include "Library/Nerve/RailMoveMapPartsNrvMove.hpp"
#include "Library/Nerve/RailMoveMapPartsNrvStandBy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/RailDotEndTypes.hpp"
#include "MapObj/RailDotTypes.hpp"
#include "MapObj/RailMoveMapParts.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern u8 data_003D6634[];

void RailDotDrawer::init(const al::ActorInitInfo& info)
{
    sead::Vector3f offset;
    sead::Vector3f railStartTrans;
    sead::Vector3f actorTrans;
    sead::Vector3f trans;
    void* p4;
    void* newDot;
    al::tryGetArg0(&mDotInterval, info);
    initRailKeeper(info);
    actorTrans = *&sead::Vector3f::zero;
    al::tryGetTrans(&actorTrans, info);
    railStartTrans = *&sead::Vector3f::zero;
    al::calcRailPosAtCoord(&railStartTrans, this, 0.0f);
    trans.setSub(actorTrans, railStartTrans);
    offset = trans;
    f32 railLength = al::getRailTotalLength(this);
    mDotNum = toInt(railLength / mDotInterval);
    if (!al::isClosedRail(this)) mDotNum++;
    f32 x15 = al::getRailTotalLength(this);
    bool v13 = al::isNearZero(x15 - (f32)mDotNum * mDotInterval, 0.001f);
    s32 dotNum = mDotNum;
    if (!v13) {
        dotNum++;
        mDotNum = dotNum;
    }
    if (dotNum == 0) mDotNum = 1;
    void* newGroup = operator new(0x14);
    if (newGroup) {
        new (newGroup) al::LiveActorGroup("RailDotGroup", mDotNum);
        field<s32>(newGroup, 0x0) = (s32)data_003D6634;
    }
    mDotGroup = (al::LiveActorGroup*)newGroup;
    for (s32 i = 0; mDotGroup->mMaxActorNum > i; i++) {
        if (al::isClosedRail(this) || (i != 0 && mDotGroup->mMaxActorNum - 1 != i)) {
            void* dot = operator new(0x60);
            if (dot) {
                new (&trans) sead::SafeString("RailDot");
                new (dot) RailDot("RailDot");
                p4 = dot;
                goto L6C;
            }
        } else {
            void* dotEnd = operator new(0x60);
            if (dotEnd) {
                new (&trans) sead::SafeString("RailDotEnd");
                new (dotEnd) RailDotEnd("RailDotEnd");
                p4 = dotEnd;
                goto L6C;
            }
        }
        newDot = NULL;
        goto L6F;
    L6C:;
        newDot = p4;
    L6F:;
        vcall<void>(newDot, 0x4, (s32)&info);
        al::LiveActorGroup* dotGroup = mDotGroup;
        dotGroup->registerActor((al::LiveActor*)newDot);
    }
    for (s32 j = 0; mDotGroup->mActorNum > j; j++) {
        f32 coord = mDotInterval * (f32)j;
        if (al::getRailTotalLength(this) < coord) coord = al::getRailTotalLength(this);
        al::calcRailPosAtCoord(&trans, this, coord);
        trans.setAdd(trans, offset);
        al::setTrans(mDotGroup->mActors[j], trans);
    }
    al::initNerve(this, &sRailDotDrawerNrvWait, 0);
    makeActorDead();
}

RailDotDrawer::RailDotDrawer(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mDotGroup = NULL;
    mDotNum = 0;
    mDotInterval = 400.0f;
    unk6C = 0;
}

void RailMoveMapParts::stopByStageSwitch()
{
    if (!al::isNerve(this, &sRailMoveMapPartsNrvMove)) return;
    al::startNerveAction(this, "StandBy");
}

void RailMoveMapParts::startByStageSwitch()
{
    if (!al::isNerve(this, &sRailMoveMapPartsNrvStandBy)) return;
    al::startNerveAction(this, "MoveSign");
}

void RailDotDrawerNrvWait::execute(al::NerveKeeper* a1)
{

}
