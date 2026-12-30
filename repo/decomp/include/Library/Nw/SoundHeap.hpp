#pragma once

#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Sound/SeadAudioPlayerHeapCtrl.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundHeap; } }

// 0x20 bytes, as far as is known
class nw::snd::SoundHeap
{
public:
    SoundHeap(); // 002C939C
    virtual ~SoundHeap(); // 002C93F0 v00
    virtual void* alloc(u32 size); // 002C91D0 v08
    bool create(void* start, u32 size); // 002C9234
    void destroy(); // 002C9274
    static void disposeCallback(void* address, u32 size, s32 callbackArg); // 002C9190
    s32 saveState(); // 002C936C

    nn::os::CriticalSection mLock; // 4
    nw::snd::internal::FrameHeap mFrameHeap; // 10
};
