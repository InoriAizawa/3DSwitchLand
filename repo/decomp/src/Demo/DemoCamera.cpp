#include "Demo/DemoCameraParts.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Demo/DemoAnimCamera.hpp"
#include "Demo/DemoCamera.hpp"
#include "Demo/DemoSceneObj.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementStringArg.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void DemoCamera::startCut(s32 cut)
{
    al::CameraTicket* cutCameras = mCutCameras[cut];
    if (!cutCameras) return;
    al::startCameraWithReset(cutCameras);
}

void DemoCamera::endAll()
{
    for (s32 i = 0; mCutNum > i; i++) {
        al::CameraTicket* cutCameras = mCutCameras[i];
        if (cutCameras) al::endCamera(cutCameras);
    }
    al::requestCameraReset();
}

void DemoCamera::init(const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo)
{
    f32 farClipDistance;
    f32 nearClipDistance;
    f32 stereovisionDepth;
    f32 stereovisionDistance;
    const char* archiveName;
    DemoSceneObj::init(info, parentInfo);
    s32 actionNum = mActionNum;
    mCutNum = actionNum;
    mCutCameras = (al::CameraTicket**)operator new[](actionNum << 2);
    copyMatrix(&mCameraMtx, &mBaseMtx);
    archiveName = "DemoCamera";
    al::tryGetStringArg(&archiveName, info, "ModelName");
    stereovisionDistance = 200.0f;
    al::tryGetArg0(&stereovisionDistance, info);
    nearClipDistance = 50.0f;
    al::tryGetArg1(&nearClipDistance, info);
    farClipDistance = 55000.0f;
    al::tryGetArg2(&farClipDistance, info);
    stereovisionDepth = 70.0f;
    al::tryGetArg3(&stereovisionDepth, info);
    f32 depthRate = stereovisionDepth * 0.01f;
    for (s32 i = 0; mCutNum > i; i++) {
        const char* actionName = getActionName(i);
        if (!actionName) {
            mCutCameras[i] = NULL;
        } else {
            sead::FormatFixedSafeString<64> archivePath("ObjectData/%s", archiveName);
            mCutCameras[i] = rp::initDemoAnimCamera("DemoCamera", archivePath.cstr(), actionName, &mCameraMtx, stereovisionDistance, depthRate, nearClipDistance, farClipDistance);
        }
    }
}

void DemoCamera::end()
{
    for (s32 i = 0; mCutNum > i; i++) {
        al::CameraTicket* cutCameras = mCutCameras[i];
        if (cutCameras) al::endCamera(cutCameras);
    }
    al::requestCameraReset();
}

void DemoCamera::setBaseMtx(sead::Matrix34f* mtx)
{
    al::multMtx(&mCameraMtx, *mtx, mBaseMtx);
}

DemoCamera::DemoCamera()
{
    mCutCameras = NULL;
    mCutNum = 0;
    makeIdentity(&mCameraMtx);
}
