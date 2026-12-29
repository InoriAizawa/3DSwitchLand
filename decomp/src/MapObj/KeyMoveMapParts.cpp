#include "MapObj/KeyMoveMapPartsParts.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Area/SwitchKeepOnAreaGroup.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/KeyMoveMapParts.hpp"
#include "MapObj/KeyMoveMapPartsFunctor.hpp"
#include "MapObj/SwitchOnAreaGroup.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "Types.hpp"

extern s32 data_003BE2BC;
extern s32 data_003BE2C0;

void KeyMoveMapParts::init(const al::ActorInitInfo& info)
{
    f32 keyMoveRadius;
    s32 b24[1];
    al::FunctorBase startFunctor;
    al::initNerveAction(this, "Wait", &sKeyMoveMapPartsNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    mIsUseReaction = rp::isExistShapeModelNo(info) ^ 1;
    al::KeyPoseKeeper* keyPoseKeeper = al::createKeyPoseKeeper(info);
    mKeyPoseKeeper = keyPoseKeeper;
    al::calcKeyMoveClippingInfo(&mClippingCenter, &keyMoveRadius, keyPoseKeeper, 0.0f);
    f32 clippingRadius = al::getClippingRadius(this);
    f32 x22 = clippingRadius + keyMoveRadius;
    keyMoveRadius = x22;
    al::setClippingInfo(this, &mClippingCenter, x22);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    s32 v19 = data_003BE2C0;
    startFunctor.mFunction = data_003BE2BC;
    startFunctor.mFunctionAdjustment = v19;
    field<s32>(&startFunctor, 0x0) = (s32)data_003D5C2C;
    startFunctor.mObject = this;
    if (al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), startFunctor)) al::startNerveAction(this, "StandBy");
    mSwitchKeepOnAreaGroup = al::createSwitchKeepOnAreaGroup(this, info);
    mSwitchOnAreaGroup = al::createSwitchOnAreaGroup(this, info);
    al::tryGetArg6(&mIsInvalidateClipping, info);
    if (al::isExistShadow(this)) {
        field<u8>(b24, 0x0) = 0;
        al::tryGetArg7((bool*)b24, info);
        if (field<u8>(b24, 0x0) == 0) al::hideShadow(this);
    }
    al::trySyncStageSwitchAppear(this);
}

void KeyMoveMapParts::control()
{
    if (mSwitchKeepOnAreaGroup) {
        sead::Vector3f* vector3f = &al::getTrans(this);
        mSwitchKeepOnAreaGroup->update(*vector3f);
    }
    if (!mSwitchOnAreaGroup) return;
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    mSwitchOnAreaGroup->update(*vector3f2);
}

KeyMoveMapParts::KeyMoveMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mKeyPoseKeeper = NULL;
    mSwitchKeepOnAreaGroup = NULL;
    mSwitchOnAreaGroup = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mClippingCenter.x = sead::Vector3f::zero.x;
    mClippingCenter.y = y;
    mClippingCenter.z = z;
    mMoveSpeed = 10.0f;
    mMoveStep = 0;
    mMoveTime = -1;
    mWaitTime = 0x1E;
    mIsUseReaction = false;
    mIsInvalidateClipping = false;
}

bool rp::isExistShapeModelNo(const al::ActorInitInfo& info)
{
    s32 b18;
    s32 shapeModelNo = -1;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (placementInfo->isValid() && placementInfo->tryGetIntByKey(&b18, "ShapeModelNo")) {
        s32 v3 = b18;
        if (v3 != -1) shapeModelNo = v3;
    }
    return (shapeModelNo >> 0x1F) + 1;
}
