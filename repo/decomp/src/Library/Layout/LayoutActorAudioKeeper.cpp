#include "Library/Layout/LayoutActor.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"

al::AudioKeeper* al::LayoutActor::getAudioKeeper()
{
    return mAudioKeeper;
}
