#include "Library/Sead/BinaryStreamFormat.hpp"

#include "Library/Sead/NarcArchiveRes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern void* cEndianConvertU64[2];

u32 sead::BinaryStreamFormat::readMemBlock(sead::StreamSrc* src, u8* buffer, u32 size)
{
    return vcall<s32>(src, 0x0, (s32)buffer, size, size);
}

void sead::BinaryStreamFormat::writeMemBlock(sead::StreamSrc* src, u8* buffer, u32 size)
{
    vcall<void>(src, 0x4, (s32)buffer, size, size);
}

void sead::BinaryStreamFormat::skip(sead::StreamSrc* src, u32 size)
{
    vcall<void>(src, 0x8, size, size);
}

void sead::BinaryStreamFormat::flush(sead::StreamSrc* src)
{

}

s8 sead::BinaryStreamFormat::readS8(sead::StreamSrc* src, s32 endian)
{
    s32 value[1];
    field<u8>(value, 0x0) = 0;
    vcall<void>(src, 0x0, (s32)value, 1);
    return (s8)((s32 (*)(s32))cEndianConvertU8[(sHostEndian ^ endian)])(field<u8>(value, 0x0));
}

u8 sead::BinaryStreamFormat::readU8(sead::StreamSrc* src, s32 endian)
{
    s32 value[1];
    field<u8>(value, 0x0) = 0;
    vcall<void>(src, 0x0, (s32)value, 1);
    return ((s32 (*)(s32))cEndianConvertU8[(sHostEndian ^ endian)])(field<u8>(value, 0x0));
}

void sead::BinaryStreamFormat::rewind(sead::StreamSrc* src)
{
    vcall<void>(src, 0xC);
}

s16 sead::BinaryStreamFormat::readS16(sead::StreamSrc* src, s32 endian)
{
    s32 value[1];
    field<u16>(value, 0x0) = 0;
    vcall<void>(src, 0x0, (s32)value, 2);
    return (s16)((s32 (*)(s32))cEndianConvertU16[(sHostEndian ^ endian)])(field<u16>(value, 0x0));
}

s32 sead::BinaryStreamFormat::readS32(sead::StreamSrc* src, s32 endian)
{
    s32 value;
    value = 0;
    vcall<void>(src, 0x0, (s32)&value, 4);
    return ((s32 (*)(s32))cEndianConvertU32[(sHostEndian ^ endian)])(value);
}

u16 sead::BinaryStreamFormat::readU16(sead::StreamSrc* src, s32 endian)
{
    s32 value[1];
    field<u16>(value, 0x0) = 0;
    vcall<void>(src, 0x0, (s32)value, 2);
    return ((s32 (*)(s32))cEndianConvertU16[(sHostEndian ^ endian)])(field<u16>(value, 0x0));
}

u64 sead::BinaryStreamFormat::readU64(sead::StreamSrc* src, s32 endian)
{
    s32 value[2];
    s64 q1;
    field<s32>(value, 0x0) = 0;
    field<s32>(value, 0x4) = 0;
    vcall<void>(src, 0x0, (s32)value, 8);
    q1 = ((s64 (*)(s32, s32))cEndianConvertU64[(sHostEndian ^ endian)])(field<s32>(value, 0x0), field<s32>(value, 0x4));
    s32 low = (s32)q1;
    s32 high = (s32)(q1 >> 32);
    return join(low, high);
}

void sead::BinaryStreamFormat::writeS8(sead::StreamSrc* src, s32 endian, s8 value)
{
    s32 buffer[1];
    field<s32>(buffer, 0x0) = value;
    u8 byteValue = field<u8>(buffer, 0x0);
    field<u8>(buffer, 0x0) = ((s32 (*)(s32, s32))cEndianConvertU8[(sHostEndian ^ endian)])((u8)byteValue, byteValue);
    vcall<void>(src, 0x4, (s32)buffer, 1);
}

void sead::BinaryStreamFormat::writeU8(sead::StreamSrc* src, s32 endian, u8 value)
{
    s32 buffer[1];
    field<s32>(buffer, 0x0) = value;
    field<u8>(buffer, 0x0) = ((s32 (*)(s32))cEndianConvertU8[(sHostEndian ^ endian)])(field<u8>(buffer, 0x0));
    vcall<void>(src, 0x4, (s32)buffer, 1);
}

void sead::BinaryStreamFormat::writeS16(sead::StreamSrc* src, s32 endian, s16 value)
{
    s32 buffer[1];
    field<s32>(buffer, 0x0) = value;
    field<u16>(buffer, 0x0) = ((s32 (*)(s32))cEndianConvertU16[(sHostEndian ^ endian)])(field<u16>(buffer, 0x0));
    vcall<void>(src, 0x4, (s32)buffer, 2);
}

void sead::BinaryStreamFormat::writeS32(sead::StreamSrc* src, s32 endian, s32 value)
{
    s32 buffer;
    buffer = value;
    buffer = ((s32 (*)(s32))cEndianConvertU32[(sHostEndian ^ endian)])(buffer);
    vcall<void>(src, 0x4, (s32)&buffer, 4);
}

void sead::BinaryStreamFormat::writeU16(sead::StreamSrc* src, s32 endian, u16 value)
{
    s32 buffer[1];
    field<s32>(buffer, 0x0) = value;
    field<u16>(buffer, 0x0) = ((s32 (*)(s32))cEndianConvertU16[(sHostEndian ^ endian)])(field<u16>(buffer, 0x0));
    vcall<void>(src, 0x4, (s32)buffer, 2);
}

void sead::BinaryStreamFormat::writeU64(sead::StreamSrc* src, s32 endian, u64 value)
{
    u64 converted = ((u64 (*)(u64))cEndianConvertU64[(endian ^ sHostEndian)])(value);
    vcall<void>(src, 0x4, (s32)&converted, 8);
}
