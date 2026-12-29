#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Sead/TickTime.hpp"
#include "Library/Sead/VectorConstruct.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_002E0454;
struct S_C_003DA348_68;
namespace sead { class ProcessMeter; }
namespace sead { class ProcessMeterBarBase; }
namespace sead { class ProcessMeterSection; }

// 0x4 bytes, as far as is known
struct S_C_003DA348_68
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_002E0454
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// One line of the process meter: how long the parts of a frame's work took, one color for each part.
// 0x70 bytes
class sead::ProcessMeterBarBase : public sead::IDisposer
{
public:
    ProcessMeterBarBase(sead::ProcessMeterSection* sections, s32 sectionNum, const sead::SafeString& name, const sead::Color4f& color); // 002E0454
    ~ProcessMeterBarBase(); // 0020543C
    void measureEnd(const sead::TickTime& time); // 002E017C
    void measureEnd(); // 002E0298
    void measureBegin(); // 002E02C0
    void measureBegin(const sead::TickTime& time, const sead::Color4f& color); // 002E02F8
    void setProcessMeter(sead::ProcessMeter* processMeter); // 002E03F8

    sead::SafeString mName; // 10
    sead::ListNode mListNode; // 18
    sead::ProcessMeter* mProcessMeter; // 20
    sead::Color4f mColor; // 24
    sead::ProcessMeterSectionBuffer mSectionBuffers[2]; // 34
    u8 unk44[0x4];
    sead::TickTime mLastEndTimes[2]; // 48
    s32 mSectionNums[2]; // 58
    s32 mBufferIndex; // 60
    s32 mCurrentSection; // 64
    s32 mOverflowNum; // 68
    u8 unk6C[0x4];
};
