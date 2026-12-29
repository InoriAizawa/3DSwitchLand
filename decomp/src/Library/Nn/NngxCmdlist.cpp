#include "Library/Nn/NngxCmdlist.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/StringCompare.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandListCallback.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxLowRequest.hpp"
#include "Library/Nn/Gxlow.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Resource/ByamlHashIter.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Sead/SafeStringCompare.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern s32 sGlError;

bool isValidByamlStringTable(u32* table)
{
    if ((u8)*table == 0xC2) {
        s32 stringNum = *table >> 8;
        if (stringNum > 0) {
            s32 orderIndex = stringNum & 1;
            s32 firstPairIndex = orderIndex + 1;
            for (s32 i = 1; i < firstPairIndex; i++) {
                if (field<u8>(table, table[i + 1] - 0x1) != 0) return false;
            }
            s32 pairIndex = firstPairIndex;
            if (firstPairIndex < stringNum + 1) {
                do {
                    if (field<u8>(table, table[pairIndex + 1] - 0x1) != 0 || field<u8>(table, table[pairIndex + 2] - 0x1) != 0) return false;
                    pairIndex += 2;
                } while (pairIndex < stringNum + 1);
            }
            if (stringNum <= 0) {
                orderIndex = 0;
            } else {
                for (s32 j = 0; j < orderIndex; j++) {
                    if (table[j + 1] >= table[j + 2]) return false;
                }
            }
            while (orderIndex < stringNum) {
                u32* offsets = &table[orderIndex + 1];
                u32 nextOffset = offsets[1];
                if (table[orderIndex + 1] >= nextOffset || nextOffset >= offsets[2]) return false;
                orderIndex += 2;
            }
            if ((s32)table[1] == (stringNum << 2) + 8) {
                for (s32 k = 0; stringNum - 1 > k; k++) {
                    if (strcmp((const char*)((u8*)table + table[k + 1]), (const char*)((u8*)table + table[k + 2])) > 0) return false;
                }
                return true;
            }
        }
    }
    return false;
}

void nngxDeleteCmdlists(s32 num, s32* cmdlists)
{
    s32 id;
    for (s32 i = 0; i < num; i++) {
        s32 listId = cmdlists[i];
        if (listId != 0) {
            nngx::CommandList* previousList = NULL;
            nngx::CommandList* list = sCommandLists[(listId & 0x1F)];
            if (list) {
                for (;;) {
                    id = list->mId;
                    if ((u32)id >= (u32)listId) break;
                    previousList = list;
                    list = list->mNext;
                    if (!list) goto L47;
                }
                if (list && id == listId) {
                    if (sRunningCommandList == list) {
                        sRunningCommandList = NULL;
                        sIsCommandListRunning = false;
                    }
                    if (sBoundCommandList == list) {
                        sCommandBufferEnd = NULL;
                        sCommandPointer = NULL;
                        sBoundCommandList = NULL;
                    }
                    u8* buffer = list->mBuffer;
                    if (buffer) {
                        void* deallocator = sNngxDeallocator;
                        if (deallocator) ((void (*)(s32, s32, s32, s32))deallocator)(0x10000, 0x105, list->mId, (s32)buffer);
                    }
                    s32 deletedId = cmdlists[i];
                    if ((u32)deletedId < (u32)sNextCommandListId) sNextCommandListId = deletedId;
                    if (previousList) {
                        previousList->mNext = list->mNext;
                    } else {
                        s32* bucket = &sDisplayWidths[(deletedId & 0x1F)];
                        bucket[7] = field<s32>(bucket[7], 0x38);
                    }
                    void* listDeallocator = sNngxDeallocator;
                    if (listDeallocator) ((void (*)(s32, s32, s32, s32))listDeallocator)(0x10000, 0x100, 0, (s32)list);
                }
            }
        }
    L47:;
    }
}

