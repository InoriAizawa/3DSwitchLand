#include "Library/Sead/SoundHeap.hpp"
#include "Library/Sound/SeadAudioPlayerHeapCtrl.hpp"
#include "Types.hpp"

// Returns the new level, or -1 when there is no memory left for it.
s32 nw::snd::internal::FrameHeap::saveState()
{
    s32 level;
    if (mHeap->saveState(mSections.mCount)) {
        if (!newSection()) {
            mHeap->restoreState(0);
            return -1;
        }
        level = (s32)mSections.mCount - 1;
    } else {
        level = -1;
    }
    return level;
}
