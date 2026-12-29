#include "Library/Cfl/CflDatabaseSave.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseInit.hpp"
#include "Library/Cfl/CflDatabaseLoad.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflHiddenDatabaseWrite.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/CflWrap.hpp"
#include "Library/Cfl/FileFunctionTable.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Cfl/MiiDataOfficial.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Cfl/ResourcePart.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/ExpHeap.hpp"
#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Sead/CalendarTime.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003A7B38[];
extern u8 data_003A80C0[];
extern u8 data_003A80D0[];
extern u8 data_003A80E0[];
extern u8 data_003A80F0[];
extern bool sCflIsRecreating;
extern bool sCflIsAuthorIDSet;
extern s32 data_003EF17C;
extern s32 data_0042457C;
extern s32 data_00424580;
extern s32 data_00424584;
extern s32 data_00424588;
extern s32 data_0042458C;
extern s32 data_00424590;
extern s32 data_00424594;
extern s32 data_004245D0;
extern s32 data_004245E0;
extern s32 sCflRandomSeed;
extern s32 sCflRandomMultiplier;
extern s32 sCflRandomIncrement;

bool cfl::isNumberLetter(s32 letter)
{
    if ((u32)(letter - 0x30) > 9 && (u32)(letter - 0xFF10) > 9 && (u32)(letter - 0x2160) > 9 && (u32)(letter - 0x2170) > 9 && (u32)(letter - 0x2460) > 0x13 && (u32)(letter - 0x2776) > 8) return false;
    return true;
}

s32 cfl::findLetter(const char* string, s32 letter)
{
    s32 i = 0;
    for (;;) {
        s32 string2 = (s8)string[i];
        if (string2 == 0 || string2 == letter) break;
        i++;
    }
    return i;
}

void cfl::convertToTiles(void* out, u8* image, s32 width, s32 height, s32 mipNum, s32 format)
{
    s32 tileY[69];
    s32 nextTileY;
    s32 mipHeight;
    s32 mipIndex;
    field<s32>(tileY, 0x10C) = (s32)out;
    field<s32>(tileY, 0x108) = height;
    field<s32>(tileY, 0x104) = 0;
    s32 pixelSize = format != 0xB ? 2 : 4;
    if (mipNum > 0) {
        do {
            s32 nextOffset = (s32)tileY + 4;
            s32 i = 0;
            s32 j = 64;
            do {
                s32 tileOrder = (i << 3) + (s32)data_003A7B38;
                j--;
                s32 offset = nextOffset;
                nextOffset += 4;
                i++;
                field<s32>(offset, 0x0) = ((7 - field<s32>(tileOrder, 0x4)) * width + field<s32>(tileOrder, 0x0)) * pixelSize;
            } while (j != 0);
            field<s32>(tileY, 0x0) = 0;
            if (field<s32>(tileY, 0x108) > 0) {
                do {
                    s32 tileX = 0;
                    if (width > 0) {
                        s32 rowFromBottom = field<s32>(tileY, 0x108) - field<s32>(tileY, 0x0) - 8;
                        field<s32>(tileY, 0x110) = rowFromBottom;
                        for (;;) {
                            s32 tileOut = (rowFromBottom * width + tileX) * pixelSize + field<s32>(tileY, 0x10C);
                            if (format != 0xB) {
                                s32 offsetPair = (s32)tileY;
                                s32 k = 32;
                                do {
                                    k--;
                                    s32 texelOut = field<s32>(offsetPair, 0x4) + tileOut;
                                    field<u8>(texelOut, 0x0) = *image;
                                    field<u8>(texelOut, 0x1) = image[1];
                                    s32 texelOffset2 = field<s32>(offsetPair, 0x8);
                                    offsetPair += 8;
                                    field<u8>(texelOffset2, tileOut) = image[2];
                                    u8 image2 = image[3];
                                    image = &image[4];
                                    field<u8>(texelOffset2, tileOut + 0x1) = image2;
                                } while (k != 0);
                            } else {
                                s32 offsets = (s32)tileY + 4;
                                u8* pixel = &image[3];
                                s32 m = 64;
                                do {
                                    s32 texelOffset = field<s32>(offsets, 0x0);
                                    offsets += 4;
                                    field<u8>(texelOffset, tileOut) = *pixel;
                                    u8* pixelEnd = pixel;
                                    m--;
                                    field<u8>(texelOffset, tileOut + 0x1) = pixel[-1];
                                    u8 p3 = pixel[-2];
                                    pixel = &pixel[pixelSize];
                                    field<u8>(texelOffset, tileOut + 0x2) = p3;
                                    field<u8>(texelOffset, tileOut + 0x3) = pixelEnd[-3];
                                } while (m != 0);
                                image = &image[pixelSize * 64];
                            }
                            tileX += 8;
                            if (tileX >= width) break;
                            rowFromBottom = field<s32>(tileY, 0x110);
                        }
                    }
                    nextTileY = field<s32>(tileY, 0x0) + 8;
                    mipHeight = field<s32>(tileY, 0x108);
                    field<s32>(tileY, 0x0) = nextTileY;
                } while (nextTileY < mipHeight);
            }
            width >>= 1;
            field<s32>(tileY, 0x108) = field<s32>(tileY, 0x108) >> 1;
            mipIndex = field<s32>(tileY, 0x104) + 1;
            field<s32>(tileY, 0x104) = mipIndex;
        } while (mipIndex < mipNum);
    }
}

