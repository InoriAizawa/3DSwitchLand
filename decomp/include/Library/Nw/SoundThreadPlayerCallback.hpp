#pragma once


namespace nw { namespace snd { namespace internal { namespace driver { class SoundThreadPlayerCallback; } } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::driver::SoundThreadPlayerCallback
{
public:
    virtual void sf00_4C() {} // v00
    virtual void sf04_4C() {} // v04
    virtual void onUpdateFrame() = 0; // v08
    virtual void onBeginFrame(); // 002C1F1C v0C
    virtual void onShutdown() = 0; // v10

};
