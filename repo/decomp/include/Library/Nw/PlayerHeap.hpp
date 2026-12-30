#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundPlayer; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }
namespace nw { namespace snd { namespace internal { class PlayerHeap; } } }

// 0x20 bytes, as far as is known
class nw::snd::internal::PlayerHeap
{
public:
    PlayerHeap(); // 002BE01C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 alloc(s32 size); // 002BDF64 v08
    bool create(void* buffer, u32 size); // 002BDFEC
    void clear(); // 002BDF94
    void detachSound(); // 002BDF58

    nw::snd::internal::BasicSound* mSound; // 4
    nw::snd::SoundPlayer* mSoundPlayer; // 8
    s32 mStartAddress; // C
    s32 mEndAddress; // 10
    s32 mAllocAddress; // 14
    nw::ut::internal::LinkListNode mPlayerLink; // 18
};
