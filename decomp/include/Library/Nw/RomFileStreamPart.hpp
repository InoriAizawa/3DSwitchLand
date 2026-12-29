#pragma once

#include "Library/Nw/RomFileStream.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class RomFileStream; } } }

// A part of a file of the ROM, read as a stream of its own.
// 0x44 bytes, as far as is known
class nw::snd::internal::RomFileStream : public nw::ut::RomFileStream
{
public:
    RomFileStream();
    virtual s32 read(void* buffer, u32 size); // 00297EC4 v24
    virtual void seek(s32 offset, s32 origin); // 002BB508 v40

    s32 mStartOffset; // 3C
    s32 mLength; // 40
};
