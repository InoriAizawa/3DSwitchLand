#include "Boss/BunbunStateBattle.hpp"
#include "Camera/CameraOrigin.hpp"
#include "Library/Camera/SceneCameraFovy.hpp"
#include "Library/Camera/SceneCameraUpDir.hpp"
#include "Library/Layout/LayoutCameraDistance.hpp"
#include "Library/Layout/LayoutStereoCameraMatrix.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerHeadPos.hpp"
#include "Scene/PatapataWingWarper.hpp"
#include "Types.hpp"

void al::LayoutKit::update()
{
    sead::Vector3f playerPos;
    al::LayoutCameraInfo* layoutCameraInfo = mLayoutCameraInfo;
    if (layoutCameraInfo) {
        sead::Vector3f* cameraPos = al::getSceneCameraPos();
        f32 x = cameraPos->x;
        f32 y = cameraPos->y;
        layoutCameraInfo->mCameraPos.z = cameraPos->z;
        layoutCameraInfo->mCameraPos.x = x;
        layoutCameraInfo->mCameraPos.y = y;
        al::getSceneCameraUpDir(&mLayoutCameraInfo->mCameraFrontDir);
        al::getLayoutCameraPlayerPos(&playerPos);
        mLayoutCameraInfo->mPlayerPos = playerPos;
        mLayoutCameraInfo->mDistance = al::getLayoutCameraDistance();
        f32 limitParallax = func_0018B9D8();
        al::LayoutCameraInfo* layoutCameraInfo2 = mLayoutCameraInfo;
        layoutCameraInfo2->mLimitParallax = limitParallax;
        mLayoutCameraInfo->mStereoLevel = al::getCameraStereoLevel(layoutCameraInfo2);
        mLayoutCameraInfo->mFovyDegree = al::getSceneCameraFovyDegree();
        mLayoutSystem->updateCameraInfo(mLayoutCameraInfo);
    }
    mLayoutSystem->update();
    al::ExecuteDirector* executeDirector = mExecuteDirector;
    if (!executeDirector) return;
    executeDirector->execute();
}

void PatapataWingWarper::update()
{
    updateNerve();
}
