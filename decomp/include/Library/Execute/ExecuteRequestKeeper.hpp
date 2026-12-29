#pragma once

#include "Library/Execute/ExecuteRequest.hpp"
#include "Types.hpp"

struct S_001DD8F0_8;
struct S_001DD8F0_8_8;
struct S_001DD8F0_8_8_0;
struct S_001DD8F0_8_8_0_18;
struct S_001DD8F0_8_8_0_18_18;
struct S_001DD8F0_8_8_0_18_18_0;
struct S_001DD8F0_8_8_0_28;
struct S_001DD8F0_8_8_0_28_0;
struct S_001DD8F0_C;
struct S_001DD8F0_C_8;
struct S_001DD8F0_C_8_0;
struct S_001DD8F0_C_8_0_18;
struct S_001DD8F0_C_8_0_18_18;
struct S_001DD8F0_C_8_0_18_18_0;
struct S_001DD8F0_C_8_0_28;
struct S_001DD8F0_C_8_0_28_0;
struct S_001DD9E0_0;
struct S_001DD9E0_0_8;
struct S_001DDA50_4;
struct S_001DDA50_4_8;
namespace al { class ExecuteRequestInfo; }
namespace al { class ExecuteRequestKeeper; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_001DD8F0_8_8
{
    S_001DD8F0_8_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001DD8F0_8_8_0_28
{
    S_001DD8F0_8_8_0_28_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_001DD8F0_8_8_0_18
{
    u8 unk0[0x18];
    S_001DD8F0_8_8_0_18_18* unk18; // 18
};

// 0xc bytes, as far as is known
struct S_001DD8F0_8_8_0_28_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_001DD8F0_8_8_0_18_18_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_001DD8F0_C_8
{
    S_001DD8F0_C_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001DD8F0_C_8_0_28
{
    S_001DD8F0_C_8_0_28_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_001DD8F0_C_8_0_18
{
    u8 unk0[0x18];
    S_001DD8F0_C_8_0_18_18* unk18; // 18
};

// 0xc bytes, as far as is known
struct S_001DD8F0_C_8_0_28_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_001DD8F0_C_8_0_18_18_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_001DD9E0_0_8
{
    al::LiveActor* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001DDA50_4_8
{
    al::LiveActor* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001DD8F0_8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_001DD8F0_8_8* unk8; // 8
};

// 0x50 bytes, as far as is known
struct S_001DD8F0_8_8_0
{
    u8 unk0[0x18];
    S_001DD8F0_8_8_0_18* unk18; // 18
    u8 unk1C[0xc];
    S_001DD8F0_8_8_0_28* unk28; // 28
    u8 unk2C[0x1c];
    s32 unk48; // 48
    s32 unk4C; // 4C
};

// 0x4 bytes, as far as is known
struct S_001DD8F0_8_8_0_18_18
{
    S_001DD8F0_8_8_0_18_18_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001DD8F0_C
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_001DD8F0_C_8* unk8; // 8
};

// 0x2c bytes, as far as is known
struct S_001DD8F0_C_8_0
{
    u8 unk0[0x18];
    S_001DD8F0_C_8_0_18* unk18; // 18
    u8 unk1C[0xc];
    S_001DD8F0_C_8_0_28* unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_001DD8F0_C_8_0_18_18
{
    S_001DD8F0_C_8_0_18_18_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001DD9E0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_001DD9E0_0_8* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001DDA50_4
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_001DDA50_4_8* unk8; // 8
};

// Actors that appear or go away are added to the lists or taken off them between two updates only.
// 0x10 bytes, as far as is known
class al::ExecuteRequestKeeper
{
public:
    ExecuteRequestKeeper(s32 maxActorNum); // 001DDAC0
    void request(al::LiveActor* actor, ExecuteRequest request); // 00252B14
    void executeAddMovement(); // 001DD9E0
    void executeAddDraw(); // 001DD8F0
    void executeRemoveMovement(); // 001DDA50
    void executeRemoveDraw(); // 001DD984

    al::ExecuteRequestInfo* mAddMovement; // 0
    al::ExecuteRequestInfo* mRemoveMovement; // 4
    al::ExecuteRequestInfo* mAddDraw; // 8
    al::ExecuteRequestInfo* mRemoveDraw; // C
};
