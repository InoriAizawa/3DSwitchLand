#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/SwitchRotateMapPartsNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/SwitchRotateMapParts.hpp"
#include "MapObj/SwitchRotateMapPartsFunctor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

extern u8 data_003BF574[];
extern u8 data_003BF57C[];

void SwitchRotateMapParts::init(const al::ActorInitInfo& info)
{
    al::FunctorBase offFunctor;
    al::FunctorBase onFunctor;
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    sead::Quatf* quat = &al::getQuat(this);
    mInitQuat.x = quat->x;
    mInitQuat.y = quat->y;
    mInitQuat.z = quat->z;
    mInitQuat.w = quat->w;
    al::tryGetArg0(&mAxis, info);
    mRotateDegree = 90.0f;
    al::tryGetArg1(&mRotateDegree, info);
    mRotateStep = 0xA;
    al::tryGetArg2(&mRotateStep, info);
    rp::createChildSteps(info, this);
    al::initNerve(this, &sSwitchRotateMapPartsNrvWait, 0);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    copy<2>(&offFunctor.mFunction, (void*)data_003BF57C);
    field<s32>(&offFunctor, 0x0) = (s32)data_003D5D8C;
    offFunctor.mObject = this;
    copy<2>(&onFunctor.mFunction, (void*)data_003BF574);
    field<s32>(&onFunctor, 0x0) = (s32)data_003D5D8C;
    onFunctor.mObject = this;
    al::listenStageSwitchOnOffA(&((al::IUseStageSwitch&)*this), onFunctor, offFunctor);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

SwitchRotateMapParts::SwitchRotateMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 x5 = sead::Quatf::unit.x;
    f32 x6 = flt((s32)data_00430504);
    f32 x7 = data_00430508;
    f32 x8 = flt((s32)data_0043050C);
    mCurrentDegree = 0.0f;
    mInitQuat.x = x5;
    mInitQuat.y = x6;
    mInitQuat.z = x7;
    mInitQuat.w = x8;
    mAxis = 1;
    mRotateDegree = 90.0f;
    mRotateStep = 0xA;
    mRotateSpeed = 0.0f;
    mIsSwitchOn = true;
}

void SwitchRotateMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    SwitchRotateMapParts* host = (SwitchRotateMapParts*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::validateClipping(host);
}
