#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Types.hpp"

void nw::snd::SoundHandle::setVolume(s32 fadeFrames, f32 volume)
{
    nw::snd::internal::BasicSound* sound = mSound;
    if (!sound) return;
    sound->setVolume(fadeFrames, volume);
}
