#include "Library/Area/AreaObj.hpp"

#include "Demo/StartEventFirstStage.hpp"
#include "Library/Area/AreaShapeCubeTypes.hpp"
#include "Library/Area/AreaShapeCylinder.hpp"
#include "Library/Area/AreaShapeSphere.hpp"
#include "Library/Area/AreaShapeTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Model/AnimEnd.hpp"
#include "Library/Nn/GxLowRequest.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementMatrixTR.hpp"
#include "Library/Placement/ShapeModelNo.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchDirector.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchInitKill.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Library/Stage/StageSwitchListener.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern s32 data_003A8F58;
extern s32 data_003A8F5C;
extern s32 data_003A8F60;
extern s32 data_003A8F64;

const char* al::getStageSwitchName(StageSwitchKind kind)
{
    switch (kind) {
    case cStageSwitchKind_Appear:
        return "SwitchAppear";
    case cStageSwitchKind_Kill:
        return "SwitchKill";
    case cStageSwitchKind_DeadOn:
        return "SwitchDeadOn";
    case cStageSwitchKind_A:
        return "SwitchA";
    case cStageSwitchKind_B:
        return "SwitchB";
    default:
        return "";
    }
}

// mode: 1 the switch is only read, 2 it is also set; of two requests the higher one counts.
bool al::StageSwitchAccesser::initWithPlacementInfo(StageSwitchKind kind, const al::ByamlIter& placementInfo, s32 mode)
{
    s32 newMode = mode;
    const char* switchName = al::getStageSwitchName(kind);
    s32 mode2 = mMode;
    const char* key = switchName;
    if (mode2 > newMode) newMode = mode2;
    mSwitchId = -1;
    mMode = newMode;
    ((al::ByamlIter&)placementInfo).tryGetIntByKey(&mSwitchId, key);
    return (mSwitchId >> 0x1F) + 1;
}

void al::initStageSwitchB(al::IUseStageSwitch* user, const al::ByamlIter& placementInfo)
{
    if (!user->getStageSwitchKeeper()) user->initStageSwitchKeeper();
    user->getStageSwitchKeeper()->initForWrite(cStageSwitchKind_B, placementInfo);
}

void al::initStageSwitchAppear(al::IUseStageSwitch* user, const al::ByamlIter& placementInfo)
{
    if (!user->getStageSwitchKeeper()) user->initStageSwitchKeeper();
    user->getStageSwitchKeeper()->initForRead(cStageSwitchKind_Appear, placementInfo);
}

void al::AreaObj::invalidate()
{
    mIsValid = false;
}

void al::AreaObj::initStageSwitchKeeper()
{
    mStageSwitchKeeper = new al::StageSwitchKeeper();
}

void al::AreaObj::validate()
{
    mIsValid = true;
}

void al::initStageSwitchA(al::IUseStageSwitch* user, const al::ByamlIter& placementInfo)
{
    if (!user->getStageSwitchKeeper()) user->initStageSwitchKeeper();
    user->getStageSwitchKeeper()->initForWrite(cStageSwitchKind_A, placementInfo);
}

void al::StageSwitchKeeper::initForWrite(StageSwitchKind kind, const al::ByamlIter& placementInfo)
{
    mAccessers[kind].initWithPlacementInfo(kind, placementInfo, 2);
}

void al::initStageSwitchKill(al::IUseStageSwitch* user, const al::ByamlIter& placementInfo)
{
    if (!user->getStageSwitchKeeper()) user->initStageSwitchKeeper();
    user->getStageSwitchKeeper()->initForRead(cStageSwitchKind_Kill, placementInfo);
}

bool al::StageSwitchKeeper::initForRead(StageSwitchKind kind, const al::ByamlIter& placementInfo)
{
    return mAccessers[kind].initWithPlacementInfo(kind, placementInfo, 1);
}

al::AreaObj::AreaObj(const char* name)
{
    mAreaShape = NULL;
    mStageSwitchKeeper = NULL;
    mName = name;
    nn::math::MTX34Copy(&mBaseMtx, &sIdentityMatrix34);
    mPriority = -1;
    mPlacementInfo = NULL;
    mIsValid = true;
}

bool al::ByamlIter::tryGetIntByKey(s32* out, const char* key)
{
    al::ByamlData byamlData;
    bool byamlDataByKey = getByamlDataByKey(&byamlData, key);
    if (byamlDataByKey) {
        if (byamlData.mType == 0xD1) {
            byamlDataByKey = true;
            *out = byamlData.mValue;
        } else {
            byamlDataByKey = false;
        }
    }
    return byamlDataByKey;
}

