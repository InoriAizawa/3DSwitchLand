#pragma once

#include "Library/Nw/LinkListImpl.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoiceManager; } } } }

// The voices in use, sorted by priority, and the free ones.
// 0x1c bytes, as far as is known
class nw::snd::internal::driver::MultiVoiceManager
{
public:
    ~MultiVoiceManager(); // 002C27D0
    s32 getRequiredMemorySize(s32 voiceNum); // 0022B3FC
    static nw::snd::internal::driver::MultiVoiceManager* getInstance(); // 0022B408
    void requestSync(s32 flags); // 0022A664
    s32 getVoiceNum(); // 00340508
    nw::snd::internal::driver::MultiVoice* alloc(s32 voiceNum, s32 priority, s32 callback, s32 callbackArg); // 002C2390
    void initialize(nw::snd::internal::driver::MultiVoice* voices, s32 size); // 002C2468
    void insertByPriority(nw::snd::internal::driver::MultiVoice* voice); // 002C24D4
    void updateAll(); // 002C2564
    void changePriority(nw::snd::internal::driver::MultiVoice* voice); // 002C2638
    s32 dropLowestPriorityVoice(s32 priority); // 002C26C4
    void finalize(); // 002C2734
    void free(nw::snd::internal::driver::MultiVoice* voice); // 002323B4

    bool mIsInitialized; // 0
    u8 unk1[0x3];
    nw::ut::internal::LinkListImpl mPriorityList; // 4
    nw::ut::internal::LinkListImpl mFreeList; // 10
};
