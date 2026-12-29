#include "Scene/SceneUtil.hpp"

#include "Enemy/StereoCamera.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/GuideView3D.hpp"
#include "Layout/GuideView3DIsEnable.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraFunction.hpp"
#include "Library/Input/PadTriggerSelect.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__SimpleLayoutAppearWaitEndNrvEnd.hpp"
#include "Library/Nerve/al__SimpleLayoutAppearWaitEndNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Screen/TopScreenAspect.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"

void rp::onSessionFlag(const char* flagName)
{
    getPlaySession()->onFlag(flagName);
}

void al::SimpleLayoutAppearWaitEnd::end()
{
    al::setNerve((al::LiveActor*)this, &sSimpleLayoutAppearWaitEndNrvEnd);
}

void al::SimpleLayoutAppearWaitEnd::startWait()
{
    al::startLayoutAnim(this, "Wait");
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sSimpleLayoutAppearWaitEndNrvWait);
}

void rp::stopBgm(s32 frames)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->stopBgm(frames);
}

void rp::validateGuideView3D()
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    GuideView3D* guideView3D = commonLayoutHolder->mGuideView3D;
    if (!guideView3D) return;
    guideView3D->validate();
}

void rp::resumeAllBgm(s32 fadeFrames)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->resume(fadeFrames);
    SoundSystem* soundSystem = getSoundSystem();
    soundSystem->mBgmPlayer->resumeLinePlayer(fadeFrames);
}

void al::CameraDirector::updateProjection()
{
    al::CameraParamVision* visionParam;
    if (mInterpole->isActive()) {
        visionParam = mInterpole->mVisionParam;
    } else {
        visionParam = al::getCameraParamVision(al::getCurrentCamera());
    }
    f32 nearClipDistance = visionParam->mNearClipDistance;
    f32 farClipDistance = visionParam->mFarClipDistance;
    f32 givenFarClip = farClipDistance;
    if (!(nearClipDistance > 0.0f)) nearClipDistance = mDefaultVisionParam->mNearClipDistance;
    if (!(givenFarClip > 0.0f)) farClipDistance = mDefaultVisionParam->mFarClipDistance;
    f32 aspect = al::getTopScreenAspect();
    mProjection->set(nearClipDistance, farClipDistance, visionParam->mFovyDegree * 0.017453292f, aspect);
    mStereoLevel = visionParam->mStereovisionDepth;
    f32 stereovisionDistance = visionParam->mStereovisionDistance;
    if (rp::isEnableGuideView3D() && rp::isView3DBack()) {
        f32 stereoLevel = mStereoLevel + 0.3f;
        if (0.0f > stereoLevel) {
            stereoLevel = 0.0f;
        } else if (stereoLevel > 1.0f) {
            stereoLevel = 1.0f;
        }
        stereovisionDistance *= 0.5f;
        mStereoLevel = stereoLevel;
    }
    mStereoCamera->calcMatrices(mProjection, mLookAtCamera, stereovisionDistance, mStereoLevel);
}

void rp::invalidateGuideView3D()
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    GuideView3D* guideView3D = commonLayoutHolder->mGuideView3D;
    if (!guideView3D) return;
    guideView3D->invalidate();
}

bool rp::isPlayerBlinkFigure()
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 stateInfo = field<s32>(playerActor, 0x98);
    return vcall<bool>(stateInfo, 0x14);
}

// Something, such as a warp pipe or a flag pole, holds the player.
bool rp::isPlayerBind()
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 stateInfo = field<s32>(playerActor, 0x98);
    return vcall<bool>(stateInfo, 0x10);
}

bool rp::isPadTriggerStartOrSelect(s32 port)
{
    bool isTrigger;
    if (!al::isPadTriggerStart(port)) {
        isTrigger = al::isPadTriggerSelect(port);
        if (!isTrigger) return isTrigger;
    }
    isTrigger = true;
    return isTrigger;
}
