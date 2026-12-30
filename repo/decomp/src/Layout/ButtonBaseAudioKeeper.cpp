#include "Layout/ButtonBase.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"

al::AudioKeeper* ButtonBase::getAudioKeeper()
{
    return mAudioKeeper;
}