CflResult cfl::decryptPack(cfl::UnwrapWork* work, cfl::WrappedPack* pack, s32 packIndex)
{
    s32 b14c[74];
    s32 result = 2;
    s32 indexBefore = packIndex - 1;
    u16 ownIndex = work->mOwnIndex;
    s32 v4 = packIndex;
    if (ownIndex != v4) {
        u8 packNum = work->mPackNum;
        s32 packSlot = ownIndex <= (u32)v4 ? (u16)indexBefore : packIndex;
        if (packSlot < packNum - 1) {
            s32 v6 = packIndex + ((u32)(packIndex >> 0x1F) >> 0x1B);
            s32 flagWord = (s32)((u8*)work + (v6 >> 5) * 4);
            field<s32>(b14c, 0x124) = flagWord;
            s32 v8 = field<s32>(flagWord, 0x14);
            s32 packFlag = lsl(1, packIndex - (v6 & ~0x1F));
            field<s32>(b14c, 0x120) = packFlag;
            field<s32>(flagWord, 0x14) = v8 & ~packFlag;
            u8 numPerPack = work->mNumPerPack;
            u16 ownIndex2 = work->mOwnIndex;
            s32 v11 = packIndex;
            s32 packSlot2 = 0;
            if (ownIndex2 != v11) {
                if (ownIndex2 <= (u32)v11) packIndex = (u16)indexBefore;
                packSlot2 = packIndex;
            }
            result = 0;
            s32 packOut = (numPerPack * 0x60 + 0x18) * packSlot2 + work->mBuffer;
            s32 miiIndex = result;
            u16 miiNum = pack->mNum;
            s32 v16 = 0;
            if (miiNum > v16) {
                do {
                    s32 v17 = miiIndex + ((u32)(miiIndex >> 0x1F) >> 0x1B);
                    s32 isMiiThere = pack->mValidFlags[(v17 >> 5)] & lsl(1, miiIndex - (v17 & ~0x1F));
                    if (isMiiThere != 0) isMiiThere = 1;
                    if (isMiiThere != 0) {
                        cfl::StoreData* storeData = (cfl::StoreData*)(packOut + miiIndex * 0x60 + 0x18);
                        cfl::decryptStoreData(storeData, (u8*)pack + miiIndex * 112 + 0x18);
                        s32 isValid = 0;
                        s32 crc = cfl::calcCrc16(isValid, storeData, 0x60);
                        if (crc == 0) {
                            cfl::unpackCharInfo((cfl::CharInfo*)b14c, storeData, true, &storeData->mCreatorName[0]);
                            bool isIDEmpty = cfl::isCreateIDEmpty((cfl::CreateID*)((s32)b14c + 0x108));
                            if (!isIDEmpty && !cfl::isTemporaryMii((cfl::CreateID*)((s32)b14c + 0x108))) isValid = cfl::isCharInfoValid((cfl::CharInfo*)b14c, true);
                        }
                        if (isValid == 0) {
                            result = 6;
                            return (CflResult)result;
                        }
                    }
                    miiIndex++;
                    miiNum = pack->mNum;
                    v16 = miiIndex;
                } while (miiNum > v16);
                if (result != 0) return (CflResult)result;
            }
            copy<6>((void*)packOut, pack);
            s32 v29 = field<s32>(b14c, 0x124);
            field<s32>(v29, 0x4) = field<s32>(b14c, 0x120) | field<s32>(v29, 0x4);
        }
    }
    return (CflResult)result;
}

