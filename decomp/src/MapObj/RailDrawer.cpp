#include "MapObj/RailDrawer.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/CameraLookDir.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/InitActorWithPlacementInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nerve/RailDrawerNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Rail/RailPoint.hpp"
#include "MapObj/RailLine.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern u8 data_003D66DC[];

void RailDrawer::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    RailLine* p5;
    al::initExecutorMapObjMovement(this, info);
    if (!al::isExistRail(info)) {
        kill();
        return;
    }
    initRailKeeper(info);
    mRailLineNum = al::getRailSectionNum(this);
    void* p = operator new(0x14);
    if (p) {
        new (p) al::LiveActorGroup("RailLineGroup", mRailLineNum);
        field<s32>(p, 0x0) = (s32)data_003D66DC;
    }
    void* p3 = p;
    mRailLineGroup = (al::LiveActorGroup*)p;
    s32 i = 0;
    if (field<s32>(p, 0x8) > 0) {
        do {
            p5 = new RailLine("RailLine");
            al::initCreateActorWithPlacementInfo((al::LiveActor*)p5, info);
            vcall<void>(p3, 0x0, (s32)p5);
            i++;
        } while (field<s32>(p3, 0x8) > i);
    }
    for (s32 j = 0; mRailLineGroup->mActorNum > j; j++) {
        al::LiveActor* actors = mRailLineGroup->mActors[j];
        al::calcRailPointPos(&vector2, this, j);
        al::calcRailPointPos(&vector, this, (j + 1) % al::getRailPointNum(this));
        ((RailLine*)actors)->setLine(vector2, vector);
    }
    al::initNerve(this, &sRailDrawerNrvWait, 0);
    makeActorAppeared();
}

RailDrawer::RailDrawer(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mRailLineGroup = NULL;
    mRailLineNum = 0;
    unk68 = 100.0f;
}

s32 al::getRailSectionNum(al::LiveActor* actor)
{
    return actor->mRailKeeper->mRail->mSectionNum;
}

void RailLine::setLine(const sead::Vector3f& start, const sead::Vector3f& end)
{
    s32 b54[14];
    s32 y;
    al::setTrans(this, start);
    copy<3>((void*)((s32)b54 + 0x28), &end);
    ((sead::Vector3f*)((s32)b54 + 0x28))->setSub(*(sead::Vector3f*)((s32)b54 + 0x28), start);
    f32 x5 = field<f32>(b54, 0x28);
    f32 x6 = field<f32>(b54, 0x2C);
    f32 x7 = field<f32>(b54, 0x30);
    f32 length = __builtin_sqrtf(x5 * x5 + x6 * x6 + x7 * x7);
    mTopTrans.x = length + -40.0f;
    if (!al::normalizeOrZero((sead::Vector3f*)((s32)b54 + 0x28))) {
        sead::Vector3f* vector3f = &al::getGravity(this);
        s32 x17 = bits(vector3f->x);
        y = bits(vector3f->y);
        field<s32>(b54, 0x14) = bits(vector3f->z);
        field<s32>(b54, 0xC) = x17;
        field<s32>(b54, 0x10) = y;
        if (al::isParallelDirection(*(sead::Vector3f*)((s32)b54 + 0x28), *(sead::Vector3f*)((s32)b54 + 0xC), 0.01f)) al::calcCameraLookDir((sead::Vector3f*)((s32)b54 + 0xC));
        al::makeQuatFrontUp(al::getQuatPtr(this), *(sead::Vector3f*)((s32)b54 + 0x28), *(sead::Vector3f*)((s32)b54 + 0xC));
        ((sead::Vector3f*)((s32)b54 + 0x1C))->setAdd(start, end);
        copy<3>(b54, (void*)((s32)b54 + 0x1C));
        ((sead::Vector3f*)((s32)b54 + 0x1C))->setDiv(*(sead::Vector3f*)b54, 2.0f);
        copy<3>(&mClippingCenter, (void*)((s32)b54 + 0x1C));
        al::setClippingInfo(this, &mClippingCenter, length * 0.5f);
    }
    mStartPos.x = start.x;
    mStartPos.y = start.y;
    mStartPos.z = start.z;
    mEndPos.x = end.x;
    mEndPos.y = end.y;
    mEndPos.z = end.z;
}

void RailDrawerNrvWait::execute(al::NerveKeeper* a1)
{

}
