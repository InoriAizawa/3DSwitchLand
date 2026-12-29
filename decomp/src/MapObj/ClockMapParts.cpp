#include "MapObj/ClockMapParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BD3E8;
extern s32 data_003BD3EC;

void ClockMapParts::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    al::initNerveAction(this, "Rotate", &sClockMapPartsNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    sead::Quatf* quat = &al::getQuat(this);
    f32 x17 = quat->x;
    f32 y = quat->y;
    f32 z = quat->z;
    mStartQuat.w = quat->w;
    mStartQuat.x = x17;
    mStartQuat.y = y;
    mStartQuat.z = z;
    mClockAngleDegree = 90.0f;
    al::tryGetArg0(&mClockAngleDegree, info);
    mWaitTime = 0x1E;
    al::tryGetArg1(&mWaitTime, info);
    mRotateTime = 0x1E;
    al::tryGetArg2(&mRotateTime, info);
    mRotateAxis = 0;
    al::tryGetArg3(&mRotateAxis, info);
    rp::createChildSteps(info, this);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    s32 v22 = data_003BD3EC;
    functorBase.mFunction = data_003BD3E8;
    functorBase.mFunctionAdjustment = v22;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5B7C;
    functorBase.mObject = this;
    if (al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase)) al::startNerveAction(this, "StandBy");
    al::trySyncStageSwitchAppear(this);
}

ClockMapParts::ClockMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mStartQuat.x = sead::Quatf::unit.x;
    mStartQuat.y = x5;
    mStartQuat.z = x6;
    mStartQuat.w = x7;
    mRotateAxis = 0;
    mClockAngleDegree = 0.0f;
    mWaitTime = 0x1E;
    mRotateCount = 0;
    mRotateTime = 0x1E;
}
