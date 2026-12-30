#pragma once

#include "Library/Sead/RamStreamSrc.hpp"
#include "Library/Sead/Stream.hpp"
#include "Types.hpp"

namespace sead { class RamReadStream; }

// 0x20 bytes, as far as is known
class sead::RamReadStream : public sead::Stream
{
public:
    virtual void vf00() {}
    RamReadStream(void* buffer, u32 size, s32 mode); // 002DC5C0

    sead::RamStreamSrc mRamSrc; // 10
};
