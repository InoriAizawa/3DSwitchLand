#include "Library/LiveActor/HitReactionStopScene.hpp"

#include "Camera/CameraShakeByName.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::requestStopScene(s32 frames)
{
    Application* application = al::getApplication();
    al::Scene* currentScene = application->mCurrentScene;
    if (!currentScene) return;
    currentScene->requestStopPlay(frames);
}

void al::startCameraShakeByName(const char* name)
{
    rp::startCameraShakeByName(name);
}
