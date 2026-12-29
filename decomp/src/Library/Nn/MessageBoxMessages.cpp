#include "Library/Nn/MessageBoxMessages.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Nn/CecMessage.hpp"
#include "Library/Nn/CecMessageSize.hpp"
#include "Library/Nn/CecPathType.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/CalendarTime.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

s32 nn::cec::MessageBox::readMessage(nn::cec::MessageHeader* buffer, s32 size, s32 boxType, nn::cec::MessageId* messageId)
{
    s32 readSize;
    s32 result;
    s32 titleId = mTitleId;
    if (titleId != 0) {
        if (!buffer || (u32)size < 0x70) return (s32)(s32)0xE0E10BFD;
        readSize = 0;
        if (boxType != 1) {
            result = readMessageFile(titleId, 0, messageId, 8, &readSize, buffer, size);
            if ((result & (s32)0x80000000) < 0) return result;
        } else {
            result = readMessageFile(titleId, 1, messageId, 8, &readSize, buffer, size);
            if ((result & (s32)0x80000000) < 0) return result;
        }
        return (s32)(readSize == 0 ? (void*)(s32)0xC8810BEF : NULL);
    }
    result = (s32)(s32)0xC8810BEA;
    return result;
}

s32 nn::cec::MessageBox::readMessage(nn::cec::Message* message, void* buffer, s32 size, s32 boxType, nn::cec::MessageId* messageId)
{
    s32 result = readMessage((nn::cec::MessageHeader*)buffer, size, boxType, messageId);
    if ((result & (s32)0x80000000) < 0) return result;
    return message->readFrom((nn::cec::MessageHeader*)buffer, size);
}

s32 nn::cec::MessageBox::getMessageId(nn::cec::MessageId* out, s32 boxType, s32 index)
{
    nn::cec::MessageHeader* messageHeader = getMessageHeader(boxType, index);
    if (!messageHeader || (s32)messageHeader == -0x20) return (s32)(s32)0xC8810BEF;
    if (out) nn::cec::copyMessageId(out, &messageHeader->mMessageId);
    return 0;
}

s32 nn::cec::MessageBox::writeMessage(nn::cec::Message* message, s32 boxType, nn::cec::MessageId* outMessageId)
{
    return writeMessage(message, boxType, outMessageId, true);
}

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

s32 nn::cec::MessageBox::deleteMessage(s32 boxType, nn::cec::MessageId* messageId)
{
    return deleteMessage(boxType, messageId, true);
}

