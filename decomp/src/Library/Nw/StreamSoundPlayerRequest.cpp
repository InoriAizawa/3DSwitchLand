#include "Library/Nw/StreamSoundPlayerRequest.hpp"

#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/StreamSoundPlayer.hpp"
#include "Library/Nw/TaskManagerExecute.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D8F88[];

void nw::snd::internal::driver::StreamSoundPlayer::requestLoadBlock()
{
    s32 blockSize;
    s32 blockSampleCount;
    void* task;
    if (!mIsLoadFinished) {
        s32 isLastBlock = 0;
        mLoadTaskCount++;
        s32 loadBlockIndex = mLoadBlockIndex;
        if (loadBlockIndex != mLastBlock) {
            blockSize = mDataInfo.mBlockSize;
            blockSampleCount = mDataInfo.mBlockSampleCount;
        } else {
            blockSize = mDataInfo.mLastBlockPaddedSize;
            blockSampleCount = mDataInfo.mLastBlockSampleCount;
            if (!mDataInfo.mIsLoop) isLastBlock = 1;
        }
        s32 blockOffset = loadBlockIndex * (mDataInfo.mBlockSize * mDataInfo.mChannelCount) + mFilePosition;
        void* taskMemory = mLoadTaskPool.alloc();
        if (!taskMemory) {
            task = NULL;
        } else {
            new (taskMemory) nw::snd::internal::Task();
            task = taskMemory;
            field<s32>(task, 0x0) = (s32)data_003D8F88;
            field<s32>(task, 0x18) = 0;
            field<s32>(task, 0x1C) = 0;
            field<s32>(task, 0x44) = 0;
            field<s32>(task, 0x4C) = -1;
            field<s32>(task, 0x48) = 0;
            field<s32>(task, 0x50) = 0;
            field<u8>(task, 0x5C) = 0;
            field<s32>(task, 0x60) = 0;
            field<s32>(task, 0x64) = 0;
        }
        field<s32>(task, 0x18) = (s32)this;
        void* loadTask = task;
        field<s32>(task, 0x1C) = (s32)mStream;
        field<s32>(task, 0x40) = mDataInfo.mChannelCount;
        field<s32>(task, 0x44) = blockOffset;
        field<s32>(task, 0x48) = blockSize;
        field<s32>(task, 0x50) = blockSampleCount;
        field<s32>(task, 0x4C) = mLoadBufferBlockIndex;
        field<s32>(task, 0x54) = mBufferBlockSize;
        field<s32>(task, 0x58) = mLoadBlockIndex;
        field<u8>(task, 0x5D) = isLastBlock;
        field<u8>(loadTask, 0x5C) = mLoadBlockIndex == mLoopStartBlock && mDataInfo.mIsLoop ? 1 : 0;
        field<s32>(loadTask, 0x14) = (s32)this;
        s32 channelCount = mDataInfo.mChannelCount;
        if (channelCount != 0) channelCount &= 1;
        if (channelCount == 1) field<s32>(loadTask, 0x20) = (s32)mChannels[0].mBuffer;
        while (mDataInfo.mChannelCount > channelCount) {
            s32 taskChannels = (s32)((u8*)loadTask + channelCount * 4);
            s32 channelBase = (s32)((u8*)this + channelCount * 544);
            channelCount += 2;
            field<s32>(taskChannels, 0x20) = field<s32>(channelBase, 0xE28);
            field<s32>(taskChannels, 0x24) = field<s32>(channelBase, 0x1048);
        }
        mLoadTasks.insert(&mLoadTasks.mNode, (nw::ut::internal::LinkListNode*)((u8*)loadTask + 0x60));
        nw::snd::internal::TaskManager* instance = nw::snd::internal::TaskManager::getInstance();
        instance->appendTask((nw::snd::internal::Task*)loadTask, !mIsStarted ? 1 : 2);
        s32 nextBlockIndex = mLoadBlockIndex + 1;
        mLoadBlockIndex = nextBlockIndex;
        if (nextBlockIndex > mLastBlock) {
            if (!mDataInfo.mIsLoop) {
                mIsLoadFinished = true;
                return;
            }
            mLoadBlockIndex = mLoopStartBlock;
        }
        s32 nextBufferBlockIndex = mLoadBufferBlockIndex + 1;
        mLoadBufferBlockIndex = nextBufferBlockIndex;
        if (nextBufferBlockIndex >= mLoadBufferBlockCount) {
            mLoadBufferBlockIndex = 0;
            mLoadBufferBlockCount = mBufferBlockCount;
        }
    }
}
