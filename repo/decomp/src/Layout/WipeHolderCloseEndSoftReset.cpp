#include "Layout/WipeHolderCloseEndSoftReset.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/Sound/SeStop.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/PlayerHolder.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "Scene/TitleScene.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Types.hpp"

bool rp::tryStartPuppet(PlayerPuppet** puppet)
{
    s32 isStarted;
    if (rp::isPlayerBind()) {
        isStarted = 0;
    } else {
        isStarted = (s32)((PlayerHolder*)al::getSceneObj(cSceneObjId_PlayerHolder))->tryStartPuppet();
        if (isStarted != 0) {
            if (puppet) *puppet = (PlayerPuppet*)isStarted;
            isStarted = 1;
        }
    }
    return isStarted;
}

bool WipeHolder::isCloseEndSoftReset()
{
    return mFadeSoftReset->isCloseEnd();
}

bool DualWipe::isCloseEnd()
{
    s32 isEnded;
    if (mUpperWipe->isCloseEnd() && mLowerWipe->isCloseEnd()) {
        isEnded = 1;
    } else {
        isEnded = 0;
    }
    return isEnded;
}

void TitleScene::stopTitleBgm(s32 step)
{
    al::stopSeByName(&((al::IUseAudioKeeper&)*this), "WSD_BGM_TITLE", step);
    al::stopSeByName(&((al::IUseAudioKeeper&)*this), "WSD_BGM_TITLE_HEAD", step);
}
