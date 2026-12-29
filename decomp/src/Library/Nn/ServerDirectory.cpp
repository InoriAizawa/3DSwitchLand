#include "Library/Nn/ServerDirectory.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/RomFsArchiveBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::fs::ServerDirectory::destroy()
{
    s32 directory;
    s32 handle = mHandle;
    if (handle != 0) {
        directory = handle;
        nn::fs::ipcCloseDirectory(&directory);
    }
    close();
    sServerDirectoryHeap.free(this);
}

s32 nn::fs::ServerDirectory::read(s32* outNum, nn::fs::DirectoryEntry* entries, s32 num)
{
    s32 directory;
    if (mHandle == 0) nn::err::throwFatalResult((s32)(s32)0xE0A046DA);
    directory = mHandle;
    return nn::fs::ipcReadDirectory(&directory, outNum, entries, num);
}

void nn::fs::ServerDirectory::close()
{
    s32 v2;
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, handle);
        mHandle = 0;
    }
}

s32 nn::fs::ipcReadDirectory(s32* directory, s32* outNum, nn::fs::DirectoryEntry* entries, s32 num)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8010042;
    field<s32>(tls(), 0x84) = num;
    field<s32>(tls(), 0x88) = 0xC | num * 0x228 << 4;
    field<s32>(tls(), 0x8C) = (s32)entries;
    s32 result = ::svc<0x32, 0x1>(v2, *directory);
    if ((result & (s32)0x80000000) >= 0) {
        *outNum = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::ipcCloseDirectory(s32* directory)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8020000;
    s32 result = ::svc<0x32, 0x1>(v2, *directory);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}
