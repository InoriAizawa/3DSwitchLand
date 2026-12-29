#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_C_003D7048_10;
struct S_C_003D7048_10_0;
struct S_C_003D7048_10_0_0;
namespace al { class ExecutorActorMovement; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003D7048_10
{
    S_C_003D7048_10_0* unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_C_003D7048_10_0_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_C_003D7048_10_0
{
    S_C_003D7048_10_0_0* unk0; // 0
};

// 0x14 bytes
class al::ExecutorActorMovement
{
public:
    ExecutorActorMovement(const char* name); // 001DF7D4
    virtual void execute(); // 00335454 v00

    const char* mName; // 4
    s32 mActorNum; // 8
    s32 mActiveActorNum; // C
    al::LiveActor** mActiveActors; // 10
};
