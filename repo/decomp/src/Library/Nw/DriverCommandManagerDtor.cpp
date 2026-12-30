#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"

nw::snd::internal::DriverCommandManager::~DriverCommandManager()
{
    mReplyQueue.finalizeQueue();
    mSendQueue.finalizeQueue();
}

void nn::os::BlockingQueue::finalizeLock()
{
    mLock.mLockCount = -1;
}
