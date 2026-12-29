#include "MapObj/SlideMapParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/SlideMapPartsFunctor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

extern s32 data_003BF2C0;
extern s32 data_003BF2C4;

void SlideMapParts::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    al::initNerveAction(this, "Wait", &sSlideMapPartsNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    sead::Vector3f* vector3f = &al::getTrans(this);
    mStartTrans.x = vector3f->x;
    mStartTrans.y = vector3f->y;
    mStartTrans.z = vector3f->z;
    al::tryGetArg0(&mMoveAxis, info);
    mMoveDistance = 100.0f;
    al::tryGetArg1(&mMoveDistance, info);
    mSpeed = 10.0f;
    al::tryGetArg2(&mSpeed, info);
    mWaitTime = 0x1E;
    al::tryGetArg3(&mWaitTime, info);
    s32 waitTime = mWaitTime;
    if (waitTime <= 0) waitTime = 0;
    mWaitTime = waitTime;
    unk7C.unk0 = -1;
    al::tryGetArg4(&unk7C.unk0, info);
    mDelayTime = 0;
    al::tryGetArg5(&mDelayTime, info);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    s32 v23 = data_003BF2C4;
    functorBase.mFunction = data_003BF2C0;
    functorBase.mFunctionAdjustment = v23;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5B8C;
    functorBase.mObject = this;
    if (!al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase)) {
        if (mDelayTime > 0) al::startNerveAction(this, "Delay");
    } else {
        al::startNerveAction(this, "StandBy");
    }
    al::trySyncStageSwitchAppear(this);
}

SlideMapParts::SlideMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mStartTrans.x = sead::Vector3f::zero.x;
    mStartTrans.y = y;
    mStartTrans.z = z;
    mMoveAxis = 1;
    mMoveDistance = 100.0f;
    mSpeed = 10.0f;
    mDelayTime = 0;
    mWaitTime = 0x1E;
    unk7C.unk0 = -1;
    unk84 = 1;
}
