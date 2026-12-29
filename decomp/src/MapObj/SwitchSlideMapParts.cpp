#include "MapObj/SwitchSlideMapParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Area/SwitchKeepOnAreaGroup.hpp"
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
#include "MapObj/PatanBoardParts.hpp"
#include "MapObj/SwitchOnAreaGroup.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BF5A4;
extern s32 data_003BF5A8;
extern s32 data_003BF5AC;
extern s32 data_003BF5B0;
extern s32 data_003BF5B4;
extern s32 data_003BF5B8;

void SwitchSlideMapParts::init(const al::ActorInitInfo& info)
{
    al::FunctorBase resetFunctor;
    al::FunctorBase offFunctor;
    al::FunctorBase onFunctor;
    al::initNerveAction(this, "Wait", &sSwitchSlideMapPartsNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    sead::Vector3f* trans = &al::getTrans(this);
    mStartTrans.x = trans->x;
    mStartTrans.y = trans->y;
    mStartTrans.z = trans->z;
    al::tryGetArg0(&mMoveAxis, info);
    mMoveDistance = 200.0f;
    al::tryGetArg1(&mMoveDistance, info);
    mMoveTimeOn = 0xA;
    al::tryGetArg2(&mMoveTimeOn, info);
    mMoveTimeOff = mMoveTimeOn;
    al::tryGetArg3(&mMoveTimeOff, info);
    mSwitchKeepOnAreaGroup = al::createSwitchKeepOnAreaGroup(this, info);
    mSwitchOnAreaGroup = al::createSwitchOnAreaGroup(this, info);
    rp::createChildSteps(info, this);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchB(&((al::IUseStageSwitch&)*this), info);
    s32 v23 = data_003BF5AC;
    s32 v24 = data_003BF5B0;
    offFunctor.mObject = this;
    field<s32>(&offFunctor, 0x0) = (s32)data_003D5D5C;
    offFunctor.mFunction = v23;
    offFunctor.mFunctionAdjustment = v24;
    s32 v25 = data_003BF5A4;
    s32 v26 = data_003BF5A8;
    onFunctor.mObject = this;
    field<s32>(&onFunctor, 0x0) = (s32)data_003D5D5C;
    onFunctor.mFunction = v25;
    onFunctor.mFunctionAdjustment = v26;
    al::listenStageSwitchOnOffA(&((al::IUseStageSwitch&)*this), onFunctor, offFunctor);
    s32 v29 = data_003BF5B4;
    s32 v30 = data_003BF5B8;
    resetFunctor.mObject = this;
    field<s32>(&resetFunctor, 0x0) = (s32)data_003D5D5C;
    resetFunctor.mFunction = v29;
    resetFunctor.mFunctionAdjustment = v30;
    al::listenStageSwitchOnB(&((al::IUseStageSwitch&)*this), resetFunctor);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

void SwitchSlideMapParts::control()
{
    if (mSwitchKeepOnAreaGroup) {
        sead::Vector3f* keepAreaTrans = &al::getTrans(this);
        mSwitchKeepOnAreaGroup->update(*keepAreaTrans);
    }
    if (!mSwitchOnAreaGroup) return;
    sead::Vector3f* trans = &al::getTrans(this);
    mSwitchOnAreaGroup->update(*trans);
}

SwitchSlideMapParts::SwitchSlideMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mSwitchKeepOnAreaGroup = NULL;
    mSwitchOnAreaGroup = NULL;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mMoveOffset = 0.0f;
    mStartTrans.x = x5;
    mStartTrans.y = y;
    mStartTrans.z = z;
    mMoveAxis = 1;
    mMoveDistance = 200.0f;
    mMoveTimeOn = 0xA;
    mMoveTimeOff = 0xA;
    mMoveSpeed = 0.0f;
    mIsSwitchOn = true;
}
