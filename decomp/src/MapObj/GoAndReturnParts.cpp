#include "MapObj/GoAndReturnPartsParts.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/GoAndReturnParts.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BDD64;
extern s32 data_003BDD68;

void GoAndReturnParts::init(const al::ActorInitInfo& info)
{
    s32 clippingRadius[2];
    al::FunctorBase startFunctor;
    al::initNerveAction(this, "Go", &sGoAndReturnPartsNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initActor(this, info);
    al::KeyPoseKeeper* keyPoseKeeper = al::createKeyPoseKeeper(info);
    mKeyPoseKeeper = keyPoseKeeper;
    al::calcKeyMoveClippingInfo(&mClippingTrans, (f32*)clippingRadius, keyPoseKeeper, 0.0f);
    f32 actorRadius = al::getClippingRadius(this);
    f32 radius = actorRadius + field<f32>(clippingRadius, 0x0);
    field<f32>(clippingRadius, 0x0) = radius;
    al::setClippingInfo(this, &mClippingTrans, radius);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    s32 v16 = data_003BDD68;
    startFunctor.mFunction = data_003BDD64;
    startFunctor.mFunctionAdjustment = v16;
    field<s32>(&startFunctor, 0x0) = (s32)data_003D5C6C;
    startFunctor.mObject = this;
    if (al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), startFunctor)) al::startNerveAction(this, "StandBy");
    makeActorAppeared();
}

GoAndReturnParts::GoAndReturnParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mKeyPoseKeeper = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mClippingTrans.x = sead::Vector3f::zero.x;
    mClippingTrans.y = y;
    mClippingTrans.z = z;
    mSpeed = 10.0f;
    mMoveTime = -1;
    mWaitTime = 0x1E;
}
