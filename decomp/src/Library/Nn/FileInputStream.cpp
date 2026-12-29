#include "Library/Nn/FileInputStream.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/ServerArchive.hpp"
#include "Library/Rail/RailRiderIsReachedStart.hpp"
#include "System/PhotoArchiveSdmcParts.hpp"
#include "Types.hpp"

bool nn::fs::IsSdmcWritable()
{
    s32 session;
    bool isWritable;
    session = nn::fs::getUserSession();
    s32 result = nn::fs::ipcIsSdmcWritable(&session, &isWritable);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    return isWritable;
}

s32 nn::fs::FileInputStream::read(void* buffer, s32 size, s32 a3)
{
    s32 readSize;
    readSize = a3;
    s32 v = mFile.tryRead(&readSize, buffer, size);
    if ((s32)((u32)v >> 0x1F) != 0) nn::err::throwFatalResult(v);
    return readSize;
}

void nn::fs::FileInputStream::setPosition(s32 unused, s32 positionLow, s32 positionHigh, s32 origin)
{
    s32 result = mFile.trySetPosition(positionHigh, positionLow, positionHigh, origin);
    if ((s32)((u32)result >> 0x1F) == 0) return;
    nn::err::throwFatalResult(result);
}
