#pragma once


namespace al { class AudioKeeper; }
namespace al { class IUseAudioKeeper; }

// 0x4 bytes, as far as is known
class al::IUseAudioKeeper
{
public:
    virtual void sf00_8() {} // v00
    virtual void sf04_8() {} // v04
    virtual al::AudioKeeper* getAudioKeeper() = 0; // v08

};
