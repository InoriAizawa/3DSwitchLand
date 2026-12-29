#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/SoundHandle.hpp"

void nw::snd::SoundHandle::clearAmbientArgUpdateCallback()
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (sound) sound->mAmbientInfo.mArgUpdateCallback = 0;
}