void cfl::onHiddenMiisWritten(cfl::FileAccessor* file)
{
    if (cfl::getResult() == cCflResult_FileError) cfl::getManager()->mResult = (CflResult)5;
    file->mState = 0;
    file->mCallback = 0;
    file->mPosition = 0;
    file->mBuffer = NULL;
    file->mBufferSize = 0;
    file->unk10 = 0;
    file->mStep = (s32)&cfl::stepCloseFile;
    cfl::stepCloseFile(file);
}

void cfl::deleteFsFile(cfl::FileAccessor* file)
{

}

s32 cfl::getDefaultMiiNum(cfl::DefaultMiiList* list)
{
    return list->mNum;
}

void cfl::deleteMemoryFile(cfl::MemoryFileAccessor* file)
{

}

void cfl::onNewDatabaseCrcCalculated(cfl::FileAccessor* file, s32 crc)
{
    cfl::Database* sCflDatabase2 = sCflDatabase;
    sCflDatabase2->mCrc = crc;
    u16* hiddenEnd = &sCflHiddenDatabase->mRegisterData[97].mName[9];
    field<s32>(hiddenEnd, 0xA10) = 0;
    field<s32>(hiddenEnd, 0xA18) = -1;
    field<s32>(hiddenEnd, 0xA10) = (s32)cfl::allocate(0x14820, 32);
    cfl::writeFileAsync(file, sCflDatabase2, 0xE4C0, 0, true, (s32)&cfl::clearNextHiddenMiis);
}

s32 cfl::getFsFileSize(cfl::FileAccessor* file, s32* size)
{
    s32 fileSize[3];
    s32 sizeResult = file->mFile.tryGetSize((s64*)fileSize);
    file->mFileResult = sizeResult;
    if ((sizeResult >> 0x1F) + 1 == 0) {
        file->mResult = cCflResult_FileError;
        file->mDetailResult = -0x80;
    } else {
        file->mResult = cCflResult_Success;
        file->mDetailResult = 0;
        *size = field<s32>(fileSize, 0x0);
    }
    return file->mResult;
}

cfl::MiiDataOfficial* cfl::getDefaultMii(cfl::DefaultMiiList* list, s32 index)
{
    return index < 0 || list->mNum <= index ? NULL : (cfl::MiiDataOfficial*)((u8*)list + index * 92 + 0x4);
}

