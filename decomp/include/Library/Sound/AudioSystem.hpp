#pragma once

#include "Library/Sound/AudioSystemBase.hpp"
#include "Sound/AudioModule.hpp"
#include "Types.hpp"

struct S_C_003D65C8_24;
namespace al { class AudioSystem; }
namespace al { class SeDirector; }
namespace al { class SoundDataBase; }
namespace al { class SoundDataBaseHolder; }
namespace al { class SoundDirector; }
namespace al { class SoundListenerList; }
namespace al { class SoundResourceLoader; }

// 0x10 bytes, as far as is known
struct S_C_003D65C8_24
{
    s32* unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
};

// 0x2c bytes, as far as is known
class al::AudioSystem : public al::AudioSystemBase
{
public:
    AudioSystem(); // 001CEA08
    virtual void init(); // 001CE75C v04
    virtual void update(); // 001CE9D0 v0C
    void setModule(AudioModule* kind, void* module); // 002603E8
    void* getModule(AudioModule* kind); // 00242ED4

    al::SoundResourceLoader* mResourceLoader; // 14
    al::SoundDataBaseHolder* mDataBaseHolder; // 18
    al::SoundDataBase* mDataBase; // 1C
    al::SoundListenerList* mListenerList; // 20
    al::SeDirector* mSeDirector; // 24
    al::SoundDirector* mSoundDirector; // 28
};
