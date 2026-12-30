#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_C_003D703C_10;
struct S_C_003D703C_10_0;
struct S_C_003D703C_10_0_0;
namespace al { class ExecutorActorCalcAnim; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003D703C_10
{
    S_C_003D703C_10_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_C_003D703C_10_0_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_C_003D703C_10_0
{
    S_C_003D703C_10_0_0* unk0; // 0
};

// 0x14 bytes
class al::ExecutorActorCalcAnim
{
public:
    ExecutorActorCalcAnim(const char* name); // 001DF7B0
    virtual void execute(); // 00335414 v00

    const char* mName; // 4
    s32 mActorNum; // 8
    s32 mActiveActorNum; // C
    al::LiveActor** mActiveActors; // 10
};
