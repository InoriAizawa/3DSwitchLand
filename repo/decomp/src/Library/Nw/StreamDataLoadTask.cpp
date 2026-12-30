#include "Library/Nw/StreamDataLoadTask.hpp"

#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/StreamSoundPlayer.hpp"
#include "Library/Nw/TaskManagerExecute.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nn::dsp::invalidateDataCache(void* address, s32 size)
{
    void* sDspComponent2 = sDspComponent;
    if (!sDspComponent2) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::ipcInvalidateDataCache((s32*)sDspComponent2, data_003A2768, address, size);
}

nw::snd::internal::Task::Task()
{
    s32 isFailed;
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    mFinishedEvent.mState = 0;
    do {
        s32 v = ldrex((s32)&mFinishedEvent);
        isFailed = strex(-2, (s32)&mFinishedEvent);
    } while (isFailed != 0);
    mState = 0;
    mId = 0;
    mFinishedEvent.signal();
}

// Reads the block of every channel, two channels at a time, copies them to their buffers and tells the player.
bool nw::snd::internal::driver::StreamDataLoadTask::loadBlocks()
{
    nn::dsp::invalidateDataCache((void*)sStreamLoadBuffer, 0x4000);
    s32 channelCount = mChannelCount;
    s32 filePosition = mFilePosition;
    s32 i = 0;
    if (channelCount != 0) {
        for (;;) {
            s32 readChannelNum = (u32)channelCount < (u32)(i + 2) ? channelCount - i : 2;
            s32 readSize = mBlockSize * readChannelNum;
            S_C_003D8F88_1C* stream = mStream;
            vcall<void>(stream, 0x40, filePosition, 0);
            S_C_003D8F88_1C* stream2 = mStream;
            s32 loadedSize = vcall<s32>(stream2, 0x24, (s32)sStreamLoadBuffer, readSize);
            filePosition += readSize;
            if (loadedSize != readSize) break;
            s32 j = 0;
            if (readChannelNum > 0) {
                do {
                    s32 blockSize = mBlockSize;
                    void* destination = (u8*)mBuffers[i] + mBufferBlockSize * mBufferBlockIndex;
                    memcpy(destination, &sStreamLoadBuffer[blockSize * j], blockSize);
                    nn::dsp::flushDataCache(destination, blockSize);
                    j++;
                    i++;
                } while (j < readChannelNum);
            }
            channelCount = mChannelCount;
            if ((u32)channelCount <= (u32)i) goto L39;
        }
        return false;
    }
L39:;
    nw::snd::internal::DriverCommandManager* instanceForTaskThread = nw::snd::internal::DriverCommandManager::getInstanceForTaskThread();
    void* command = instanceForTaskThread->allocCommand(9);
    field<s32>(command, 0xC) = instanceForTaskThread->mWriteIndex;
    field<u8>(command, 0x4) = 0x2B;
    field<s32>(command, 0x10) = (s32)mPlayer;
    field<s32>(command, 0x14) = mBufferBlockIndex;
    field<s32>(command, 0x1C) = mSampleCount;
    field<s32>(command, 0x18) = mBlockIndex;
    field<u8>(command, 0x20) = mIsLoopStart;
    field<u8>(command, 0x21) = mIsLastBlock;
    instanceForTaskThread->pushCommand(command);
    instanceForTaskThread->flushCommand(true);
    return true;
}

void nw::snd::internal::driver::StreamDataLoadTask::execute()
{
    if (!loadBlocks()) mPlayer->mIsLoadFailed = true;
}

nw::snd::internal::driver::StreamDataLoadTask::StreamDataLoadTask()
{
    mPlayer = NULL;
    mStream = NULL;
    mFilePosition = 0;
    mBlockSize = 0;
    mBufferBlockIndex = -1;
    mSampleCount = 0;
    mIsLoopStart = false;
    mPlayerLink.mNext = NULL;
    mPlayerLink.mPrev = NULL;
}

nw::snd::internal::Task::~Task()
{

}
