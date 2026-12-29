#pragma once

#include "Library/Nn/FileBaseSetPosition.hpp"
#include "Types.hpp"

namespace nn { namespace fs { class FileInputStream; } }

// 0x18 bytes, as far as is known
class nn::fs::FileInputStream
{
public:
    s32 read(void* buffer, s32 size, s32 a3); // 001ECA00
    void setPosition(s32 unused, s32 positionLow, s32 positionHigh, s32 origin); // 001ECA28
    s64 getSize(); // 0033770C

    u8 unk0[0x4];
    nn::fs::FileBase mFile; // 4
};