void cfl::setViewport(s32 width, s32 height)
{
    s32 commands[16];
    copy<4>(commands, (void*)data_003A80C0);
    copy<4>((void*)((s32)commands + 16), (void*)data_003A80D0);
    copy<4>((void*)((s32)commands + 32), (void*)data_003A80E0);
    copy<4>((void*)((s32)commands + 0x30), (void*)data_003A80F0);
    s32 halfWidthBits = bits((f32)width * 0.5f);
    s32 halfWidthExponent = halfWidthBits & 0x7FFFFFFF;
    if (halfWidthExponent != 0) halfWidthExponent = (s32)((u32)(halfWidthBits << 1) >> 0x18) - 64;
    field<s32>(commands, 0x0) = halfWidthExponent < 0 ? (s32)((u32)halfWidthBits >> 0x1F << 0x17) : (s32)((u32)(halfWidthBits << 9) >> 16 | halfWidthExponent << 16 | (u32)halfWidthBits >> 0x1F << 0x17);
    s32 halfHeightBits = bits((f32)height * 0.5f);
    s32 halfHeightExponent = halfHeightBits & 0x7FFFFFFF;
    if (halfHeightExponent != 0) halfHeightExponent = (s32)((u32)(halfHeightBits << 1) >> 0x18) - 64;
    field<s32>(commands, 0x8) = halfHeightExponent < 0 ? (s32)((u32)halfHeightBits >> 0x1F << 0x17) : (s32)((u32)(halfHeightBits << 9) >> 16 | halfHeightExponent << 16 | (u32)halfHeightBits >> 0x1F << 0x17);
    s32 invWidthBits = bits(2.0f / (f32)width);
    s32 invWidthExponent = invWidthBits & 0x7FFFFFFF;
    if (invWidthExponent != 0) invWidthExponent = (s32)((u32)(invWidthBits << 1) >> 0x18) - 64;
    field<s32>(commands, 0x10) = (invWidthExponent < 0 ? (s32)((u32)invWidthBits >> 0x1F << 0x1E) : (s32)(invWidthBits & 0x7FFFFF | invWidthExponent << 0x17 | (u32)invWidthBits >> 0x1F << 0x1E)) << 1;
    s32 invHeightBits = bits(2.0f / (f32)height);
    s32 invHeightExponent = invHeightBits & 0x7FFFFFFF;
    if (invHeightExponent != 0) invHeightExponent = (s32)((u32)(invHeightBits << 1) >> 0x18) - 64;
    field<s32>(commands, 0x18) = (invHeightExponent < 0 ? (s32)((u32)invHeightBits >> 0x1F << 0x1E) : (s32)(invHeightBits & 0x7FFFFF | invHeightExponent << 0x17 | (u32)invHeightBits >> 0x1F << 0x1E)) << 1;
    field<s32>(commands, 0x38) = width - 1 | (height - 1) * 0x10000;
    nngxAddCmdlist(commands, 64, true);
}

s32 cfl::getMemoryFileSize(cfl::MemoryFileAccessor* file, s32* size)
{
    *size = file->mMemorySize;
    file->mResult = cCflResult_Success;
    file->mDetailResult = 0;
    return 0;
}

void cfl::onDatabaseFileOpened(cfl::FileAccessor* file)
{
    CflResult result;
    cfl::Database* sCflDatabase2 = sCflDatabase;
    CflResult openResult = cfl::getResult();
    if (openResult == cCflResult_Success) {
        if (cfl::isInitialized()) {
            cfl::getManager()->mIsBusy = true;
            cfl::getManager()->mResult = cCflResult_Busy;
        }
        file->mCallback = (s32)&cfl::onDatabaseRead;
        file->mState = 0;
        file->mBuffer = sCflDatabase2;
        file->mPosition = 0;
        file->mBufferSize = 0xE4C0;
        file->unk10 = 0;
        file->mStep = (s32)&cfl::stepReadFile;
        cfl::stepReadFile(file);
        result = file->mResult;
    } else {
        if (openResult == cCflResult_FileError) {
            if (cfl::getDetailResult() == -2 && !cfl::isFileExist("$CFLDB:/CFL_OldDB.dat") && !sCflIsRecreating) {
                s32 loadCallback = sCflDatabase2->mLoadCallback;
                sCflIsRecreating = true;
                cfl::recreateDatabase(0);
                CflResult recreateResult = cfl::waitAsync();
                if (recreateResult == (CflResult)5 || recreateResult == cCflResult_FileError) cfl::getManager()->mResult = cCflResult_NoDatabase;
                sCflIsRecreating = false;
                sCflDatabase2->mLoadCallback = loadCallback;
            } else {
                cfl::getManager()->mResult = cCflResult_NoDatabase;
                cfl::suspend(1);
            }
        }
        result = (CflResult)58580;
        s32 loadEndCallback = field<s32>(sCflDatabase2, result);
        if (loadEndCallback != 0) ((void (*)(s32, s32))loadEndCallback)((s32)file, 0);
    }
}

