#include "Scene/CourseSelectScenePause.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/SphereHitInfo.hpp"
#include "Camera/BottomScreenStereoCamera.hpp"
#include "Enemy/StereoCamera.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/PauseMenuMap.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectSceneNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PauseMenuMapNrvEnd.hpp"
#include "Library/Nerve/PauseMenuMapNrvSaveEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void BottomScreenStereoCamera::updateStereoMatrices()
{
    mStereoCamera->calcMatrices(mProjection, mCamera, mDepthLevel, mFactor);
}

bool PauseMenuMap::isEnd()
{
    s32 isEnded;
    if (!mIsAlive && al::isNerve((al::LiveActor*)this, &sPauseMenuMapNrvEnd)) {
        isEnded = 1;
    } else {
        isEnded = 0;
    }
    return isEnded;
}

bool PauseMenuMap::isSaveEnd()
{
    bool isEnded = al::isNerve((al::LiveActor*)this, &sPauseMenuMapNrvSaveEnd);
    if (isEnded) {
        if (!al::isNewNerve(this)) {
            isEnded = al::isFirstStep(this);
            if (!isEnded) return isEnded;
        }
        isEnded = true;
    }
    return isEnded;
}

void CourseSelectSceneNrvPause::execute(al::NerveKeeper* a1)
{
    CourseSelectScene* host = (CourseSelectScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mLayout->setActive(false);
        pauseBgm(0xA);
        PauseMenuMap* pauseMenu = host->mPauseMenu;
        pauseMenu->appear();
    }
    host->mMainCamera->updateStereoMatrices();
    host->mLayoutKit->update();
    al::updateKitList(host->mLiveActorKit, "\202\121\202\143\201\151\203\174\201\133\203\131\226\263\216\213\201\152" /* ２Ｄ（ポーズ無視） */);
    al::holdSePause(5, 5);
    if (host->mPauseMenu->isEnd()) {
        rp::resumeAllBgm(0xA);
        al::setNerve((al::LiveActor*)host, &sCourseSelectSceneNrvWait);
        return;
    }
    if (!host->mPauseMenu->isSaveEnd()) return;
    rp::stopBgm(0);
    stopBgm(0);
    al::setNerve((al::LiveActor*)host, &sCourseSelectSceneNrvEndToTitle);
}
