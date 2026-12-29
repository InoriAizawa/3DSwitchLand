#include "Library/Nw/MmlSequenceTrackAllocatorParts.hpp"

#include "Library/Nw/InternalPoolImpl.hpp"
#include "Library/Nw/MmlSequenceTrack.hpp"
#include "Library/Nw/MmlSequenceTrackAllocator.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

nw::snd::internal::driver::SequenceTrack* nw::snd::internal::driver::MmlSequenceTrackAllocator::allocTrack(nw::snd::internal::driver::SequenceSoundPlayer* player)
{
    void* track = mTrackPool.alloc();
    if (track) new (track) nw::snd::internal::driver::MmlSequenceTrack();
    if (track) {
        field<s32>(track, 0xC0) = (s32)player;
        field<s32>(track, 0xC8) = (s32)mMmlParser;
    }
    return (nw::snd::internal::driver::SequenceTrack*)track;
}

void nw::snd::internal::driver::MmlSequenceTrackAllocator::freeTrack(nw::snd::internal::driver::SequenceTrack* track)
{
    track->mPlayer = NULL;
    if (!track) return;
    vcall<void>(track, 0x0);
    mTrackPool.free(track);
}

s32 nw::snd::internal::driver::MmlSequenceTrackAllocator::getAllocatableTrackCount()
{
    s32 i = 0;
    nw::snd::internal::PoolImpl* next = mTrackPool.mNext;
    while (next) {
        next = next->mNext;
        i++;
    }
    return i;
}