void cfl::onResourceHeaderRead(cfl::FileAccessor* file)
{
    cfl::ResourceInfo* resourceInfo;
    if (!cfl::isInitialized()) {
        resourceInfo = NULL;
    } else {
        resourceInfo = &cfl::getManager()->mResource;
    }
    if (cfl::getResult() == cCflResult_Success) {
        void* headerBuffer = resourceInfo->mHeaderBuffer;
        resourceInfo->mVersion = field<u16>(headerBuffer, 0x2);
        void* partBuffer = cfl::allocate(32, 32);
        resourceInfo->mPartBuffer = partBuffer;
        resourceInfo->mPartIndex = 0;
        cfl::readFileAsync(file, partBuffer, 32, field<s32>(headerBuffer, 0x4), (s32)&cfl::onResourcePartRead);
        return;
    }
    cfl::suspend(2);
    cfl::deallocate(resourceInfo->mHeaderBuffer);
    resourceInfo->mHeaderBuffer = NULL;
    cfl::deallocate(resourceInfo->mPartBuffer);
    resourceInfo->mPartBuffer = NULL;
    cfl::closeFileAsync(file, (s32)&cfl::finalizeAfterClose);
}

void cfl::onResourcePartRead(cfl::FileAccessor* file)
{
    cfl::ResourceInfo* resourceInfo;
    if (!cfl::isInitialized()) {
        resourceInfo = NULL;
    } else {
        resourceInfo = &cfl::getManager()->mResource;
    }
    if (cfl::getResult() == cCflResult_Success) {
        u8 partIndex = resourceInfo->mPartIndex;
        void* partBuffer = resourceInfo->mPartBuffer;
        s32 partOffset = (s32)((u8*)resourceInfo->mHeaderBuffer + partIndex * 4 + 0x4);
        cfl::ResourcePart* resourcePart = &resourceInfo->mParts[partIndex];
        resourcePart->mNum = field<u16>(partBuffer, 0x0);
        field<u16>(resourcePart, 0x2) = field<u16>(partBuffer, 0x2);
        resourcePart->mOffset = field<s32>(partOffset, 0x0) + 4;
        s32 nextPartIndex = (u8)(resourceInfo->mPartIndex + 1);
        resourceInfo->mPartIndex = nextPartIndex;
        if ((u32)nextPartIndex < 0x14) {
            cfl::readFileAsync(file, resourceInfo->mPartBuffer, 32, field<s32>(partOffset, 0x4), (s32)&cfl::onResourcePartRead);
            return;
        }
    } else {
        cfl::suspend(2);
    }
    cfl::deallocate(resourceInfo->mHeaderBuffer);
    resourceInfo->mHeaderBuffer = NULL;
    cfl::deallocate(resourceInfo->mPartBuffer);
    resourceInfo->mPartBuffer = NULL;
    cfl::closeFileAsync(file, 0);
}

cfl::FileAccessor* cfl::createFsFile(void* work, s32 workSize)
{
    void* p = cfl::allocateWork((void**)work, (s32*)workSize, 0x14C);
    field<u8>(p, 0x11) = 0;
    return (cfl::FileAccessor*)p;
}

cfl::MemoryFileAccessor* cfl::createMemoryFile(void* work, s32 workSize)
{
    void* file = cfl::allocateWork((void**)work, (s32*)workSize, 0x138);
    field<u8>(file, 0x11) = 0;
    field<s32>(file, 0x130) = 0;
    field<s32>(file, 0x134) = 0x4BD20;
    return (cfl::MemoryFileAccessor*)file;
}

void cfl::startDatabaseCrc(cfl::FileAccessor* file, s32 callback)
{
    cfl::Database* sCflDatabase2 = sCflDatabase;
    if (cfl::isInitialized()) {
        cfl::Manager* manager = cfl::getManager();
        if (manager->mIsBusy) goto L17;
    }
    if (cfl::isInitialized()) {
        cfl::getManager()->mIsBusy = true;
        cfl::getManager()->mResult = cCflResult_Busy;
    }
L17:;
    sCflDatabase2->mCrc = 0;
    sCflDatabase2->mCrcData = (u8*)sCflDatabase2;
    sCflDatabase2->mCrcSize = 0xC820;
    sCflDatabase2->mCrcOffset = 0;
    sCflDatabase2->mCurrentCrc = 0;
    sCflDatabase2->mCrcCallback = callback;
    sCflDatabase2->mCrcFile = file;
    cfl::stepDatabaseCrc();
}

