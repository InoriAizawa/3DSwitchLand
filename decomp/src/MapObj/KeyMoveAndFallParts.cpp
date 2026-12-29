#include "MapObj/KeyMoveAndFallPartsParts.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/KeyMoveAndFallParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BE18C;
extern s32 data_003BE190;

void KeyMoveAndFallParts::init(const al::ActorInitInfo& info)
{
    s32 clippingRadius[2];
    al::FunctorBase functorBase;
    al::initNerveAction(this, "Wait", &sKeyMoveAndFallPartsNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initActor(this, info);
    al::KeyPoseKeeper* keyPoseKeeper = al::createKeyPoseKeeper(info);
    mKeyPoseKeeper = keyPoseKeeper;
    al::calcKeyMoveClippingInfo(&mClippingTrans, (f32*)clippingRadius, keyPoseKeeper, 0.0f);
    f32 x21 = al::getClippingRadius(this);
    f32 radius = x21 + field<f32>(clippingRadius, 0x0);
    field<f32>(clippingRadius, 0x0) = radius;
    al::setClippingInfo(this, &mClippingTrans, radius);
    al::tryGetArg7(&mIsDisappearAtEnd, info);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    s32 functorAdjust = data_003BE190;
    functorBase.mFunction = data_003BE18C;
    functorBase.mFunctionAdjustment = functorAdjust;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5D3C;
    functorBase.mObject = this;
    if (al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase)) al::startNerveAction(this, "StandBy");
    al::trySyncStageSwitchAppear(this);
}

KeyMoveAndFallParts::KeyMoveAndFallParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mKeyPoseKeeper = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mClippingTrans.x = sead::Vector3f::zero.x;
    mClippingTrans.y = y;
    mClippingTrans.z = z;
    mMoveSpeed = 10.0f;
    mMoveStep = 0;
    mWaitTime = 0x1E;
    mMoveTime = -1;
    mFallAccel = 500.0f;
    mFallStep = 0;
    mIsDisappearAtEnd = false;
}
