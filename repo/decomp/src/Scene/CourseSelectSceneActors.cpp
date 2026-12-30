#include "Scene/CourseSelectSceneActors.hpp"

#include "Camera/BottomScreenStereoCamera.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/CourseSelectMario.hpp"
#include "Library/Layout/PaneLocalTrans.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvDemo.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CourseSelectScene::updateActors(s32 isFollowPlayer)
{
    mPlayer->update();
    mLayout->update(mPlayer);
    if (isFollowPlayer != 0) {
        BottomScreenStereoCamera* mainCamera = mMainCamera;
        sead::Vector3f* playerTrans = &mPlayer->getTrans();
        mainCamera->mTarget.x = playerTrans->x;
        mainCamera->mTarget.y = 190.0f;
        mainCamera->mTarget.z = 0.0f;
    }
    BottomScreenStereoCamera* mainCamera2 = mMainCamera;
    mainCamera2->update();
    BottomScreenStereoCamera* itemStockCamera = mItemStockCamera;
    itemStockCamera->update();
    mLiveActorKit->execute();
    mLayoutKit->update();
}

void CourseSelectPlayer::startDemo(const char* actionName)
{
    mDemoActionName = actionName;
    al::setNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvDemo);
}

void CourseSelectMario::setCoursePos(f32 pos)
{
    sead::Vector3f trans;
    F3 q1;
    f32 coursePos = pos;
    q1 = al::getPaneLocalTrans(this, "Mario");
    f32 x2 = q1.v[0];
    f32 x3 = q1.v[1];
    f32 x4 = q1.v[2];
    trans.x = x2;
    trans.y = x3;
    trans.z = x4;
    if (coursePos < 0.0f) {
        coursePos *= 1.5f;
    } else if (coursePos > 7.0f) {
        coursePos = 7.0f + (coursePos - 7.0f) * 1.5f;
    }
    f32* pointTransX = mPointTransX;
    f32 firstTransX = *pointTransX;
    trans.x = firstTransX + (pointTransX[1] - firstTransX) * coursePos;
    al::setPaneLocalTrans(this, sead::SafeString("Mario"), trans);
}
