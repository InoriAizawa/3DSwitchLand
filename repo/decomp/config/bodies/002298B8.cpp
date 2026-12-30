void nw::snd::internal::DriverCommandManager::finalize()
{
    mSendQueue.finalizeQueue();
    mReplyQueue.finalizeQueue();
}
