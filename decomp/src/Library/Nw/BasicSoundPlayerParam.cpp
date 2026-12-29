#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::BasicSoundPlayer::setBiquadFilter(s32 type, f32 value)
{
    mBiquadFilterType = type;
    mBiquadFilterValue = value;
}

void nw::snd::internal::driver::BasicSoundPlayer::setFxSend(s32 auxBus, f32 send)
{
    mFxSend[auxBus] = send;
}
