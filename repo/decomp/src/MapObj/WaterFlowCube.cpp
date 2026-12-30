#include "MapObj/WaterFlowCube.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Area/AreaShapeCubeTypes.hpp"
#include "Library/Area/AreaShapeTypes.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/ScaleMtx.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WaterFlowCubeNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/IUseWaterFlow.hpp"
#include "MapObj/WaterFlowHolder.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void WaterFlowCube::init(const al::ActorInitInfo& info)
{
    sead::Matrix34f offsetMtx;
    sead::Vector3f scale;
    al::ISceneObj* iSceneObj;
    al::initActorPoseTRSV(this);
    al::initActorSRT(this, info);
    sead::Vector3f* vector3f = &al::getScale(this);
    f32 x13 = vector3f->x;
    f32 y = vector3f->y;
    scale.z = vector3f->z;
    scale.x = x13;
    scale.y = y;
    al::setScaleAll(this, 1.0f);
    al::makeMtxSRT(&mBaseMtx, this);
    makeIdentity(&offsetMtx);
    offsetMtx.m[0][3] = 0.0f;
    offsetMtx.m[1][3] = 500.0f;
    offsetMtx.m[2][3] = 0.0f;
    al::multMtx(&mEffectMtx, mBaseMtx, offsetMtx);
    al::scaleMtx(&mEffectMtx, scale);
    al::initActorEffectKeeper(this, info, "EffectObjStream");
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "Wait", &mEffectMtx);
    al::initActorSeKeeper(this, sead::SafeString("WaterFlowCube"), 2, NULL, NULL);
    al::initExecutorMapObjMovement(this, info);
    if (al::isPlaced(info)) {
        al::tryGetArg0(&mMaxSpeed, info);
        mMinSpeed = mMaxSpeed;
        al::tryGetArg1(&mMinSpeed, info);
        f32 x48 = mMinSpeed * 0.1f;
        mMaxSpeed *= 0.1f;
        mMinSpeed = x48;
        al::tryGetArg2(&mCycleTime, info);
        al::tryGetArg3(&mEndSpeed, info);
        mEndSpeed *= 0.1f;
    }
    mSpeed = mMaxSpeed;
    al::AreaShapeCube* areaShapeCube = new al::AreaShapeCube(true);
    mAreaShape = (al::AreaShape*)areaShapeCube;
    field<s32>(areaShapeCube, 0x4) = (s32)&mBaseMtx;
    mAreaShape->setScale(scale);
    if (!al::isExistSceneObj(cSceneObjId_WaterFlowHolder)) {
        iSceneObj = al::createSceneObj(cSceneObjId_WaterFlowHolder);
    } else {
        iSceneObj = al::getSceneObj(cSceneObjId_WaterFlowHolder);
    }
    ((WaterFlowHolder*)iSceneObj)->registerFlow(&((IUseWaterFlow&)*this));
    al::initNerve(this, &sWaterFlowCubeNrvWait, 0);
    makeActorAppeared();
}

void WaterFlowCube::control()
{

}

WaterFlowCube::WaterFlowCube(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mSpeed = 10.0f;
    mMaxSpeed = 10.0f;
    mMinSpeed = 10.0f;
    mCycleTime = 0x3C;
    mEndSpeed = 0.0f;
    nn::math::MTX34Copy(&mBaseMtx, &sIdentityMatrix34);
    mAreaShape = NULL;
}

void WaterFlowHolder::registerFlow(IUseWaterFlow* flow)
{
    sead::PtrArrayImpl* flows = mFlows;
    s32 ptrNum = flows->mPtrNum;
    if (ptrNum < flows->mPtrNumMax) {
        flows->mPtrs[ptrNum] = flow;
        flows->mPtrNum++;
    }
}

void WaterFlowCubeNrvWait::execute(al::NerveKeeper* a1)
{
    WaterFlowCube* host = (WaterFlowCube*)a1->mHost;
    if (al::isFirstStep(host)) al::emitEffect(&((al::IUseEffectKeeper&)*host), "Wait", NULL);
    al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvWaterFlow", 2);
    s32 step = al::getNerveStep(host);
    s32 cycleTime = host->mCycleTime;
    f32 rate = 0.5f + cosF((f32)(step % cycleTime) * 6.2831855f / (f32)cycleTime) * 0.5f;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    f32 minSpeed = host->mMinSpeed;
    host->mSpeed = minSpeed + (host->mMaxSpeed - minSpeed) * rate;
}
