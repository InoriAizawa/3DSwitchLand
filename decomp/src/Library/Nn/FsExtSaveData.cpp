#include "Library/Nn/FsExtSaveData.hpp"

#include "Library/Nn/ExtSaveDataPath.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/ServerArchive.hpp"
#include "Library/Nn/UnitHeap.hpp"
#include "Library/Resource/Resource.hpp"
#include "Raw.hpp"
#include "System/PhotoArchiveSdmcParts.hpp"
#include "Types.hpp"

s32 nn::fs::openSharedExtSaveData(void** outArchive, nn::fs::ExtSaveDataPath* path)
{
    s32 closeSession;
    s32 session;
    s32 archiveHandle[2];
    session = sFsSession;
    s32 result = nn::fs::ipcOpenArchive(&session, (s32*)archiveHandle, 7, 2, path, 0xC);
    if ((s32)((u32)result >> 0x1F) == 0) {
        s32 handleLow = archiveHandle[0];
        s32 handleHigh = archiveHandle[1];
        s32 sFsSession2 = sFsSession;
        void* serverArchive = sServerArchiveHeap.alloc();
        if (serverArchive) {
            field<s32>(serverArchive, 0x0) = (s32)data_003D7DD8;
            field<s32>(serverArchive, 0x4) = sFsSession2;
            field<s32>(serverArchive, 0x8) = handleLow;
            field<s32>(serverArchive, 0xC) = handleHigh;
        }
        *outArchive = serverArchive;
        s32 allocResult = (s32)(!serverArchive ? (void*)(s32)0xD8604659 : NULL);
        if ((s32)((u32)allocResult >> 0x1F) == 0) return 0;
        s32 archiveHandle4 = archiveHandle[0];
        s32 archiveHandle5 = archiveHandle[1];
        closeSession = sFsSession;
        nn::fs::ipcCloseArchive(&closeSession, 0, archiveHandle4, archiveHandle5);
        result = allocResult;
    }
    return result;
}
