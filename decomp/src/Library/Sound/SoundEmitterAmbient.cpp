#include "Library/Sound/SoundEmitterAmbient.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nw/SoundActor.hpp"
#include "Library/Nw/SoundActorSetup.hpp"
#include "Library/Nw/SoundActorStart.hpp"
#include "Library/Nw/SoundActorStop.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sound/SoundEmitter.hpp"
#include "Library/Sound/SoundHandle.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D76D8[];

void al::SoundEmitterAmbient::resetPosition()
{

}

void al::SoundEmitterAmbient::init()
{

}

void al::SoundEmitterAmbient::update()
{

}

al::SoundEmitterAmbient::SoundEmitterAmbient()
    : al::SoundEmitter("\212\302\213\253\211\271\214\271" /* 環境音源 */)
{
    unkC = NULL;
    void* p = operator new(0x68);
    void* p2 = p;
    if (p2) {
        __aeabi_memclr(p, 0x68);
        new (p2) nw::snd::SoundActor();
        field<s32>(p2, 0x0) = (s32)data_003D76D8;
        new ((u8*)p2 + 0x58) sead::IDisposer();
        field<s32>(p2, 0x58) = (s32)data_003D7120;
        p = p2;
        field<s32>(p, 0x0) = (s32)data_003D7100;
    }
    unkC = (sead::AudioActor*)p;
    sead::AudioPlayer* audioPlayer = al::getAudioPlayer();
    al::initSoundActor(unkC, audioPlayer);
}

bool al::SoundEmitterAmbient::startSound(sead::SoundHandle* handle, u32 soundId, void* startInfo)
{
    sead::AudioActor* audioActor = unkC;
    if (handle) handle = (sead::SoundHandle*)&handle->mHandle;
    return nw::snd::startActorSound(audioActor, (nw::snd::SoundHandle*)handle, soundId, startInfo);
}

void al::initSoundActor(nw::snd::SoundActor* actor, sead::AudioPlayer* audioPlayer)
{
    if (audioPlayer) audioPlayer = (sead::AudioPlayer*)(void*)&((nw::snd::SoundArchivePlayer&)*audioPlayer);
    actor->initialize((s32)audioPlayer);
}

s32 al::SoundEmitterAmbient::getPriority()
{
    return data_003A2A88;
}
