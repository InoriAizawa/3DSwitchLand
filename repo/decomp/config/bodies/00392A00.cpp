nw::snd::internal::DriverCommandManager::~DriverCommandManager()
{
    mReplyQueue.finalizeQueue();
    mSendQueue.finalizeQueue();
}
