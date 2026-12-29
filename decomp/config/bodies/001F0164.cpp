s32 nn::cec::MessageBox::writeMessage(nn::cec::Message* message, s32 boxType, nn::cec::MessageId* outMessageId, bool isInfoWritten)
{
    s32 work[41];
    s32 messageNum2;
    s32 boxSizeMax;
    s32 boxSize;
    s32 messageNumMax;
    s32 messageNum;
    s32 result;
    void* data;
    s32 writeResult;
    s32 infoResult;
    s32 foundIndex;
    new ((void*)((s32)work + 0x9C)) nn::os::ScopedLock(&sCecBoxLock);
    s32 isReplaced = 0;
    new ((void*)((s32)work + 0x94)) nn::cec::MessageId();
    s32 addedSize = 0;
    field<s32>(work, 0x90) = addedSize;
    if (!mIsEulaCheckSkipped) {
        s32 allowedResult = checkIsAllowed();
        result = allowedResult;
        if ((allowedResult & (s32)0x80000000) < 0) goto L2C;
    }
    if (mTitleId == 0) {
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)((s32)work + 0x9C)))->~ScopedLock();
        return (s32)(s32)0xC8810BEA;
    }
    result = (s32)(s32)0xC8810BEF;
    if (message->mHeader.mBodySize != 0) {
        field<s32>(work, 0x8C) = 0;
        if ((message->getExHeader(2, (s32*)((s32)work + 0x88), (void**)((s32)work + 0x8C)) & (s32)0x80000000) >= 0) {
            if (mTitleId != message->mHeader.mTitleId) {
                (((nn::os::ScopedLock*)(nn::os::ScopedLock*)((s32)work + 0x9C)))->~ScopedLock();
                return (s32)(s32)0xC8E1086B;
            }
            nn::cec::getMessageId((nn::cec::MessageId*)((s32)work + 4), message, (nn::cec::MessageId*)((s32)work + 0x94));
            message->copyHeaderTo((nn::cec::MessageHeader*)((s32)work + 0x18));
            if (!((nn::cec::MessageId*)((s32)work + 0x94))->isEmpty()) {
                if (boxType != 0) {
                    foundIndex = findMessage(1, (nn::cec::MessageId*)((s32)work + 0x94));
                } else {
                    foundIndex = findMessage(0, (nn::cec::MessageId*)((s32)work + 0x94));
                }
                if (foundIndex != -1) isReplaced = 1;
            } else {
                nn::fnd::DateTime::getNow((nn::fnd::DateTime*)work);
                nn::fnd::DateTime::getParameters((nn::fnd::DateTimeParameters*)((s32)work + 0x78), (nn::fnd::DateTime*)work);
            }
            if (message->mHeader.mSendCount > 1 && message->mHeader.mPropagationCount > 1) {
                (((nn::os::ScopedLock*)(nn::os::ScopedLock*)((s32)work + 0x9C)))->~ScopedLock();
                return (s32)(s32)0xE0E10BEE;
            }
            if (boxType != 0) {
                if (mIsOutboxInfoCached) {
                    messageNum = mCachedOutboxInfo.mMessageNum;
                    boxSizeMax = mCachedOutboxInfo.mBoxSizeMax;
                    boxSize = mCachedOutboxInfo.mBoxSize;
                    messageNumMax = mCachedOutboxInfo.mMessageNumMax;
                } else {
                    messageNum = mOutboxInfo.mMessageNum;
                    boxSizeMax = mOutboxInfo.mBoxSizeMax;
                    boxSize = mOutboxInfo.mBoxSize;
                    messageNumMax = mOutboxInfo.mMessageNumMax;
                }
                field<s32>(work, 0x14) = messageNum;
                s32 messageSizeMax = mOutboxInfo.mMessageSizeMax;
                if (messageSizeMax != 0 && (u32)message->mHeader.mMessageSize > (u32)messageSizeMax) goto L91;
            } else {
                if (mIsInboxInfoCached) {
                    messageNum2 = mCachedInboxInfo.mMessageNum;
                    boxSizeMax = mCachedInboxInfo.mBoxSizeMax;
                    boxSize = mCachedInboxInfo.mBoxSize;
                    messageNumMax = mCachedInboxInfo.mMessageNumMax;
                } else {
                    messageNum2 = mInboxInfo.mMessageNum;
                    boxSizeMax = mInboxInfo.mBoxSizeMax;
                    boxSize = mInboxInfo.mBoxSize;
                    messageNumMax = mInboxInfo.mMessageNumMax;
                }
                field<s32>(work, 0x14) = messageNum2;
                s32 messageSizeMax2 = mInboxInfo.mMessageSizeMax;
                if (messageSizeMax2 != 0 && (u32)message->mHeader.mMessageSize > (u32)messageSizeMax2) goto L91;
            }
            if (isReplaced != 0) {
                s32 oldIndex = findMessage(boxType, (nn::cec::MessageId*)((s32)work + 0x94));
                if (oldIndex != -1) {
                    nn::cec::MessageHeader* oldSize = getMessageHeader(boxType, oldIndex);
                    if (oldSize) oldSize = (nn::cec::MessageHeader*)oldSize->mMessageSize;
                    if (boxSizeMax != 0 && (u32)(boxSize - (s32)oldSize + message->mHeader.mMessageSize) > (u32)boxSizeMax) goto LB4;
                    addedSize = message->mHeader.mMessageSize - (s32)oldSize;
                }
            } else {
                if (boxSizeMax != 0 && (u32)(message->mHeader.mMessageSize + boxSize) > (u32)boxSizeMax) goto LB4;
                addedSize = message->mHeader.mMessageSize;
            }
            if (messageNumMax == 0) {
                if (isReplaced != 0) goto LCE;
            } else {
                if (isReplaced != 0) goto LCE;
                if ((u32)(field<s32>(work, 0x14) + 1) > (u32)messageNumMax) {
                    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)((s32)work + 0x9C)))->~ScopedLock();
                    return (s32)(s32)0xC8E10866;
                }
            }
            field<s32>(work, 0x90) = 1;
        LCE:;
            data = nn::cec::allocate(message->mHeader.mMessageSize, 4);
            if (!data) {
                (((nn::os::ScopedLock*)(nn::os::ScopedLock*)((s32)work + 0x9C)))->~ScopedLock();
                return (s32)(s32)0xC8610BF3;
            }
            message->writeTo((nn::cec::MessageHeader*)data);
            memcpy(data, (void*)((s32)work + 0x18), 0x70);
            field<s32>(work, 0xC) = 0;
            field<s32>(work, 0x10) = 0;
            if (!((nn::cec::MessageId*)((s32)work + 0x94))->isEmpty()) copy8BytesUnaligned((void*)((s32)work + 0x94), (void*)((s32)work + 0xC));
            writeResult = writeMessageFile(mTitleId, boxType, (nn::cec::MessageId*)((s32)work + 0xC), 8, data, message->mHeader.mMessageSize, mMetaInfo.mHmacKey);
            if (!isInfoWritten) {
                if (boxType != 1) {
                    if (!mIsInboxInfoCached) {
                        copy<6>(&mCachedInboxInfo, &mInboxInfo);
                        copy<2>(&mCachedInboxInfo.mBatchNumMax, &mInboxInfo.mBatchNumMax);
                    }
                    mIsInboxInfoCached = true;
                    if ((writeResult >> 0x1F) + 1 != 0) {
                        mCachedInboxInfo.mBoxSize += addedSize;
                        mCachedInboxInfo.mMessageNum = field<s32>(work, 0x90) + mCachedInboxInfo.mMessageNum;
                    }
                } else {
                    if (!mIsOutboxInfoCached) {
                        copy<6>(&mCachedOutboxInfo, &mOutboxInfo);
                        copy<2>(&mCachedOutboxInfo.mBatchNumMax, &mOutboxInfo.mBatchNumMax);
                    }
                    mIsOutboxInfoCached = true;
                    if ((writeResult >> 0x1F) + 1 != 0) {
                        mCachedOutboxInfo.mBoxSize += addedSize;
                        mCachedOutboxInfo.mMessageNum = field<s32>(work, 0x90) + mCachedOutboxInfo.mMessageNum;
                    }
                }
            } else {
                if (boxType != 1) {
                    infoResult = writeBoxInfo(0, &mInboxInfo);
                } else {
                    infoResult = writeBoxInfo(1, &mOutboxInfo);
                }
                s32 failedResult = infoResult;
                if ((infoResult & (s32)0x80000000) < 0) {
                    nn::cec::free(data);
                    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)((s32)work + 0x9C)))->~ScopedLock();
                    return failedResult;
                }
            }
            if ((writeResult >> 0x1F) + 1 != 0) {
                if (((nn::cec::MessageId*)((s32)work + 0x94))->isEmpty()) {
                    nn::cec::copyMessageId((nn::cec::MessageId*)((s32)work + 0x94), (nn::cec::MessageId*)((s32)work + 0xC));
                    copy8Bytes(outMessageId, (void*)((s32)work + 0x94));
                }
                if (boxType == 1 && isReplaced == 0 && (setServiceData(mTitleId, (void*)((s32)work + 0x94), 8, 2) & (s32)0x80000000) >= 0) readOutboxIndex();
            }
            nn::cec::free(data);
            (((nn::os::ScopedLock*)(nn::os::ScopedLock*)((s32)work + 0x9C)))->~ScopedLock();
            return writeResult;
        LB4:;
            (((nn::os::ScopedLock*)(nn::os::ScopedLock*)((s32)work + 0x9C)))->~ScopedLock();
            return (s32)(s32)0xC8E10865;
        L91:;
            (((nn::os::ScopedLock*)(nn::os::ScopedLock*)((s32)work + 0x9C)))->~ScopedLock();
            return (s32)(s32)0xC8E10869;
        }
    }
L2C:;
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)((s32)work + 0x9C)))->~ScopedLock();
    return result;
}
