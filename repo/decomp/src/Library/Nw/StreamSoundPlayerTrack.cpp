#include "Library/Nw/StreamSoundPlayerTrack.hpp"

#include "Library/Nw/StreamSoundPlayer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::StreamSoundPlayer::setTrackSurroundPan(u32 trackFlags, f32 pan)
{
    s32 i = 0;
    for (;;) {
        s32 trackCount = mTrackCount;
        if (trackCount <= i || (s32)trackFlags == 0) break;
        s32 isTarget = trackFlags & 1;
        if (isTarget != 0) trackCount = (s32)((u8*)this + i * 32);
        i++;
        if (isTarget != 0) field<f32>(trackCount, 0x1F44) = pan;
        trackFlags >>= 1;
    }
}
