s32 nn::cec::MessageBox::readBoxInfo(nn::cec::BoxInfo* outInfo, nn::cec::MessageHeader** outHeaders, void* buffer, s32 boxType)
{
    const s32 cInbox = 0;
    const s32 cOutbox = 1;

    nn::os::ScopedLock lock(&sCecBoxLock);
    if (mTitleId == 0) return (s32)0xC8810BEA;

    s32 fileSize;
    s32 readSize = 0;
    openFile(mTitleId, boxType != cInbox ? cCecPathType_OutboxInfo : cCecPathType_InboxInfo, 2, &fileSize);
    if (fileSize == 0) return (s32)0xC8810BEF;

    if (boxType == cInbox ? sIsCecInboxBufferAllocated : boxType == cOutbox && sIsCecOutboxBufferAllocated) {
        outInfo->mMessageNum = 0;
        nn::os::ScopedLock bufferLock(&sCecBufferLock);
        if (boxType == cInbox) {
            if (sIsCecInboxBufferAllocated) {
                nn::cec::free(mInboxBuffer);
                sIsCecInboxBufferAllocated = false;
            }
        } else if (sIsCecOutboxBufferAllocated) {
            nn::cec::free(mOutboxBuffer);
            sIsCecOutboxBufferAllocated = false;
        }
    }

    void* boxBuffer;
    s32 readResult;
    if (boxType == cInbox) {
        {
            nn::os::ScopedLock bufferLock(&sCecBufferLock);
            if (sIsCecInboxBufferAllocated) {
                nn::cec::free(mInboxBuffer);
                sIsCecInboxBufferAllocated = false;
            }
            mInboxBuffer = nn::cec::allocate(fileSize, 4);
            sIsCecInboxBufferAllocated = mInboxBuffer != NULL;
        }
        if (!mInboxBuffer) {
            outInfo->mMessageNum = 0;
            return (s32)0xC8610BF3;
        }
        readResult = readFile(mInboxBuffer, fileSize, &readSize);
        boxBuffer = mInboxBuffer;
    } else {
        {
            nn::os::ScopedLock bufferLock(&sCecBufferLock);
            if (sIsCecOutboxBufferAllocated) {
                nn::cec::free(mOutboxBuffer);
                sIsCecOutboxBufferAllocated = false;
            }
            mOutboxBuffer = nn::cec::allocate(fileSize, 4);
            sIsCecOutboxBufferAllocated = mOutboxBuffer != NULL;
        }
        if (!mOutboxBuffer) {
            outInfo->mMessageNum = 0;
            return (s32)0xC8610BF3;
        }
        readResult = readFile(mOutboxBuffer, fileSize, &readSize);
        boxBuffer = mOutboxBuffer;
    }

    if (readResult < 0 || readSize == 0) {
        outInfo->mMessageNum = 0;
        nn::os::ScopedLock bufferLock(&sCecBufferLock);
        if (boxType == cInbox) {
            if (sIsCecInboxBufferAllocated) {
                nn::cec::free(mInboxBuffer);
                sIsCecInboxBufferAllocated = false;
            }
        } else if (sIsCecOutboxBufferAllocated) {
            nn::cec::free(mOutboxBuffer);
            sIsCecOutboxBufferAllocated = false;
        }
        return (s32)0xC8810BEF;
    }

    const s32 cErrorBroken = (s32)0xC8E1086A;
    if ((u32)readSize < sizeof(nn::cec::BoxInfo)) return cErrorBroken;
    memcpy(outInfo, boxBuffer, sizeof(nn::cec::BoxInfo));
    if (outInfo->mInfoSize != readSize) return cErrorBroken;
    if ((u32)(outInfo->mMessageNum * sizeof(nn::cec::MessageHeader) + sizeof(nn::cec::BoxInfo)) > (u32)readSize) return cErrorBroken;

    u8* position = (u8*)boxBuffer + sizeof(nn::cec::BoxInfo);
    for (u32 i = 0; i < (u32)outInfo->mMessageNum; i++) {
        nn::cec::MessageHeader header;
        memcpy(&header, position, sizeof(header));
        if (header.mMagic != 0x6060 || header.mTitleId != mTitleId) return cErrorBroken;
        outHeaders[i] = (nn::cec::MessageHeader*)position;
        position += sizeof(nn::cec::MessageHeader);
    }
    return fileSize == 0 ? (s32)0xC8810BEF : 0;
}
