#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_C_003D76C0_10;
struct S_C_003D76C0_10_0;
struct S_C_003D76C0_10_0_0;
namespace al { class ExecutorActorMovementCalcAnim; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003D76C0_10
{
    S_C_003D76C0_10_0* unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_C_003D76C0_10_0_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_C_003D76C0_10_0
{
    S_C_003D76C0_10_0_0* unk0; // 0
};

// 0x14 bytes
class al::ExecutorActorMovementCalcAnim
{
public:
    ExecutorActorMovementCalcAnim(const char* name); // 001E681C
    virtual void execute(); // 003368C0 v00

    const char* mName; // 4
    s32 mActorNum; // 8
    s32 mActiveActorNum; // C
    al::LiveActor** mActiveActors; // 10
};
