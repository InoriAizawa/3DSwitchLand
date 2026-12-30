#include "Library/Scene/SceneTypes.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"

al::AudioKeeper* al::Scene::getAudioKeeper()
{
    return mAudioKeeper;
}
