#include "Library/Nw/SoundActorStop.hpp"

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/SoundActor.hpp"
#include "Library/Nw/SoundActorSetup.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nw::snd::SoundActor::stopAllSound(s32 fadeFrames)
{
    for (s32 i = 0; i < 4; i++) {
        mExternalSoundPlayers[i].stopAllSound(fadeFrames);
    }
}

void nw::snd::internal::ExternalSoundPlayer::stopAllSound(s32 fadeFrames)
{
    s32 isEnd;
    nw::ut::internal::LinkListNode* next = mSoundList.mNode.mNext;
    s32 isEmpty = next != &mSoundList.mNode ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* node = next;
            next = next->mNext;
            ((nw::snd::internal::BasicSound*)((u8*)node + -0xEC))->stop(fadeFrames);
            isEnd = next != &mSoundList.mNode ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
}

// The destructor as the table of the IDisposer inside the class (at 58) calls it.
void sead::AudioActor::destructByDisposer(sead::IDisposer* disposer)
{
    field<s32>(disposer, -0x58) = (s32)data_003D7100;
    field<s32>(disposer, 0x0) = (s32)data_003D7120;
    ((nw::snd::SoundActor*)((u8*)disposer + -0x58))->stopAllSound(0);
    disposer->sead::IDisposer::~IDisposer();
    (((nw::snd::SoundActor*)(nw::snd::SoundActor*)((u8*)disposer + -0x58)))->nw::snd::SoundActor::~SoundActor();
}
