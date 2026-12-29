#include "System/GetPlayerActor.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Sead/StrTreeMap.hpp"

al::LiveActor* getPlayerActor()
{
    Application* application = al::getApplication();
    return application->mPlayer;
}

al::Scene* al::getCurrentScene()
{
    Application* application = al::getApplication();
    return application->mCurrentScene;
}
