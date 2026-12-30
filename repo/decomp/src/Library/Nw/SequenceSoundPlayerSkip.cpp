#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Types.hpp"

// offsetType 0: offset in ticks, 1: in milliseconds.
void nw::snd::internal::driver::SequenceSoundPlayer::skip(s32 offsetType, s32 offset)
{
    if (mIsActive) {
        if (offsetType == 0) {
            mSkipTickCounter += offset;
        } else if (offsetType == 1) {
            mSkipTimeCounter += (f32)offset;
        }
    }
}
