#include "MapObj/TelescopeTarget.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Layout/TelescopeArrow.hpp"
#include "Library/Camera/CameraLookDir.hpp"
#include "Library/Camera/SceneCameraFovy.hpp"
#include "Library/Camera/SceneCameraUp.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/KinopioTelescopeStateWaitFoundNrvWait.hpp"
#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TelescopeTargetNrvEnd.hpp"
#include "Library/Nerve/TelescopeTargetNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Npc/KinopioTelescopeStateWaitFound.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern u8 data_003CEAA0[];

void TelescopeArrow::updatePos(const sead::Vector3f& targetPos)
{
    sead::Vector3f targetDir;
    sead::Matrix34f cameraMtx;
    sead::Vector3f layoutPos;
    sead::Vector3f vector;
    sead::Vector3f lookDir;
    if (!rp::isInUpperScreen(targetPos)) {
        if (mIsAlive) kill();
    } else {
        layoutPos = *&sead::Vector3f::zero;
        f32 fovyRate = al::getSceneCameraFovyDegree() * 0.011111111f;
        if (fovyRate < 0.0f) {
            fovyRate = 0.0f;
        } else if (fovyRate > 1.0f) {
            fovyRate = 1.0f;
        }
        f32 nearOffsetZ = mNearOffsetZ;
        al::calcLayoutPosFromWorldPos(&layoutPos, targetPos, nearOffsetZ + fovyRate * (mFarOffsetZ - nearOffsetZ));
        lookDir = *&sead::Vector3f::zero;
        al::calcCameraLookDir(&lookDir);
        nn::math::MTX34Copy(&cameraMtx, &sIdentityMatrix34);
        al::makeMtxFrontUp(&cameraMtx, lookDir, al::getSceneCameraUp());
        vector.setSub(targetPos, *al::getSceneCameraPos());
        targetDir = vector;
        al::normalize(&targetDir);
        f32 x34 = targetDir.x;
        f32 y = targetDir.y;
        f32 z = targetDir.z;
        f32 targetDirX = cameraMtx.m[0][0] * x34 + cameraMtx.m[1][0] * y + cameraMtx.m[2][0] * z;
        targetDir.x = targetDirX;
        f32 targetDirY = cameraMtx.m[0][1] * x34 + cameraMtx.m[1][1] * y + cameraMtx.m[2][1] * z;
        targetDir.y = targetDirY;
        targetDir.z = cameraMtx.m[0][2] * x34 + cameraMtx.m[1][2] * y + cameraMtx.m[2][2] * z;
        layoutPos.x = layoutPos.x + fovyRate * (targetDirX * mOffsetX);
        layoutPos.y = layoutPos.y + fovyRate * (targetDirY * mOffsetY);
        al::setLayoutTrans(this, layoutPos);
        if (!mIsAlive) appear();
    }
}

void TelescopeTarget::makeActorDead()
{
    TelescopeArrow* arrow = mArrow;
    if (arrow) arrow->kill();
    al::LiveActor::makeActorDead();
}

void TelescopeTarget::init(const al::ActorInitInfo& info)
{
    f32 b20;
    s32 b1c;
    al::initActorSRT(this, info);
    al::initExecutorMapObjMovement(this, info);
    al::invalidateClipping(this);
    al::initStageSwitchWriteB(&((al::IUseStageSwitch&)*this), info);
    al::initNerve(this, &sTelescopeTargetNrvWait, 1);
    b20 = 40.0f;
    al::tryGetArg0(&b20, info);
    void* p = operator new(0x14);
    if (p) {
        f32 x26 = b20;
        new (p) al::NerveStateBase();
        field<s32>(p, 0xC) = (s32)this;
        field<s32>(p, 0x0) = (s32)data_003CEAA0;
        field<f32>(p, 0x10) = x26;
        ((al::NerveExecutor*)p)->initNerve(&sKinopioTelescopeStateWaitFoundNrvWait, 0);
    }
    al::initNerveState(this, (al::NerveStateBase*)p, &sTelescopeTargetNrvWait, "[State] \226\135\211\223\213\276\224\273\222\350" /* [State] 望遠鏡判定 */);
    b1c = -1;
    al::tryGetArg7(&b1c, info);
    s32 v21 = b1c;
    if (v21 > 0) {
        TelescopeArrow* p2 = new TelescopeArrow("\226\135\211\223\213\276\226\356\210\363" /* 望遠鏡矢印 */, *info.mLayoutInitInfo, v21 - 1);
        mArrow = p2;
        vcall<void>(p2, 0x8);
    }
    makeActorDead();
}

void TelescopeTarget::control()
{
    if (!mArrow) return;
    sead::Vector3f* vector3f = &al::getTrans(this);
    mArrow->updatePos(*vector3f);
}

TelescopeTarget::TelescopeTarget(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mArrow = NULL;
}

void TelescopeTargetNrvEnd::execute(al::NerveKeeper* a1)
{
    TelescopeTarget* host = (TelescopeTarget*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    al::onStageSwitchB(&((al::IUseStageSwitch&)*host));
    al::setNerve(host, &sTelescopeTargetNrvEnd);
}

void TelescopeTargetNrvWait::execute(al::NerveKeeper* a1)
{
    TelescopeTarget* host = (TelescopeTarget*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    al::onStageSwitchB(&((al::IUseStageSwitch&)*host));
    al::setNerve(host, &sTelescopeTargetNrvEnd);
}
