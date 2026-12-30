#pragma once

#include "Library/Sead/TaskParameter.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class AudioInitializer; }
namespace sead { class AudioPlayerBase; }
namespace sead { class AudioStopper; }
namespace sead { class AudioSystemArg; }
namespace sead { class AudioSystemCtr; }

// 0x24 bytes
class sead::AudioSystemArg : public sead::TaskParameter
{
public:
    SEAD_RTTI_OVERRIDE(sead::AudioSystemArg, sead::TaskParameter);
    AudioSystemArg(); // 002E1674
    void addModule(void* module); // 002E1600

    sead::AudioSystemCtr* mAudioSystem; // 4
    sead::AudioStopper* mAudioStopper; // 8
    sead::AudioPlayerBase* mAudioPlayer; // C
    sead::AudioInitializer* mInitializer; // 10
    sead::ListNode mModuleList; // 14
    s32 mModuleNum; // 1C
    s32 mModuleListOffset; // 20
};
