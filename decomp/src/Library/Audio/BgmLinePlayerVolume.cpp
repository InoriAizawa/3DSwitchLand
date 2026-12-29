#include "Library/Audio/BgmBeatCounterUpdate.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Types.hpp"

void al::BgmLinePlayer::setVolumeRate(s32 fadeFrames, f32 volumeRate)
{
    mVolumeRate = volumeRate;
    al::BgmPlayParam* playParam = mPlayParam;
    if (!playParam) return;
    mSoundHandle->setVolume(fadeFrames, volumeRate * playParam->mVolume);
}
