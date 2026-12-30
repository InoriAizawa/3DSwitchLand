#include "Library/Cfl/CflHiddenDatabase.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseLoad.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabaseWrite.hpp"
#include "Library/Cfl/CflResourceKind.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/HiddenMiiData.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Cfl/ResourcePart.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool cfl::isStoreDataValid(cfl::StoreData* data)
{
    cfl::CharInfo charInfo;
    s32 v = 0;
    if (cfl::calcCrc16(v, data, 0x60) == 0) {
        cfl::unpackCharInfo(&charInfo, data, true, &data->mCreatorName[0]);
        if (!cfl::isCreateIDEmpty(&charInfo.mCreateID) && !cfl::isTemporaryMii(&charInfo.mCreateID)) v = cfl::isCharInfoValid(&charInfo, true);
    }
    return v;
}

// Takes the copy that was made before the last changes.
CflResult cfl::restoreOldDatabase()
{
    CflResult v = cCflResult_NoDatabase;
    if (sIsCflDatabaseMounted && cfl::isFileExist("$CFLDB:/CFL_OldDB.dat")) {
        v = cfl::copyFile("$CFLDB:/CFL_DB.dat", "$CFLDB:/CFL_OldDB.dat", -1);
        if (v == cCflResult_Success) {
            cfl::Manager* manager = cfl::getManager();
            v = cCflResult_NoDatabase;
            manager->mSuspendFlags &= 4;
            if (cfl::isInitialized()) {
                if (cfl::isInitialized()) {
                    cfl::Manager* manager2 = cfl::getManager();
                    if (manager2->mIsBusy) goto L31;
                }
                cfl::Database* sCflDatabase2 = sCflDatabase;
                if (sCflDatabase2) {
                    sCflDatabase2->mLoadCallback = 0;
                    sCflDatabase2->mLoadEndCallback = (s32)&cfl::callLoadCallback;
                    cfl::FileAccessor* sCflDatabaseFile2 = sCflDatabaseFile;
                    sCflDatabaseFile2->mIsWrite = false;
                    sCflDatabaseFile2->mIsFlush = true;
                    cfl::openFile(sCflDatabaseFile2, (s32)&cfl::onDatabaseFileOpened);
                    v = cfl::getResult();
                }
            }
        L31:;
            if (v == cCflResult_Busy) v = cfl::waitAsync();
        }
    }
    return v;
}

CflResult cfl::getHiddenMii(cfl::HiddenMiiData* data, s32 index)
{
    cfl::CharInfo charInfo;
    s32 v = 2;
    if ((u32)index < 0xBB8 && data) {
        v = 1;
        if (cfl::isInitialized()) {
            bool isLoaded = false;
            cfl::HiddenDatabase* sCflHiddenDatabase2 = sCflHiddenDatabase;
            if (cfl::isInitialized()) isLoaded = sCflHiddenDatabase->mIsLoaded;
            if (isLoaded) {
                v = 6;
                cfl::HiddenMiiData* hiddenMiiData = &sCflHiddenDatabase2->mData[index];
                if (cfl::isCreateIDEmpty(&hiddenMiiData->mCreateID)) {
                    v = 8;
                } else if (cfl::isCreateIDEqual(&sCflDatabase->mHiddenEntries[index].mCreateID, &hiddenMiiData->mCreateID)) {
                    cfl::unpackCharInfo(&charInfo, hiddenMiiData, false, NULL);
                    if (cfl::isCharInfoValid(&charInfo, true)) {
                        memcpy(data, hiddenMiiData, 0x54);
                        v = 0;
                    }
                }
            }
        }
    }
    return (CflResult)v;
}

s32 cfl::readResourcePart(void* buffer, CflResourceKind kind, s32 index, cfl::ResourceInfo* resource)
{
    s32 b38[1];
    s32 endOffset;
    cfl::ResourcePart* resourcePart = &resource->mParts[kind];
    s32 v = index;
    s32 size = -1;
    if (resourcePart->mNum > index) {
        bool isOnMemory = false;
        if (cfl::isInitialized()) {
            cfl::ResourceInfo* resourceInfo = (cfl::ResourceInfo*)cfl::isInitialized();
            if (resourceInfo) resourceInfo = &cfl::getManager()->mResource;
            if (resourceInfo) isOnMemory = resourceInfo->mIsOnMemory;
        }
        if (isOnMemory) {
            s32 data = resource->mData;
            s32 offsetTable = resourcePart->mOffset + data;
            s32 v4 = offsetTable + (v << 2);
            field<u8>(b38, 0x0) = field<u8>(v4, 0x0);
            field<u8>(b38, 0x1) = field<u8>(v4, 0x1);
            field<u8>(b38, 0x2) = field<u8>(v4, 0x2);
            field<u8>(b38, 0x3) = field<u8>(v4, 0x3);
            s32 offset = field<s32>(b38, 0x0);
            if (kind != cCflResourceKind_MakeupTexture || !cfl::isHighResolution()) {
                if ((s32)((u32)offset >> 0x16) != 0) {
                    v = size + ((u32)offset >> 0x16);
                    s32 v6 = offsetTable + (v << 2);
                    field<u8>(b38, 0x0) = field<u8>(v6, 0x0);
                    field<u8>(b38, 0x1) = field<u8>(v6, 0x1);
                    field<u8>(b38, 0x2) = field<u8>(v6, 0x2);
                    field<u8>(b38, 0x3) = field<u8>(v6, 0x3);
                    offset = field<s32>(b38, 0x0) & 0x3FFFFF;
                }
                s32 v7 = offsetTable + (v << 2);
                field<u8>(b38, 0x0) = field<u8>(v7, 0x4);
                field<u8>(b38, 0x1) = field<u8>(v7, 0x5);
                field<u8>(b38, 0x2) = field<u8>(v7, 0x6);
                field<u8>(b38, 0x3) = field<u8>(v7, 0x7);
                endOffset = field<s32>(b38, 0x0) & 0x3FFFFF;
            } else {
                field<u8>(b38, 0x0) = field<u8>(v4, 0x4);
                field<u8>(b38, 0x1) = field<u8>(v4, 0x5);
                field<u8>(b38, 0x2) = field<u8>(v4, 0x6);
                field<u8>(b38, 0x3) = field<u8>(v4, 0x7);
                endOffset = field<s32>(b38, 0x0);
            }
            size = endOffset - offset;
            if (buffer) memcpy(buffer, (void*)(data + (resourcePart->mOffset + (resourcePart->mNum << 2) + offset) + 4), size);
        }
    }
    return size;
}
