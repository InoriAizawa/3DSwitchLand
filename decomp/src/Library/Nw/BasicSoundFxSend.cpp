#include "Library/Nw/BasicSound.hpp"
#include "Types.hpp"

void nw::snd::internal::BasicSound::setFxSend(s32 auxBus, f32 send)
{
    mFxSends[auxBus] = send;
}
