#pragma once


namespace nw { namespace snd { namespace internal { namespace driver { class StreamSoundPlayer_40; } } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::driver::StreamSoundPlayer_40
{
public:
    virtual void sf00_40() {} // v00
    virtual void sf04_40() {} // v04
    virtual void onUpdateFrame() = 0; // v08
    virtual void onUpdateAudioFrame() = 0; // v0C
    virtual void onShutdown() = 0; // v10

};
