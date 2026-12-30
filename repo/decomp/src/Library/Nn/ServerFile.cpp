#include "Library/Nn/ServerFile.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/UnitHeap.hpp"
#include "Library/Resource/Resource.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::fs::ServerFile::destroy()
{
    s32 file;
    s32 handle = mHandle;
    if (handle != 0) {
        file = handle;
        nn::fs::ipcCloseFile(&file);
    }
    close();
    sServerFileHeap.free(this);
}

s32 nn::fs::ServerFile::read(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size)
{
    s32 file;
    if (mHandle == 0) nn::err::throwFatalResult((s32)(s32)0xE0A046DA);
    file = mHandle;
    return nn::fs::ipcReadFile(&file, outSize, positionLow, positionHigh, buffer, size);
}

s32 nn::fs::ServerFile::flush()
{
    s32 b14[1];
    s32 file;
    if (mHandle == 0) nn::err::throwFatalResult((s32)(s32)0xE0A046DA);
    file = mHandle;
    return nn::fs::ipcWriteFile(&file, (s32*)b14, 0, 0, b14, 0, ((((s32)this & ~0xFF | 1) & ~0xFF00 | 0 & 0xFF00) & ~0xFF0000 | 0x10000 & 0xFF0000) & 0xFFFFFF | 0);
}

s32 nn::fs::ServerFile::write(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size, bool isFlushed)
{
    s32 file;
    s32 v = (isFlushed << 16 & 0xFF0000 | (((s32)outSize & ~0xFF | isFlushed) & ~0xFF00 | 0 & 0xFF00) & ~0xFF0000) & 0xFFFFFF | 0;
    if (mHandle == 0) nn::err::throwFatalResult((s32)(s32)0xE0A046DA);
    file = mHandle;
    return nn::fs::ipcWriteFile(&file, outSize, positionLow, positionHigh, buffer, size, ((u32)(v << 8) >> 0x18 << 16 & 0xFF0000 | ((positionLow & ~0xFF | (u8)v) & ~0xFF00 | 0 & 0xFF00) & ~0xFF0000) & 0xFFFFFF | 0);
}

void nn::fs::ServerFile::close()
{
    s32 v2;
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, handle);
        mHandle = 0;
    }
}

s32 nn::fs::ipcReadFile(s32* file, s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x84) = positionLow;
    field<s32>(tls(), 0x88) = positionHigh;
    field<s32>(tls(), 0x8C) = size;
    field<s32>(tls(), 0x90) = 0xC | size << 4;
    field<s32>(tls(), 0x94) = (s32)buffer;
    field<s32>(tls(), 0x80) = 0x80200C2;
    s32 result = ::svc<0x32, 0x1>(v2, *file);
    if ((result & (s32)0x80000000) >= 0) {
        *outSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::ipcCloseFile(s32* file)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8080000;
    s32 result = ::svc<0x32, 0x1>(v2, *file);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::ipcGetFileSize(s32* file, s64* outSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8040000;
    s32 result = ::svc<0x32, 0x1>(v2, *file);
    if ((result & (s32)0x80000000) >= 0) {
        copy<2>(outSize, (void*)(tls() + 0x88));
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::ipcWriteFile(s32* file, s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size, s32 flags)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8030102;
    field<s32>(tls(), 0x84) = positionLow;
    field<s32>(tls(), 0x88) = positionHigh;
    field<s32>(tls(), 0x8C) = size;
    field<u8>(tls(), 0x90) = flags;
    field<u8>(tls(), 0x91) = (u32)(flags << 16) >> 0x18;
    field<u8>(tls(), 0x92) = (u32)(flags << 8) >> 0x18;
    field<u8>(tls(), 0x93) = (u32)flags >> 0x18;
    field<s32>(tls(), 0x94) = 0xA | size << 4;
    field<s32>(tls(), 0x98) = (s32)buffer;
    s32 result = ::svc<0x32, 0x1>(v2, *file);
    if ((result & (s32)0x80000000) >= 0) {
        *outSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::ServerFile::getSize(s64* outSize)
{
    s32 file;
    if (mHandle == 0) nn::err::throwFatalResult((s32)(s32)0xE0A046DA);
    file = mHandle;
    return nn::fs::ipcGetFileSize(&file, outSize);
}
