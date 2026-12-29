#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class NeedleBarCore;
class NeedleBarCoreNrvBreak;
class NeedleBarParts;
struct S_0031FFA0_0;
struct S_C_003C821C_60;
namespace al { class ActorInitInfo; }

// 0x4 bytes, as far as is known
struct S_C_003C821C_60
{
    NeedleBarParts* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_0031FFA0_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// The hub of the turning bars of spikes; if one part breaks, all of them do.
// 0x74 bytes
class NeedleBarCore : public al::MapObjActor
{
public:
    NeedleBarCore(const sead::SafeString& name); // 00143584
    virtual void init(const al::ActorInitInfo& info); // 001430F4 v04
    virtual void startClipped(); // 00143090 v28
    virtual void endClipped(); // 0014302C v2C

    NeedleBarParts** mParts; // 60
    s32 mNeedleNum; // 64
    s32 mBarNum; // 68
    f32 mRotateSpeed; // 6C
    f32 mRotateDegree; // 70
};

extern NeedleBarCoreNrvBreak sNeedleBarCoreNrvBreak;
