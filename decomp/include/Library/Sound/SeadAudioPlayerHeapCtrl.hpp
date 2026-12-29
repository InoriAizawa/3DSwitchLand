#pragma once

#include "Library/Nw/LinkListImpl.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundHeap; } }
namespace nw { namespace snd { namespace internal { class FrameHeap; } } }
namespace nw { namespace ut { class FrameHeap; } }
namespace sead { class SoundHeapCtrl; }

// A heap that is filled from the bottom, in sections; clearing a section tells the owners of its blocks.
// 0x10 bytes, as far as is known
class nw::snd::internal::FrameHeap
{
public:
    FrameHeap(); // 002C8C80
    ~FrameHeap(); // 002C8C9C
    void clear(); // 002287F4
    bool newSection(); // 00228818
    void clearSection(); // 00228884
    bool create(void* start, u32 size); // 002C8AA0
    void destroy(); // 002C8B30
    void* alloc(u32 size, s32 disposeCallback, s32 callbackArg); // 002C8A34
    void loadState(s32 level); // 002C8B6C
    s32 saveState(); // 002C8C34
    s32 getCurrentLevel(); // 00341D68

    nw::ut::FrameHeap* mHeap; // 0
    nw::ut::internal::LinkListImpl mSections; // 4
};

// 0x4 bytes, as far as is known
class sead::SoundHeapCtrl
{
public:
    s32 saveState(); // 002C9364
    void loadState(s32 level, s32 a2, s32 a3); // 002C9310

    nw::snd::SoundHeap* mHeap; // 0
};