void al::AreaObj::init(const al::ByamlIter& placementInfo)
{
    al::FunctorBase functorBase3;
    al::FunctorBase functorBase2;
    s32 shapeTypeInfo;
    al::FunctorBase functorBase;
    sead::Vector3f scale;
    void* areaShape;
    s32 cubeType;
    al::tryGetMatrixTR(&mBaseMtx, placementInfo);
    shapeTypeInfo = -1;
    al::tryGetShapeModelNo(&shapeTypeInfo, placementInfo);
    s32 shapeType = shapeTypeInfo;
    if (shapeType == 1) {
        areaShape = operator new(0x18);
        if (!areaShape) goto L18;
        cubeType = 0;
    } else {
        if (shapeType == 2) {
            areaShape = operator new(0x14);
            if (!areaShape) goto L18;
            new (areaShape) al::AreaShapeSphere();
            goto L18;
        }
        if (shapeType == 3) {
            areaShape = operator new(0x14);
            if (!areaShape) goto L18;
            new (areaShape) al::AreaShapeCylinder();
            goto L18;
        }
        areaShape = operator new(0x18);
        if (!areaShape) goto L18;
        cubeType = 1;
    }
    new (areaShape) al::AreaShapeCube(cubeType);
L18:;
    mAreaShape = (al::AreaShape*)areaShape;
    field<s32>(areaShape, 0x4) = (s32)&mBaseMtx;
    mPlacementInfo = new al::ByamlIter(placementInfo);
    ((al::ByamlIter&)placementInfo).tryGetIntByKey(&mPriority, "Priority");
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    al::tryGetScale(&scale, placementInfo);
    mAreaShape->setScale(scale);
    initStageSwitchKeeper();
    al::initStageSwitchAppear((al::IUseStageSwitch*)this, placementInfo);
    s32 invalidateFunc = data_003A8F60;
    s32 invalidateAdjust = data_003A8F64;
    functorBase2.mObject = this;
    field<s32>(&functorBase2, 0x0) = (s32)data_003D5E9C;
    functorBase2.mFunction = invalidateFunc;
    functorBase2.mFunctionAdjustment = invalidateAdjust;
    s32 validateFunc = data_003A8F58;
    s32 validateAdjust = data_003A8F5C;
    functorBase.mObject = this;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5E9C;
    functorBase.mFunction = validateFunc;
    functorBase.mFunctionAdjustment = validateAdjust;
    if (al::listenStageSwitchOnOffAppear((al::IUseStageSwitch*)this, functorBase, functorBase2)) mIsValid = false;
    al::initStageSwitchKill((al::IUseStageSwitch*)this, placementInfo);
    s32 invalidateFunc2 = data_003A8F60;
    s32 invalidateAdjust2 = data_003A8F64;
    functorBase3.mObject = this;
    field<s32>(&functorBase3, 0x0) = (s32)data_003D5E9C;
    functorBase3.mFunction = invalidateFunc2;
    functorBase3.mFunctionAdjustment = invalidateAdjust2;
    if (al::listenStageSwitchOnKill((al::IUseStageSwitch*)this, functorBase3)) mIsValid = true;
    al::initStageSwitchA((al::IUseStageSwitch*)this, placementInfo);
    al::initStageSwitchB((al::IUseStageSwitch*)this, placementInfo);
}

bool al::listenStageSwitchOnOffAppear(al::IUseStageSwitch* user, const al::FunctorBase& onSwitchOn, const al::FunctorBase& onSwitchOff)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchListener* listener;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_Appear);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (stageSwitchAccesser) stageSwitchAccesser2->isTypeKillDeadOn();
    }
    if (!stageSwitchAccesser || !stageSwitchAccesser->FUN_0024e734()) return false;
    listener = new al::StageSwitchListener();
    (listener)->setOnFunctor(onSwitchOn);
    (listener)->setOffFunctor(onSwitchOff);
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mStageSwitchDirector->registerListener(listener, stageSwitchAccesser);
    return true;
}

bool al::AreaObj::isInVolume(const sead::Vector3f& position)
{
    if (!mIsValid) return false;
    al::AreaShape* areaShape = mAreaShape;
    return areaShape->isInVolume(position);
}

al::StageSwitchKeeper* al::AreaObj::getStageSwitchKeeper()
{
    return mStageSwitchKeeper;
}
