#pragma once

#include "Library/Nw/InternalPoolImpl.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class MmlParser; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MmlSequenceTrackAllocator; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceTrack; } } } }

// 0xc bytes, as far as is known
class nw::snd::internal::driver::MmlSequenceTrackAllocator
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual nw::snd::internal::driver::SequenceTrack* allocTrack(nw::snd::internal::driver::SequenceSoundPlayer* player); // 002C6D4C v08
    virtual void freeTrack(nw::snd::internal::driver::SequenceTrack* track); // 002C6D7C v0C
    virtual s32 getAllocatableTrackCount(); // 00341C34 v10
    void create(void* buffer, u32 size); // 0022AE64
    void destroy(void* buffer, u32 size); // 0022AE24

    nw::snd::internal::driver::MmlParser* mMmlParser; // 4
    nw::snd::internal::PoolImpl mTrackPool; // 8
};
