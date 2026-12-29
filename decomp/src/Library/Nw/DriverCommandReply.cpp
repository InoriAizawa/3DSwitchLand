#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::DriverCommandManager::recvCommandReply()
{
    s32 command;
    while (mReplyQueue.tryDequeue_002298DC(&command)) {
        s32 lastCommand = command;
        mFinishedTag = field<s32>(lastCommand, 0x8);
        if (lastCommand != 0) {
            for (;;) {
                s32 nextCommand = field<s32>(lastCommand, 0x0);
                if (nextCommand == 0) break;
                lastCommand = nextCommand;
            }
            s32 memoryNextIndex = field<s32>(lastCommand, 0xC);
            mReadIndex = memoryNextIndex;
            mIsMemoryFull = false;
            if ((s32)mWriteIndex == memoryNextIndex) {
                mReadIndex = 0;
                mWriteIndex = 0;
            }
        }
    }
}
