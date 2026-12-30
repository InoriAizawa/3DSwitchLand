#pragma once

#include "Types.hpp"

struct S_001E2BE4_18;
struct S_001E2C58_10;
struct S_001E2CD8_10;
struct S_001E2CD8_C;
struct S_001E2CD8__18;
namespace al { class ExecutorActorExecuteBase; }
namespace al { class LiveActor; }

// 0x8 bytes, as far as is known
struct S_001E2C58_10
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001E2CD8_C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_001E2CD8__18
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E2BE4_18
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_001E2CD8_10
{
    al::LiveActor* unk0; // 0
    s32 unk4; // 4
};

// 0x14 bytes, as far as is known
class al::ExecutorActorExecuteBase
{
public:
    void registerActor(al::LiveActor* actor); // 001CDCB4
    void addActor(al::LiveActor* actor); // 001E2CD8
    void removeActor(al::LiveActor* actor); // 001E2BE4
    void createActorTable(); // 001E2C58

    u8 unk0[0x4];
    const char* mName; // 4
    s32 mActorNum; // 8
    s32 mActiveActorNum; // C
    al::LiveActor** mActiveActors; // 10
};
