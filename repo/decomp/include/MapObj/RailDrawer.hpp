#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class RailDrawer;
class RailLine;
struct S_001BCF7C;
struct S_003185F4_;
struct S_C_003C5100_60;
struct S_C_003C5100_60_10;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }

// 0x14 bytes, as far as is known
struct S_C_003C5100_60
{
    s32* unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    s32 unkC; // C
    S_C_003C5100_60_10* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003C5100_60_10
{
    RailLine* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003185F4_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001BCF7C
{
    s32* unk0; // 0
};

// Shows the rail that a generator's actors move on, one RailLine for each of its sections.
// 0x6c bytes
class RailDrawer : public al::MapObjActor
{
public:
    RailDrawer(const sead::SafeString& a1); // 00121A38
    virtual void init(const al::ActorInitInfo& info); // 00121874 v04

    al::LiveActorGroup* mRailLineGroup; // 60
    s32 mRailLineNum; // 64
    f32 unk68; // 68
};

namespace al { s32 getRailSectionNum(al::LiveActor* actor); } // 001BCF7C
