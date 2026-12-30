#pragma once

#include "Library/Sead/RamStreamSrc.hpp"
#include "Library/Sead/Stream.hpp"
#include "Types.hpp"

namespace sead { class RamWriteStream; }

// 0x20 bytes, as far as is known
class sead::RamWriteStream : public sead::Stream
{
public:
    RamWriteStream(void* buffer, u32 size, s32 mode); // 0026446C

    sead::RamStreamSrc mRamSrc; // 10
};
