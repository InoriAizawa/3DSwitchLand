#include "MapObj/SoundEmitObj.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SlideMapPartsNrvMove.hpp"
#include "Library/Nerve/SoundEmitObjNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/SoundEmitObjFunctor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BF328;
extern s32 data_003BF32C;

void SoundEmitObj::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    s32 seId;
    s32 isLoop;
    al::initActor(this, info);
    al::ActorPoseKeeperBase* poseKeeper = mPoseKeeper;
    vcall<void>(poseKeeper, 0x40, (s32)&mBaseMtx);
    seId = -1;
    al::tryGetArg0(&seId, info);
    isLoop = -1;
    al::tryGetArg1(&isLoop, info);
    if (isLoop == 0) mIsPlayOnce = true;
    sead::Vector3f* vector3f = al::getTransPtr(this);
    sead::FormatFixedSafeString<128> seName("SoundEmitObj:%d", seId);
    al::initActorSeKeeper(this, seName, 2, vector3f, &mBaseMtx);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::initNerve(this, &sSoundEmitObjNrvWait, 0);
    s32 v16 = data_003BF32C;
    functorBase.mFunction = data_003BF328;
    functorBase.mFunctionAdjustment = v16;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5B5C;
    functorBase.mObject = this;
    if (!al::listenStageSwitchOnAppear(&((al::IUseStageSwitch&)*this), functorBase)) {
        makeActorAppeared();
        return;
    }
    makeActorDead();
}

SoundEmitObj::SoundEmitObj(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mIsPlayOnce = false;
    unk91 = 0;
}
