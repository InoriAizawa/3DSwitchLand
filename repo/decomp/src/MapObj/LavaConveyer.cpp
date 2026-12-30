#include "MapObj/LavaConveyerParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/LavaConveyerNrvStandBy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/LavaConveyer.hpp"
#include "MapObj/LavaConveyerFunctor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BE5D0;
extern s32 data_003BE5D4;

void LavaConveyer::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    al::initNerveAction(this, "StandBy", &sLavaConveyerNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    sead::Quatf* quatf = &al::getQuat(this);
    f32 x17 = quatf->x;
    f32 y = quatf->y;
    f32 z = quatf->z;
    mStartQuat.w = quatf->w;
    mStartQuat.x = x17;
    mStartQuat.y = y;
    mStartQuat.z = z;
    al::calcUpDirByQuat(&mUpDir, this);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
        al::initRailClippingInfo(&mClippingCenter, this, 100.0f, 100.0f);
    }
    al::tryGetArg0(&mMoveSpeed, info);
    al::tryGetArg1(&mLiftFrame, info);
    al::tryGetArg2(&mLiftHeight, info);
    al::tryGetArg3(&mRotateSpeed, info);
    al::tryGetArg4(&mRotateAxis, info);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    s32 v29 = data_003BE5D4;
    functorBase.mFunction = data_003BE5D0;
    functorBase.mFunctionAdjustment = v29;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5B4C;
    functorBase.mObject = this;
    if (!al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase) && al::isNerve(this, &sLavaConveyerNrvStandBy)) al::startNerveAction(this, "UpMove");
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

LavaConveyer::LavaConveyer(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStartQuat = *&sead::Quatf::unit;
    mClippingCenter = *&sead::Vector3f::zero;
    mUpDir = *&sead::Vector3f::ey;
    mMoveSpeed = 10.0f;
    mLiftFrame = 30.0f;
    mLiftHeight = 100.0f;
    mRotateAxis = 1;
    mRotateSpeed = 0.0f;
    mRotateDegree = 0.0f;
}

const char* LavaConveyerNrvStandBy::vf08()
{
    return "StandBy";
}

void LavaConveyerNrvStandBy::execute(al::NerveKeeper* a1)
{

}
