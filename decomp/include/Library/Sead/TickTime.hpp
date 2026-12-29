#pragma once

#include "Library/Sead/Audio3DActorParts.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

struct S_002E02F8;
struct S_002F2204_14;
struct S_002F2204_14_0;
struct S_002F2204_18_0;
struct S_002F2204_1C;
struct S_002F2204_2C;
struct S_002F2344_10;
struct S_002F2344_10_0;
struct S_002F2344_8;
struct S_002F2344_C;
struct S_002F2344_C_0;
namespace sead { class AudioMgr; }
namespace sead { class AudioMgrDisposer; }
namespace sead { class ProcessMeter; }
namespace sead { class TickSpan; }
namespace sead { class TickTime; }

// 0x10 bytes, as far as is known
struct S_002E02F8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x8 bytes, as far as is known
class sead::TickTime
{
public:
    TickTime(); // 0028B7E8

    u32 mTickLow; // 0
    s32 mTickHigh; // 4
};

// 0x4 bytes, as far as is known
struct S_002F2204_2C
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_002F2204_14_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_002F2344_C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_002F2344_10_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x18 bytes, as far as is known
struct S_002F2204_18_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_002F2344_8
{
    s32* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_002F2204_1C
{
    s32* unk0; // 0
    S_002BA7F0 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002F2204_14
{
    S_002F2204_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002F2344_C
{
    S_002F2344_C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002F2344_10
{
    S_002F2344_10_0* unk0; // 0
};

namespace sead { sead::ListNode* popFrontListNode(sead::ListImpl* list); } // 002F28D8
namespace sead { void calcTickSpan(sead::TickSpan* span, const sead::TickTime& end, u32 beginLow, s32 beginHigh); } // 0036F188

extern sead::AudioMgr* sAudioMgrInstance;
extern sead::AudioMgrDisposer* sAudioMgrDisposer;
extern sead::ProcessMeter* sProcessMeter;
