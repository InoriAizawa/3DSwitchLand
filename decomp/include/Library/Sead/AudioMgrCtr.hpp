#pragma once

#include "Library/Sead/AudioTask.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class AudioMgrCtr; }

// The task that runs the sound system once a frame, while the sound thread is locked out.
// 0xc8 bytes, as far as is known
class sead::AudioMgrCtr : public sead::AudioTask
{
public:
    AudioMgrCtr();
    SEAD_RTTI_OVERRIDE(sead::AudioMgrCtr, sead::AudioTask);
    ~AudioMgrCtr(); // 001C7BB0
    virtual void calc(); // 001C7B8C v54

};
