#pragma once

#include "Types.hpp"

namespace nn { namespace gxlow { class Command; } }

// 0x20 bytes, as far as is known
class nn::gxlow::Command
{
public:
    u8 mType; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3; // 3
    s32 mArgs[7]; // 4
};
