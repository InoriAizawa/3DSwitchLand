#include "Library/Nw/StreamSoundHandle.hpp"

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/SoundInstanceManager.hpp"
#include "Library/Nw/StreamSound.hpp"
#include "Types.hpp"

void nw::snd::StreamSoundHandle::detachSound()
{
    nw::snd::internal::StreamSound* sound = mSound;
    if (sound) {
        if (sound->mStreamSoundHandle == this) {
            sound->mStreamSoundHandle = NULL;
            if (!mSound) return;
        }
        mSound = NULL;
    }
}

nw::snd::StreamSoundHandle::StreamSoundHandle(nw::snd::SoundHandle* handle)
{
    nw::snd::internal::BasicSound* streamSound;
    mSound = NULL;
    if (handle) {
        nw::snd::internal::BasicSound* sound = handle->mSound;
        if (sound) {
            nw::ut::internal::RuntimeTypeInfo* typeInfo = sound->getRuntimeTypeInfo();
            while (typeInfo != &sStreamSoundTypeInfo) {
                typeInfo = typeInfo->mParent;
                if (typeInfo) continue;
                streamSound = NULL;
            L14:;
                if (!streamSound) return;
                mSound = (nw::snd::internal::StreamSound*)streamSound;
                if (streamSound->isAttachedTempSpecialHandle()) {
                    nw::snd::internal::StreamSound* sound2 = mSound;
                    sound2->detachTempSpecialHandle();
                }
                mSound->mStreamSoundHandle = this;
                return;
            }
            streamSound = sound;
            goto L14;
        }
    }
}
