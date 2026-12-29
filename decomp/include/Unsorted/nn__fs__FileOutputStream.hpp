#pragma once

#include "Library/Nn/FileBaseSetPosition.hpp"
#include "Types.hpp"

namespace nn { namespace fs { class FileOutputStream; } }

// 0x18 bytes, as far as is known
class nn::fs::FileOutputStream
{
public:
    u8 unk0[0x4];
    nn::fs::FileBase mFile; // 4
};
