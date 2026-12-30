#include "MapObj/EffectObjSwitch.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/EffectObjSwitchNrvOff.hpp"
#include "Library/Nerve/EffectObjSwitchNrvOn.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/EffectObjSwitchFunctor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BD9B4;
extern s32 data_003BD9B8;

void EffectObjSwitch::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    s32 b18[2];
    al::initActor(this, info);
    al::initNerve(this, &sEffectObjSwitchNrvOff, 0);
    al::tryGetObjectName((const char**)b18, info);
    al::initActorEffectKeeper(this, info, (const char*)field<s32>(b18, 0x0));
    al::makeMtxSRT(&mBaseMtx, this);
    sead::Vector3f* vector3f = &al::getTrans(this);
    mClippingCenter.x = vector3f->x;
    mClippingCenter.y = vector3f->y;
    mClippingCenter.z = vector3f->z;
    al::setClippingInfo(this, &mClippingCenter, 700.0f);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    s32 v15 = data_003BD9B8;
    functorBase.mFunction = data_003BD9B4;
    functorBase.mFunctionAdjustment = v15;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5BFC;
    functorBase.mObject = this;
    al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase);
    makeActorAppeared();
}

EffectObjSwitch::EffectObjSwitch(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    nn::math::MTX34Copy(&mBaseMtx, &sIdentityMatrix34);
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mClippingCenter.x = sead::Vector3f::zero.x;
    mClippingCenter.y = y;
    mClippingCenter.z = z;
}

sead::Matrix34f* EffectObjSwitch::getBaseMtx()
{
    return &mBaseMtx;
}

void EffectObjSwitchNrvOff::execute(al::NerveKeeper* a1)
{

}
