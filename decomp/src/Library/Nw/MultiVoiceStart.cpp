#include "Library/Nw/StreamSoundPlayerCallback.hpp"

void nw::snd::internal::driver::MultiVoice::start()
{
    mIsStarting = true;
    mIsPaused = false;
    mSyncFlags |= 1;
}
