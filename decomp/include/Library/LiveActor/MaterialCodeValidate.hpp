#pragma once

#include "Types.hpp"

struct S_001DEC60;
namespace al { class LiveActor; }

// 0x5d bytes, as far as is known
struct S_001DEC60
{
    u8 unk0[0x5c];
    u8 unk5C; // 5C
};

namespace al { void validateMaterialCode(al::LiveActor* actor); } // 001DEC60
