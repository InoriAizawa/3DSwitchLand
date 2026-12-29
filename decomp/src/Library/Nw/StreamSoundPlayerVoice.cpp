#include "Library/Nw/StreamChannel.hpp"
#include "Library/Nw/StreamSoundPlayer.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::StreamSoundPlayer::voiceCallback(nw::snd::internal::driver::MultiVoice* voice, s32 status, nw::snd::internal::driver::StreamChannel* channel)
{
    s32 v = 0;
    if (status != v) v = 1;
    if (status == v) {
        voice->free();
        channel->mVoice = NULL;
        return;
    }
    if (status == 2 || status == 3) channel->mVoice = NULL;
}
