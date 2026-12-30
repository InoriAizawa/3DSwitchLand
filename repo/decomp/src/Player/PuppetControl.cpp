#include "Player/PuppetControl.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutHide.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/CounterTimeLimitNrvStop.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/StageSceneNrvPause.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerBindEndParam.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Raw.hpp"
#include "Save/WorldOpen.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::getLinksTransAndQuat(sead::Vector3f* outTrans, sead::Quatf* outQuat, const al::ActorInitInfo& info, s32 index)
{
    s32 work[6];
    new (work) al::ByamlIter();
    new ((void*)((s32)work + 8)) al::ByamlIter();
    if (info.mPlacementInfo->tryGetIterByKey((al::ByamlIter*)((s32)work + 8), "GenerateChildren")) ((al::ByamlIter*)((s32)work + 8))->tryGetIterByIndex((al::ByamlIter*)work, index);
    if (((al::ByamlIter*)work)->isValid() && ((al::ByamlIter*)work)->tryGetFloatByKey((f32*)((s32)work + 8), "pos_x") && ((al::ByamlIter*)work)->tryGetFloatByKey((f32*)((s32)work + 0xC), "pos_y") && ((al::ByamlIter*)work)->tryGetFloatByKey((f32*)((s32)work + 16), "pos_z")) {
        outTrans->x = field<f32>(work, 0x8);
        outTrans->y = field<f32>(work, 0xC);
        outTrans->z = field<f32>(work, 0x10);
    }
    al::tryGetQuat(outQuat, *(al::ByamlIter*)work);
}

void rp::stopTimeLimit()
{
    bool isExist = al::isExistSceneObj(cSceneObjId_CounterTimeLimit);
    if (!isExist) return;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CounterTimeLimit);
    al::LiveActor* counter = iSceneObj ? (al::LiveActor*)((u8*)iSceneObj + -0x30) : (al::LiveActor*)iSceneObj;
    bool isStop = al::isNerve(counter, &sCounterTimeLimitNrvStop);
    if (!isStop) al::setNerve(counter, &sCounterTimeLimitNrvStop);
    al::ISceneObj* counterLayout = al::getSceneObj(cSceneObjId_CounterTimeLimit);
    if (counterLayout) counterLayout = (al::ISceneObj*)((u8*)counterLayout + -0x30);
    al::hideLayout((al::LayoutActor*)counterLayout);
}

void al::makeMtxRotateUpFront(sead::Matrix34f* mtx, const sead::Vector3f& up, const sead::Vector3f& front)
{
    sead::Vector3f newFront;
    sead::Vector3f normalUp;
    sead::Vector3f side;
    sead::Vector3f sideTmp;
    normalUp = up;
    al::normalize(&normalUp);
    crossProduct(&sideTmp, (sead::Vector3f*)&up, (sead::Vector3f*)&front);
    side = sideTmp;
    al::normalize(&side);
    crossProduct(&newFront, &side, &normalUp);
    f32 frontX = newFront.x;
    f32 frontY = newFront.y;
    f32 frontZ = newFront.z;
    mtx->m[0][0] = side.x;
    mtx->m[1][0] = side.y;
    mtx->m[2][0] = side.z;
    mtx->m[0][1] = normalUp.x;
    mtx->m[1][1] = normalUp.y;
    mtx->m[2][1] = normalUp.z;
    mtx->m[0][2] = frontX;
    mtx->m[1][2] = frontY;
    mtx->m[2][2] = frontZ;
}

void rp::endPuppetAndNull(PlayerBindPuppet** puppet, PlayerBindEndParam* param)
{
    if (param) {
        PlayerBindPuppet* bindPuppet = *puppet;
        bindPuppet->setBindEndParam(param);
    }
    PlayerBindPuppet* endedPuppet = *puppet;
    endedPuppet->endBind();
    *puppet = NULL;
}

void rp::startPuppetAction(PlayerBindPuppet* puppet, const sead::SafeString& actionName)
{
    puppet->startAction(actionName);
}

void rp::setPuppetVelocity(PlayerBindPuppet* puppet, const sead::Vector3f& velocity)
{
    puppet->setVelocity(velocity);
}

void PlayerProperty::removeVerticalVelocity()
{
    al::verticalizeVec(&mVelocity, mUpVec, mVelocity);
}

// The part of a vector at right angles to a direction.
f32 al::verticalizeVec(sead::Vector3f* out, const sead::Vector3f& dir, const sead::Vector3f& vec)
{
    f32 scale = -(dir.z * vec.z + (dir.x * vec.x + dir.y * vec.y));
    out->setMulAdd(scale, dir, vec);
    return scale;
}

sead::Vector3f& rp::getPuppetVelocity(PlayerBindPuppet* puppet)
{
    return puppet->getVelocity();
}

void rp::setPuppetFront(PlayerBindPuppet* puppet, const sead::Vector3f& front)
{
    puppet->setFront(front);
}

sead::Vector3f& rp::getPuppetInputDir(PlayerBindPuppet* puppet)
{
    PlayerInput* input = puppet->getInput();
    return input->getRawMoveInput();
}

bool rp::isPadTriggerJump(s32 port)
{
    bool isTrigger;
    if (!al::isPadTriggerA(port)) {
        isTrigger = al::isPadTriggerB(port);
        if (!isTrigger) return isTrigger;
    }
    isTrigger = true;
    return isTrigger;
}

bool al::tryGetArg7(s32* arg, const al::ActorInitInfo& info)
{
    s32 value;
    s32 isExist;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (placementInfo->isValid() && placementInfo->tryGetIntByKey(&value, "Arg7")) {
        s32 argValue = value;
        if (argValue != -1) {
            isExist = 1;
            *arg = argValue;
            return isExist;
        }
    }
    isExist = 0;
    return isExist;
}
