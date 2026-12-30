#pragma once

#include "Types.hpp"

struct S_001466F4_0;
class WindowMessageNrvStartPuppet;
class WindowMessageNrvWait;

// 0x8 bytes, as far as is known
struct S_001466F4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

namespace al { u16* findNextPage(u16* string); } // 001DB358

extern WindowMessageNrvStartPuppet sWindowMessageNrvStartPuppet;
extern WindowMessageNrvWait sWindowMessageNrvWait;