// Starts as many requests of the running list as the graphics chip may have waiting.
void nngx::runNextRequest()
{
    s32 args9;
    s32 v13;
    s32 args10;
    s32 args;
    s32 fillFlags;
    s32 fillSize;
    s32 fillStart;
    s32 fillValue;
    s32 transferSizeOut;
    s32 transferSizeIn;
    s32 transferFlags;
    s32 widthOut;
    s32 widthIn;
    s32 v9;
    if (sIsCommandListStopped != 1) {
        nngx::CommandList* list = sRunningCommandList;
        s32 startedRequestNum = list->mStartedRequestNum;
        while (startedRequestNum < list->mRequestNum) {
            if (list->mRunRequestNum + sMaxPendingRequestNum <= startedRequestNum) break;
            nngx::CommandRequest* commandRequest = &list->mRequests[startedRequestNum];
            switch (commandRequest->mType) {
            case cCommandRequestType_Dma:
                nn::gxlow::requestDma(commandRequest->mArgs[1], commandRequest->mArgs[0], commandRequest->mArgs[2], 1 & ~commandRequest->mArgs[3]);
                break;
            case cCommandRequestType_Draw:
                args = commandRequest->mArgs[2];
                nn::gxlow::requestCommandList(commandRequest->mArgs[0], commandRequest->mArgs[1], 1 & ~((u32)args >> 2), args & 1);
                break;
            case cCommandRequestType_MemoryFill:
                fillFlags = commandRequest->mArgs[5];
                fillValue = commandRequest->mArgs[3];
                fillSize = commandRequest->mArgs[2];
                fillStart = commandRequest->mArgs[0];
                nn::gxlow::requestMemoryFill(fillStart, (fillSize & 0x7FFFFF) + fillStart, commandRequest->mArgs[1], 0x300 & (u32)fillSize >> 0xF | 1, fillValue, (fillFlags & 0x7FFFFF) + fillValue, commandRequest->mArgs[4], 0x300 & (u32)fillFlags >> 0xF | 1);
                break;
            case cCommandRequestType_DisplayTransfer:
                transferSizeOut = commandRequest->mArgs[3];
                transferSizeIn = commandRequest->mArgs[2];
                transferFlags = commandRequest->mArgs[4];
                widthOut = (u16)transferSizeOut;
                widthIn = (u16)transferSizeIn;
                if ((u32)widthOut >= (u32)widthIn) {
                    widthOut = (u32)transferSizeOut >> 16;
                    widthIn = (u32)transferSizeIn >> 16;
                }
                v9 = 0 | (u32)(transferFlags << 0x19) >> 0x1F;
                nn::gxlow::requestDisplayTransfer(commandRequest->mArgs[0], (u16)transferSizeIn, (u32)transferSizeIn >> 16, commandRequest->mArgs[1], (u16)transferSizeOut, (u32)transferSizeOut >> 16, (((((((u32)widthOut >= (u32)widthIn ? v9 & ~4 : v9 | 4) & ~0x700 | 0x700 & transferFlags << 8) & ~0x7000 | 0x7000 & transferFlags << 9) & ~0x3000000 | 0x3000000 & transferFlags << 0x11) & ~0x10000 | 0x10000 & transferFlags << 7) & ~2 | 2 & (u32)transferFlags >> 9) & ~32 | 32 & (u32)transferFlags >> 6);
                break;
            case cCommandRequestType_TextureCopy:
                args9 = commandRequest->mArgs[3];
                if ((u16)args9 == 0) {
                    s32 v12 = commandRequest->mArgs[4] << 16;
                    if ((s32)((u32)v12 >> 16) == 0) {
                        v13 = 0;
                        goto L7C;
                    }
                }
                v13 = 4;
            L7C:;
                args10 = commandRequest->mArgs[4];
                nn::gxlow::requestTextureCopy(commandRequest->mArgs[0], commandRequest->mArgs[1], commandRequest->mArgs[2], (u32)args9 >> 16, (u16)args9, (u32)args10 >> 16, (u16)args10, v13 | 8);
                break;
            default:
                break;
            }
            startedRequestNum = list->mStartedRequestNum + 1;
            list->mStartedRequestNum = startedRequestNum;
            if (commandRequest->mStopsList == 1) {
                sIsCommandListStopped = true;
                break;
            }
        }
    }
}

