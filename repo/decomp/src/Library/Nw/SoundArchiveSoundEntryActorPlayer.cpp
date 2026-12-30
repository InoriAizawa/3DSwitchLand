#include "Library/Nw/Sound3DActorSetup.hpp"
#include "Types.hpp"

s32 nw::snd::internal::SoundArchiveSoundEntry::getActorPlayerId()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 2);
    if (value != 0) value = b8 << 16 >> 0x18;
    return value;
}
