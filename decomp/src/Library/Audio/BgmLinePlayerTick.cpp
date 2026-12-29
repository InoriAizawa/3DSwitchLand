#include "Library/Audio/BgmBeatCounter.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/SequenceSound.hpp"
#include "Library/Nw/SequenceSoundHandle.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

s32 al::BgmLinePlayer::getTick()
{
    s32 b10[1];
    new (b10) nw::snd::SequenceSoundHandle(mSoundHandle);
    nw::snd::internal::SequenceSound* sequenceSound = (nw::snd::internal::SequenceSound*)field<s32>(b10, 0x0);
    if (!sequenceSound) {
        ((nw::snd::SequenceSoundHandle*)b10)->detachSound();
        return -1;
    }
    s32 v3 = sequenceSound->getTick();
    ((nw::snd::SequenceSoundHandle*)b10)->detachSound();
    return v3;
}

bool al::BgmLine::isBeat(s32 beat)
{
    s32 v3;
    al::BgmLinePlayer* player = mPlayer;
    al::BgmBeatCounter* beatCounter = player->mBeatCounter;
    if (beatCounter) {
        s32 v = beatCounter->calcBeatNum(player->mTempoMode == 2 ? 1 : 0, beat);
        if (v > 0) {
            v3 = 1;
            return v3;
        }
    }
    v3 = 0;
    return v3;
}

bool al::BgmLinePlayer::isPaused()
{
    s32 v;
    nw::snd::internal::BasicSound* sound = mSoundHandle->mSound;
    if (sound && sound->isPause()) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}