void nngxSplitDrawCmdlist()
{
    nngx::CommandList* list = sBoundCommandList;
    u32* endCommands = sCommandPointer;
    s32 usedSize = (s32)((u8*)endCommands + -(s32)list->mBuffer);
    list->mUsedBufferSize = usedSize;
    if ((usedSize & 8) != 0) {
        list->mUsedBufferSize = usedSize + 0x18;
    } else {
        list->mUsedBufferSize = usedSize + 32;
        if (endCommands < sCommandBufferEnd) {
            *endCommands = 0;
            endCommands[1] = 0x8025E;
            sCommandPointer = &endCommands[2];
        }
    }
    u32* lastCommands = sCommandPointer;
    if (lastCommands < sCommandBufferEnd) {
        *lastCommands = 1;
        lastCommands[1] = 0xF0111;
        lastCommands = &lastCommands[2];
        sCommandPointer = lastCommands;
    }
    if (lastCommands < sCommandBufferEnd) {
        *lastCommands = 1;
        lastCommands[1] = 0xF0110;
        lastCommands = &lastCommands[2];
        sCommandPointer = lastCommands;
    }
    if (lastCommands < sCommandBufferEnd) {
        *lastCommands = 0x12345678;
        lastCommands[1] = 0xF0010;
        sCommandPointer = &lastCommands[2];
    }
    nngx::CommandRequest* commandRequest = &list->mRequests[list->mRequestNum];
    commandRequest->mType = cCommandRequestType_Draw;
    commandRequest->mArgs[0] = (s32)&list->mBuffer[list->mSplitOffset];
    commandRequest->mArgs[1] = list->mUsedBufferSize - list->mSplitOffset;
    s32 drawFlags = commandRequest->mArgs[2] & ~2;
    commandRequest->mArgs[2] = drawFlags;
    if (list->mFlushesOnDraw) commandRequest->mArgs[2] = drawFlags | 1;
    list->mSplitOffset = list->mUsedBufferSize;
    nn::gxlow::disableInterrupts();
    list->mRequestNum++;
    if (sRunningCommandList == list && sIsCommandListRunning && !sIsCommandListBusy) {
        sIsCommandListBusy = true;
        nngx::runNextRequest();
    }
    nn::gxlow::enableInterrupts();
}

void nngx::writeHwRegs(u32 address, void* data, u32 size)
{
    nn::gxlow::ipcWriteHwRegs(address, data, size);
}

s32 glGetError()
{
    s32 error = sGlError;
    sGlError = 0;
    return error;
}

const char* al::ByamlStringTableIter::getString(s32 index)
{
    u32* table = mTable;
    return (const char*)((u8*)table + table[index + 1]);
}

bool al::ByamlIter::getByamlDataByIndex(al::ByamlData* data, s32 index)
{
    al::ByamlHashIter byamlHashIter;
    al::ByamlArrayIter byamlArrayIter;
    u8* rootNode = mRootNode;
    if (rootNode) {
        u8 nodeType = *rootNode;
        if (nodeType == 0xC0) {
            byamlArrayIter.mData = (u32*)rootNode;
            return byamlArrayIter.getDataByIndex(data, index);
        }
        if (nodeType == 0xC1) {
            byamlHashIter.mData = (u32*)rootNode;
            return byamlHashIter.getDataByIndex(data, index);
        }
    }
    return false;
}

// Looks the key up in the file's key table, then its place there in the node's pairs.
bool al::ByamlIter::getByamlDataByKey(al::ByamlData* data, const char* key)
{
    if (!mRootNode || *mRootNode != 0xC1) return false;
    al::ByamlStringTableIter keyTable;
    keyTable.mTable = (u32*)((u8*)mHeader + mHeader->mKeyTableOffset);
    s32 keyIndex = keyTable.findStringIndex(key);
    if (keyIndex < 0) return false;
    al::ByamlHashIter hash;
    hash.mData = (u32*)mRootNode;
    return hash.getDataByKey(data, keyIndex);
}