void cfl::initManager(void* work, s32 workSize)
{
    nn::fnd::DateTimeParameters dateTimeParameters;
    nn::fnd::DateTime now;
    void* b24;
    s32 b20;
    s64 q1;
    b24 = work;
    b20 = workSize;
    if (!sCflIsAuthorIDSet) {
        sCflIsAuthorIDSet = true;
        (s32&)sCflAuthorID = 0;
        data_004245E0 = 0;
        q1 = nn::cfg::getTransferableIdWithoutUniqueId();
        u64 v = (s32)q1;
        s32 v2 = (s32)(q1 >> 32);
        (s32&)sCflAuthorID = v;
        data_004245E0 = v2;
        nn::fnd::DateTime::getNow(&now);
        nn::fnd::DateTime::getParameters(&dateTimeParameters, &now);
        s8 hour = dateTimeParameters.mHour;
        s8 minute = dateTimeParameters.mMinute;
        s8 second = dateTimeParameters.mSecond;
        s32 dayNum = nn::fnd::convertDateToDays(dateTimeParameters.mYear, dateTimeParameters.mMonth, dateTimeParameters.mDay);
        sCflRandomSeed = second + ((minute + ((hour + dayNum * 0x18) * 0xF << 2)) * 0xF << 2);
        sCflRandomMultiplier = 0x5D588B65;
        sCflRandomIncrement = 0x269EC3;
    }
    sCflLastResult = cCflResult_NotInitialized;
    sCflLastDetailResult = 0;
    sCflLastSuspendFlags = 0;
    s32 v5 = (s32)b24;
    s32 alignment = -v5 & 0x1F;
    b20 = b20 - (alignment + 0xE0);
    b24 = (void*)(alignment + v5 + 0xE0);
    __aeabi_memclr((void*)(v5 + alignment), 0xE0);
    __aeabi_memclr(b24, b20);
    field<s32>(v5, alignment + 0xC8) = 0;
    field<s32>(v5, alignment + 0xCC) = 0;
    field<s32>(v5, alignment + 0xD0) = 0;
    field<s32>(v5, alignment + 0xD4) = 0;
    field<s32>(v5, alignment + 0xC4) = 0;
    sCflManager = (cfl::Manager*)(v5 + alignment);
    cfl::setDrawEndCallback(0);
    cfl::setAsyncCallback(0);
    cfl::setBusy(false);
    cfl::clearResourceInfo();
    cfl::initResourceFile(&b24, &b20);
    cfl::initDatabase(&b24, &b20);
    cfl::resetCoordinate();
    s32 v20 = (s32)b24;
    s32 v21 = b20;
    s32 heapAlignment = -v20 & 0x1F;
    s32 v23 = heapAlignment + v21 - 32;
    b20 = v21 - v23;
    b24 = (void*)(v23 + v20);
    __aeabi_memclr((void*)(v20 + heapAlignment), v21 - 32);
    if ((data_003EF17C & 1) == 0 && __cxa_guard_acquire((s32*)&data_003EF17C)) {
        data_00424580 = 0;
        data_00424584 = 0;
        data_00424588 = 0;
        data_0042458C = 0;
        data_00424590 = 0;
        data_00424594 = 0;
        data_0042457C = (s32)data_003D7EE0;
        data_004245D0 = 0;
    }
    ((nn::fnd::ExpHeap*)&data_0042457C)->initialize(v20 + heapAlignment, v21 - 32, 0x100);
    field<s32>(v5, alignment) = (s32)&data_0042457C;
}

void cfl::onResourceSizeRead(cfl::FileAccessor* file)
{
    cfl::ResourceInfo* resourceInfo;
    if (cfl::getResult() != cCflResult_Success) {
        cfl::closeFileAsync(file, (s32)&cfl::finalizeAfterClose);
        return;
    }
    if (!cfl::isInitialized()) {
        resourceInfo = NULL;
    } else {
        resourceInfo = &cfl::getManager()->mResource;
    }
    void* headerBuffer = cfl::allocate(0x100, 32);
    resourceInfo->mHeaderBuffer = headerBuffer;
    cfl::readFileAsync(file, headerBuffer, 0x100, 0, (s32)&cfl::onResourceHeaderRead);
}

