#pragma once

#include "Types.hpp"

class BunbunBattleParam;
struct S_C_003C9D0C_18;
struct S_C_003C9D0C_24_0;
struct S_C_003C9D0C_24_4;
struct S_C_003C9D0C_24_8;
struct S_C_003C9D0C_24_C;
namespace al { class ActorParamMove; }

// 0x10 bytes, as far as is known
class BunbunBattleParam
{
public:
    s32* mMaxLife; // 0
    s32* mWaitTime; // 4
    s32* mTiredTime; // 8
    al::ActorParamMove* mStopMove; // C
};

// 0x4 bytes, as far as is known
struct S_C_003C9D0C_18
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003C9D0C_24_0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C9D0C_24_4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C9D0C_24_8
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_C_003C9D0C_24_C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};
