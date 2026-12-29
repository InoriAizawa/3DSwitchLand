#include "Area/SoundEmitArea.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"

al::AudioKeeper* SoundEmitArea::getAudioKeeper()
{
    return mAudioKeeper;
}
