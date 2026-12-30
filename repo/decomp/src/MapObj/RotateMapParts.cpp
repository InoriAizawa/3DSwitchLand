#include "MapObj/RotateMapParts.hpp"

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
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/RotateMapPartsFunctor.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

extern s32 data_003BF264;
extern s32 data_003BF268;

void RotateMapParts::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    al::initNerveAction(this, "Rotate", &sRotateMapPartsNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    mRotateAxis = 1;
    al::tryGetArg0(&mRotateAxis, info);
    mRotateSpeed = 0x64;
    al::tryGetArg1(&mRotateSpeed, info);
    rp::createChildSteps(info, this);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    s32 v17 = data_003BF268;
    functorBase.mFunction = data_003BF264;
    functorBase.mFunctionAdjustment = v17;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5BDC;
    functorBase.mObject = this;
    if (al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase)) al::startNerveAction(this, "StandBy");
    al::trySyncStageSwitchAppear(this);
}

RotateMapParts::RotateMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mRotateSpeed = 0x64;
    mRotateAxis = 1;
}
