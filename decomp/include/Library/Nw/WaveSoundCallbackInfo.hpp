#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class PlayerHeapDataManager; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundCallbackInfo; } } }

// Which wave sound a player wants to know about.
// 0x14 bytes, as far as is known
class nw::snd::internal::WaveSoundCallbackInfo
{
public:
    void* mWaveSoundFile; // 0
    s32 mIndex; // 4
    s32 mNoteIndex; // 8
    s32 mCallbackArg; // C
    nw::snd::internal::PlayerHeapDataManager* mPlayerHeapDataManager; // 10
};
