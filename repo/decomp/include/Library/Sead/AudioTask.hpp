#pragma once

#include "Library/Sead/CalculateTaskTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class AudioTask; }
namespace sead { class ProcessMeterBarBase; }
namespace sead { class TaskConstructArg; }

// 0xc8 bytes
class sead::AudioTask : public sead::CalculateTask
{
public:
    SEAD_RTTI_OVERRIDE(sead::AudioTask, sead::CalculateTask);
    AudioTask(sead::TaskConstructArg* arg); // 002F2E74
    ~AudioTask(); // 002F2F2C
    virtual void prepare(); // 002F2DC4 v24
    virtual void enter(); // 002F2DA0 v2C
    virtual void exit(); // 002F2D84 v30
    virtual void calc(); // 002F2D34 v54

    bool mIsInstance; // BC
    u8 unkBD[0x3];
    sead::ProcessMeterBarBase* mProcessMeterBar; // C0
    u8 unkC4; // C4
    u8 unkC5[0x3];
};