void cfl::onDatabaseRecreated(cfl::FileAccessor* file)
{
    CflResult result = cfl::getResult();
    if (result != cCflResult_Success && result != cCflResult_Busy) {
        s32 fileResult = file->mFileResult;
        if ((s32)((u32)fileResult >> 0x1F) != 0) nn::applet::handleFailedResult(fileResult);
    }
    s32 recreateCallback = sCflDatabase->mRecreateCallback;
    if (recreateCallback == 0) return;
    ((void (*)())recreateCallback)();
}

void cfl::deleteOldFile()
{
    cfl::FileAccessor* sCflDatabaseFile2 = sCflDatabaseFile;
    sCflDatabaseFile2->mIsWrite = true;
    sCflDatabaseFile2->mIsFlush = true;
    if (cfl::getResult() != cCflResult_Success) {
        s32 recreateEndCallback = sCflDatabase->mRecreateEndCallback;
        if (recreateEndCallback == 0) return;
        ((void (*)(s32, s32))recreateEndCallback)((s32)sCflDatabaseFile2, 0);
        return;
    }
    if (cfl::isInitialized()) {
        cfl::getManager()->mIsBusy = true;
        cfl::getManager()->mResult = cCflResult_Busy;
    }
    sCflDatabaseFile2->mState = 0;
    sCflDatabaseFile2->mCallback = (s32)&cfl::onOldFileDeleted;
    sCflDatabaseFile2->mPosition = 0;
    sCflDatabaseFile2->mBuffer = NULL;
    sCflDatabaseFile2->mBufferSize = 0;
    sCflDatabaseFile2->unk10 = 0;
    sCflDatabaseFile2->mStep = (s32)&cfl::stepDeleteFile;
    cfl::stepDeleteFile(sCflDatabaseFile2);
}

void cfl::onOldFileDeleted(cfl::FileAccessor* file)
{
    if (cfl::getResult() == cCflResult_Success) {
        cfl::openFile(file, (s32)&cfl::onNewFileOpened);
        return;
    }
    s32 recreateEndCallback = sCflDatabase->mRecreateEndCallback;
    if (recreateEndCallback == 0) return;
    ((void (*)(s32, s32))recreateEndCallback)((s32)file, 0);
}

void cfl::onSaveCrcCalculated(cfl::FileAccessor* file, s32 crc)
{
    cfl::Database* sCflDatabase2 = sCflDatabase;
    sCflDatabase2->mCrc = crc;
    if (sCflDatabase2->mSaveKind != 2) {
        cfl::openFile(file, (s32)&cfl::onSaveFileOpened);
        return;
    }
    cfl::writeFileAsync(file, sCflDatabase2, 0xC820, 0, true, (s32)&cfl::onDatabaseWritten);
}

s32 cfl::createFsDirectory(cfl::FileAccessor* file, const char* path)
{
    s32 widePath[135];
    s32 detailResult;
    s32 pathLength = cfl::getStringLength(path);
    s32 slashIndex = cfl::findLetter(path, 0x2F);
    s32 v4 = slashIndex;
    s32 v5 = pathLength;
    if (v4 != v5) {
        v4 = slashIndex;
        v5 = pathLength - 1;
    }
    if (v4 != v5) {
        cfl::createParentDirectories(path);
        nn::fs::checkInitialized();
        mbstowcs((const char16*)widePath, &file->mPath[0], 0x10E);
        s32 createResult = nn::fs::createDirectory((const char16*)widePath);
        if ((createResult >> 0x1F) + 1 == 0 && (s32)((u32)(createResult & 0x3FC00) >> 0xA) == 0x11) {
        }
        file->mFileResult = createResult;
        if ((createResult >> 0x1F) + 1 == 0) {
            if ((s32)((u32)(createResult & 0x3FC00) >> 0xA) == 0x11 && (createResult & 0x3FF) >= 0xB4 && (createResult & 0x3FF) <= 0xC7) {
                detailResult = -1;
                file->mResult = cCflResult_Success;
            } else {
                file->mResult = cCflResult_FileError;
                detailResult = -0x80;
            }
            file->mDetailResult = detailResult;
            return file->mResult;
        }
    }
    file->mResult = cCflResult_Success;
    file->mDetailResult = 0;
    return file->mResult;
}

