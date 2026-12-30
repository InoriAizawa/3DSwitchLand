#pragma once

#include "Types.hpp"

namespace sead { class Stream; }
namespace sead { class StreamSrc; }
namespace sead { class TextStreamFormat; }

// 0x10 bytes, as far as is known
class sead::Stream
{
public:
    virtual void vf00() {}
    Stream(); // 002F0830
    void setMode(s32 mode); // 002F081C
    void readMemBlock(void* buffer, u32 size); // 0026B1D8
    void readU8(u8* value); // 0026B1FC
    void readS8(s8* value); // 0026B228
    void readU64(u64* value); // 0026B144
    void writeMemBlock(void* buffer, u32 size); // 0025189C
    void writeS8(s8 value); // 0025163C
    void skip(u32 size); // 002F07F8
    void flush(); // 002641D8
    void rewind(); // 002F080C
    void writeU8(u8 value); // 00217144
    void writeU64(u64 value); // 00217114
    void writeS32(s32 value); // 002DA3A8
    void writeU16(u16 value); // 002DA3D4
    void writeS16(s16 value); // 002DA37C
    void readS16(s16* value); // 002D9B94
    void readS32(s32* value); // 002D9BC0
    void readU16(u16* value); // 002D9BEC

    sead::TextStreamFormat* mFormat; // 4
    sead::StreamSrc* mSrc; // 8
    s32 mEndian; // C
};
