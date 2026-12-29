#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BeatBlockHolder;
struct S_C_003C9994_60;
struct S_C_003C9994_60_10;
struct S_C_003C9994_68;
struct S_C_003C9994_6C;
struct S_C_003C9994_78;
namespace al { class ActorInitInfo; }
namespace al { class LiveActorGroup; }

// 0x14 bytes, as far as is known
struct S_C_003C9994_60
{
    s32* unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
    S_C_003C9994_60_10* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003C9994_60_10
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C9994_68
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003C9994_78
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003C9994_6C
{
    u8 unk0[0x4];
};

// Makes its blocks appear and disappear in turn, with the beat of the music when it has one.
// 0x7c bytes
class BeatBlockHolder : public al::MapObjActor
{
public:
    BeatBlockHolder(const sead::SafeString& a1); // 0015695C
    virtual void init(const al::ActorInitInfo& info); // 00156750 v04
    void exeSwitch(); // 00155C94
    void exeAppear(); // 001560CC

    al::LiveActorGroup* mBlocks; // 60
    s32 mOrderMax; // 64
    s32 mOrder; // 68
    s32 mTimer; // 6C
    s32 mInterval; // 70
    bool mIsSyncBgm; // 74
    bool mIsAppearing; // 75
    u8 unk76[0x2];
    s32 mBeat; // 78
};
