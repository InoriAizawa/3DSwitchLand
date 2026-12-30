#include "Library/Nw/SoundActorStart.hpp"

#include "Library/Nw/SoundActor.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/SoundStartable.hpp"
#include "Types.hpp"

bool nw::snd::startActorSound(nw::snd::SoundActor* actor, nw::snd::SoundHandle* handle, u32 soundId, void* startInfo)
{
    s32 isStarted;
    if ((u8)nw::snd::startSound(actor, handle, soundId, (nw::snd::SoundStartInfo*)startInfo) == 0) {
        isStarted = 1;
    } else {
        isStarted = 0;
    }
    return isStarted;
}
