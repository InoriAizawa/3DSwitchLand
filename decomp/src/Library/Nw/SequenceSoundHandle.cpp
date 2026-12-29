#include "Library/Nw/SequenceSoundHandle.hpp"

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SequenceSound.hpp"
#include "Library/Nw/SequenceSoundParts.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Stage/StageSwitchListener.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::SequenceSoundHandle::detachSound()
{
    nw::snd::internal::SequenceSound* sound = mSound;
    if (sound) {
        if (sound->mSequenceSoundHandle == this) {
            sound->mSequenceSoundHandle = NULL;
            if (!mSound) return;
        }
        mSound = NULL;
    }
}

nw::snd::SequenceSoundHandle::SequenceSoundHandle(nw::snd::SoundHandle* handle)
{
    nw::snd::internal::BasicSound* sequenceSound;
    mSound = NULL;
    if (handle) {
        nw::snd::internal::BasicSound* sound = handle->mSound;
        if (sound) {
            nw::ut::internal::RuntimeTypeInfo* typeInfo = sound->getRuntimeTypeInfo();
            while (typeInfo != &sSequenceSoundTypeInfo) {
                typeInfo = typeInfo->mParent;
                if (typeInfo) continue;
                sequenceSound = NULL;
            L14:;
                if (!sequenceSound) return;
                mSound = (nw::snd::internal::SequenceSound*)sequenceSound;
                if (sequenceSound->isAttachedTempSpecialHandle()) {
                    nw::snd::internal::SequenceSound* sound2 = mSound;
                    sound2->detachTempSpecialHandle();
                }
                mSound->mSequenceSoundHandle = this;
                return;
            }
            sequenceSound = sound;
            goto L14;
        }
    }
}

void al::StageSwitchListener::setOffFunctor(const al::FunctorBase& functor)
{
    mOffFunctor = (al::FunctorBase*)vcall<s32>(&functor, 0x4);
}
