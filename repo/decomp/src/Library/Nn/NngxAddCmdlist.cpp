#include "Library/Nn/NngxAddCmdlist.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/MetMiiListRead.hpp"
#include "Types.hpp"

void nngxAddCmdlist(void* buffer, s32 size, bool isCopy)
{
    s32 splitOffset;
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    u32* sCommandPointer2 = sCommandPointer;
    s32 usedSize = (s32)((u8*)sCommandPointer2 + -(s32)sBoundCommandList2->mBuffer);
    sBoundCommandList2->mUsedBufferSize = usedSize;
    if (!isCopy) {
        if (sBoundCommandList2->mSplitOffset != usedSize) nngxSplitDrawCmdlist();
        splitOffset = sBoundCommandList2->mSplitOffset;
        if (splitOffset == sBoundCommandList2->mUsedBufferSize) {
            nngx::CommandRequest* commandRequest = &sBoundCommandList2->mRequests[sBoundCommandList2->mRequestNum];
            commandRequest->mType = cCommandRequestType_Draw;
            commandRequest->mArgs[1] = size;
            commandRequest->mArgs[0] = (s32)buffer;
            commandRequest->mArgs[2] |= 2;
            nn::gxlow::disableInterrupts();
            sBoundCommandList2->mRequestNum++;
            if (sRunningCommandList == sBoundCommandList2 && sIsCommandListRunning && !sIsCommandListBusy) {
                sIsCommandListBusy = true;
                nngx::runNextRequest();
            }
            nn::gxlow::enableInterrupts();
        }
    } else {
        memcpy(sCommandPointer2, buffer, size);
        splitOffset = (s32)((u8*)sCommandPointer + (size & ~3));
        sCommandPointer = (u32*)splitOffset;
    }
}

void* __aeabi_vec_dtor(void* array, void* destructor, s32 elementSize, s32 num)
{
    if (num != 0) {
        s32 element = (s32)((u8*)array + elementSize * num);
        do {
            element -= elementSize;
            ((void (*)(s32))destructor)(element);
        } while ((u32)(s32)array != (u32)element);
    }
    return (u8*)array + -0x8;
}

void GameDataCommon::clear()
{
    mIsDateInitialized = false;
    mIsStreetPassSettingShown = false;
    mIsInTitle = false;
    mPresentBoxOpenNum = 0;
    mIsView3DBack = false;
    mReserved[0] = 0;
    mReserved[1] = 0;
    mReserved[2] = 0;
    mReserved[3] = 0;
    mReserved[4] = 0;
    mReserved[5] = 0;
    mReserved[6] = 0;
    mReserved[7] = 0;
    mMetMiiList->clear();
    CourseRecordTable* courseRecords = mCourseRecords;
    s32 courseNum = courseRecords->mCourseNum;
    __aeabi_memclr(courseRecords->mMiis, courseNum * 0x60);
    __aeabi_memclr(courseRecords->mTimes, courseRecords->mCourseNum << 1);
}