void cfl::callLoadCallback()
{
    s32 loadCallback = sCflDatabase->mLoadCallback;
    if (loadCallback == 0) return;
    ((void (*)())loadCallback)();
}

void cfl::callSaveCallback()
{
    s32 saveCallback = sCflDatabase->mSaveCallback;
    if (saveCallback == 0) return;
    ((void (*)())saveCallback)();
}

s32 cfl::createMemoryDirectory(cfl::MemoryFileAccessor* file, const char* path)
{
    file->mResult = cCflResult_Success;
    file->mDetailResult = 0;
    return 0;
}

void cfl::ignoreCallback()
{

}

void cfl::callDirectoryCallback()
{
    s32 directoryCallback = sCflDatabase->mDirectoryCallback;
    if (directoryCallback == 0) return;
    ((void (*)())directoryCallback)();
}

// Creates the file when it is to be written and isn't there yet.
void cfl::stepOpenFile(cfl::FileAccessor* file)
{
    s32 closeCallResult;
    s32 openCallResult;
    s32 createCallResult;
    s32 isOpened;
    for (;;) {
        s32 state = file->mState;
        if (state != 0) {
            if (state != 1) {
                if (state == 2) {
                    file->mState = 3;
                    file->mIsOpen = false;
                    if (!file->mFunctions->mOpen) {
                        openCallResult = 3;
                    } else {
                        openCallResult = vcall<s32>(file, 0x10);
                    }
                    file->mResult = (CflResult)openCallResult;
                    if (openCallResult != 0xA) continue;
                    goto L58;
                }
                if (state == 3) {
                    s32 detailResult = file->mDetailResult;
                    if (detailResult != -2) {
                        if (detailResult == 0) {
                            isOpened = 1;
                            goto L4F;
                        }
                    } else if (file->mIsWrite) {
                        file->mState = 4;
                        if (!file->mFunctions->mCreateFile) {
                            createCallResult = 3;
                        } else {
                            createCallResult = vcall<s32>(file, 0x8, 0x4BD20);
                        }
                        file->mResult = (CflResult)createCallResult;
                        if (createCallResult != 0xA) continue;
                        goto L58;
                    }
                    isOpened = 0;
                L4F:;
                    file->mIsOpen = isOpened;
                    break;
                }
                if (state != 4) goto L58;
                file->mState = 5;
                if (file->mResult != cCflResult_Success) break;
            } else if (file->mResult != cCflResult_Success) {
                break;
            }
            file->mState = 2;
            continue;
        }
        if (!file->mIsOpen) {
            file->mState = 2;
            file->mResult = cCflResult_Success;
            continue;
        }
        file->mState = 1;
        if (!file->mFunctions->mClose) {
            closeCallResult = 3;
        } else {
            closeCallResult = vcall<s32>(file, 0x14);
        }
        file->mResult = (CflResult)closeCallResult;
        if (closeCallResult != 0xA) continue;
    L58:;
        if (0 != 0) break;
        return;
    }
    CflResult result = file->mResult;
    if (result == cCflResult_Busy) return;
    s32 detailResult2 = file->mDetailResult;
    cfl::getManager()->mIsBusy = false;
    cfl::Manager* manager = cfl::getManager();
    CflResult result2 = manager->mResult;
    if (result2 == cCflResult_Success || result2 == cCflResult_Busy) {
        cfl::getManager()->mResult = result;
        cfl::getManager()->mDetailResult = detailResult2;
    }
    s32 callback = file->mCallback;
    if (callback == 0) return;
    ((void (*)(s32, s32))callback)((s32)file, file->mDetailResult);
}
