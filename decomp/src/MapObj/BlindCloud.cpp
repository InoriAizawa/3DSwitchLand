#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BlindCloud.hpp"
#include "MapObj/BlindCloudFunctor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern s32 data_003BCF9C;
extern s32 data_003BCFA0;

void BlindCloud::init(const al::ActorInitInfo& info)
{
    f32 clippingRadius;
    al::FunctorBase functorBase;
    al::initNerveAction(this, "Wait", &sBlindCloudNerveActionCollector, 0);
    al::initActorWithArchiveName(this, info, "BlindCloudCenter", NULL);
    mEdge = new al::LiveActor("BlindCloudEdge");
    al::initActorWithArchiveName(mEdge, info, "BlindCloudEdge", NULL);
    al::LiveActor* edge = mEdge;
    edge->makeActorAppeared();
    al::KeyPoseKeeper* keyPoseKeeper = al::createKeyPoseKeeper(info);
    mKeyPoseKeeper = keyPoseKeeper;
    al::calcKeyMoveClippingInfo(&mClippingTrans, &clippingRadius, keyPoseKeeper, 0.0f);
    f32 modelRadius = al::getClippingRadius(this);
    f32 wholeRadius = modelRadius + clippingRadius;
    clippingRadius = wholeRadius;
    al::setClippingInfo(this, &mClippingTrans, wholeRadius);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    s32 v22 = data_003BCFA0;
    functorBase.mFunction = data_003BCF9C;
    functorBase.mFunctionAdjustment = v22;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5A4C;
    functorBase.mObject = this;
    if (al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase)) al::startNerveAction(this, "StandBy");
    al::trySyncStageSwitchAppear(this);
}

BlindCloud::BlindCloud(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mEdge = NULL;
    mKeyPoseKeeper = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mClippingTrans.x = sead::Vector3f::zero.x;
    mClippingTrans.y = y;
    mClippingTrans.z = z;
    mMoveSpeed = 10.0f;
    mCurrentMoveTime = 0;
    mWaitTime = 0x1E;
    mMoveTime = -1;
}
