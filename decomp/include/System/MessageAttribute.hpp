#pragma once

#include "Types.hpp"

namespace al { class MessageAttribute; }

// 0x8 bytes, as far as is known
class al::MessageAttribute
{
public:
    u8 mType; // 0
    u8 unk1[0x3];
    s32 mOffset; // 4
};
