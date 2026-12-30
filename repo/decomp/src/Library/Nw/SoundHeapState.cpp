#include "Library/Crt/Printf.hpp"
#include "Library/Nw/SoundHeap.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

s32 nw::snd::SoundHeap::saveState()
{
    s32 lock[1];
    new (lock) nn::os::ScopedLock(&mLock);
    s32 level = mFrameHeap.saveState();
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    return level;
}