s32 nn::cec::MessageBox::deleteMessage(s32 boxType, nn::cec::MessageId* messageId, bool isInfoWritten)
{
    s32 lock[1];
    s32 count2;
    s32 v30;
    s32 v31;
    s32 v32;
    s32 inboxIndex;
    s32 result;
    s32 inboxResult;
    s32 inboxInfoResult;
    s32 section;
    s32 lockCount;
    s32 v12;
    s32 count;
    s32 isFailed;
    s32 count3;
    s32 isFailed3;
    s32 v41;
    s32 v42;
    nn::cec::MessageId* messageId2 = messageId;
    new (lock) nn::os::ScopedLock(&sCecBoxLock);
    if (mTitleId == 0) {
        s32 section3 = field<s32>(lock, 0x0);
        s32 lockCount3 = field<s32>(section3, 0x8) - 1;
        field<s32>(section3, 0x8) = lockCount3;
        if (lockCount3 == 0) {
            field<s32>(section3, 0x4) = 0;
            do {
                count3 = ldrex(section3);
                isFailed3 = strex(-count3, section3);
            } while (isFailed3 != 0);
            if (-count3 > 1) v41 = ::svc<0x22, 0x3f>(v42, sAddressArbiter, section3, 0, 1, (s32)(s32)0xC8810BEA, (s32)messageId2);
        }
        return (s32)(s32)0xC8810BEA;
    }
    s32 messageSize = 0;
    nn::cec::MessageId* messageId3 = messageId2;
    if (boxType == 1) {
        s32 outboxIndex = findMessage(boxType, messageId3);
        if (outboxIndex != -1) {
            nn::cec::MessageHeader* messageHeader3 = getMessageHeader(boxType, outboxIndex);
            messageSize = messageHeader3 ? messageHeader3->mMessageSize : 0;
        }
        s32 outboxResult = deleteFile(mTitleId, cCecPathType_OutboxMessage, boxType, messageId2, 8);
        result = outboxResult;
        if ((outboxResult & (s32)0x80000000) < 0) {
            if (isInfoWritten) {
                writeBoxInfo(1, &mOutboxInfo);
                goto LDE;
            }
            if (!mIsOutboxInfoCached) mCachedOutboxInfo = mOutboxInfo;
            mIsOutboxInfoCached = true;
            goto LDE;
        }
        if (!isInfoWritten) {
            if (!mIsOutboxInfoCached) mCachedOutboxInfo = mOutboxInfo;
            mIsOutboxInfoCached = true;
            mCachedOutboxInfo.mBoxSize -= messageSize;
            mCachedOutboxInfo.mMessageNum--;
        } else {
            s32 outboxInfoResult = writeBoxInfo(1, &mOutboxInfo);
            result = outboxInfoResult;
            if ((s32)((u32)outboxInfoResult >> 0x1F) != 0) {
                section = field<s32>(lock, 0x0);
                s32 lockCount2 = field<s32>(section, 0x8) - 1;
                field<s32>(section, 0x8) = lockCount2;
                if (lockCount2 != 0) return result;
                s32 v28 = section;
                field<s32>(section, 0x4) = 0;
                do {
                    count2 = ldrex(v28);
                    v30 = strex(-count2, v28);
                } while (v30 != 0);
                if (-count2 <= 1) return result;
                goto L6D;
            }
        }
        s32 serviceResult = setServiceData(mTitleId, messageId2, 8, 3);
        if ((serviceResult & (s32)0x80000000) < 0) goto LDE;
        readOutboxIndex();
        goto LDE;
    }
    inboxIndex = findMessage(boxType, messageId3);
    if (inboxIndex != -1) {
        nn::cec::MessageHeader* messageHeader = getMessageHeader(boxType, inboxIndex);
        messageSize = messageHeader ? messageHeader->mMessageSize : 0;
    }
    inboxResult = deleteFile(mTitleId, cCecPathType_InboxMessage, boxType, messageId2, 8);
    result = inboxResult;
    messageId2 = (nn::cec::MessageId*)&mInboxInfo;
    if ((inboxResult & (s32)0x80000000) < 0) {
        if (isInfoWritten) {
            writeBoxInfo(0, &mInboxInfo);
            goto LDE;
        }
        if (!mIsInboxInfoCached) copy<8>(&mCachedInboxInfo, messageId2);
        mIsInboxInfoCached = true;
        goto LDE;
    }
    if (!isInfoWritten) {
        if (!mIsInboxInfoCached) copy<8>(&mCachedInboxInfo, messageId2);
        mIsInboxInfoCached = true;
        mCachedInboxInfo.mBoxSize -= messageSize;
        mCachedInboxInfo.mMessageNum--;
        goto LDE;
    }
    inboxInfoResult = writeBoxInfo(0, &mInboxInfo);
    result = inboxInfoResult;
    if ((s32)((u32)inboxInfoResult >> 0x1F) == 0) goto LDE;
    section = field<s32>(lock, 0x0);
    lockCount = field<s32>(section, 0x8) - 1;
    field<s32>(section, 0x8) = lockCount;
    if (lockCount != 0) return result;
    v12 = section;
    field<s32>(section, 0x4) = 0;
    do {
        count = ldrex(v12);
        isFailed = strex(-count, v12);
    } while (isFailed != 0);
    if (-count <= 1) return result;
L6D:;
    v31 = ::svc<0x22, 0x3f>(v32, sAddressArbiter, section, 0, 1, (s32)this, (s32)messageId2);
    return result;
LDE:;
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    return result;
}

s32 nn::cec::MessageBox::getMessageSize(s32 boxType, s32 index)
{
    nn::cec::MessageHeader* messageHeader_ = getMessageHeader(boxType, index);
    if (messageHeader_) messageHeader_ = (nn::cec::MessageHeader*)messageHeader_->mMessageSize;
    return (s32)messageHeader_;
}
