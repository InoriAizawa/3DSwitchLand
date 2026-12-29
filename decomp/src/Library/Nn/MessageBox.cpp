#include "Library/Nn/MessageBox.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflManager.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/ApplicationIcon.hpp"
#include "Library/Nn/BoxInfo.hpp"
#include "Library/Nn/BoxName.hpp"
#include "Library/Nn/CecCommand.hpp"
#include "Library/Nn/CecPathType.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/FsFileAccess.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/MessageBoxMessages.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/S_00421290.hpp"
#include "Library/Nn/ServerArchive.hpp"
#include "Library/Nn/ServerFile.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoArchiveSdmcParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern bool sIsCecDaemonSuspended;
extern bool sIsCecEulaChecked;
extern bool sIsCecInboxBufferAllocated;
extern bool sIsCecOutboxBufferAllocated;
extern s32 data_003EF670;
extern s8 data_003EF678;

bool nn::fs::isInitialized()
{
    s32 sFsUserSession2 = sFsUserSession;
    if (sFsUserSession2 != 0) sFsUserSession2 = 1;
    return sFsUserSession2;
}

bool nn::cec::isInitialized()
{
    s32 isInitialized;
    if (!sIsCecInitialized) {
        isInitialized = func_0023D524();
        if (isInitialized == 0) return isInitialized;
    }
    isInitialized = 1;
    return isInitialized;
}

// Keeps the console from looking for other consoles while the box is open.
s32 nn::cec::suspendDaemon()
{
    s32 lock[1];
    s32 count;
    s32 isLocked;
    s32 result = 0;
    if (!sIsCecDaemonSuspended) {
        field<s32>(lock, 0x0) = (s32)&sCecDaemonLock;
        if (tls() != sCecDaemonLock.mOwner) {
            for (;;) {
                count = ldrex((s32)&sCecDaemonLock);
                if (count > 0) {
                    s32 v4 = strex(-count, (s32)&sCecDaemonLock);
                    if (v4 != 0) continue;
                    break;
                }
                clrex();
                isLocked = 0;
            L16:;
                if (isLocked != 0) {
                    sCecDaemonLock.mOwner = tls();
                    goto L1C;
                }
                sCecDaemonLock.enterImplWithoutBarrier();
                goto L1C;
            }
            isLocked = 1;
            goto L16;
        }
    L1C:;
        data_00421290 = (S_00421290*)((u8*)data_00421290 + 0x1);
        s32 suspendResult = nn::ndm::suspend(0);
        result = suspendResult;
        if ((suspendResult & (s32)0x80000000) < 0) {
            (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
            return result;
        }
        nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)16)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)16)) >> 32));
        sIsCecDaemonSuspended = true;
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    }
    return result;
}

s32 nn::cec::MessageBox::readMessageFile(s32 titleId, s32 boxType, nn::cec::MessageId* messageId, s32 idSize, s32* outReadSize, void* buffer, s32 bufferSize)
{
    s32 result = nn::cec::ipcReadMessage(titleId, boxType, messageId, idSize, outReadSize, buffer, bufferSize);
    if ((result & (s32)0x80000000) < 0 && result == (s32)(s32)0xC8A10BF0) {
        nn::cec::stopDaemon(true, false);
        sIsCecDaemonStopped = true;
        result = nn::cec::ipcReadMessage(titleId, boxType, messageId, idSize, outReadSize, buffer, bufferSize);
    }
    return result;
}

s32 nn::cec::MessageBox::createMessageBox(s32 titleId, s32 privateId, const char* hmacKey, void* icon, s32 iconSize, const char16* title, s32 titleSize, s32 inBoxSizeMax, s32 outBoxSizeMax, s32 inBoxMessageNumMax, s32 outBoxMessageNumMax, s32 messageSizeMax)
{
    s32 directorySize;
    nn::fnd::DateTime now;
    s32 createResult;
    s32 titleResult;
    nn::cec::suspendDaemon();
    sIsCecDaemonStopped = true;
    mTitleId = titleId;
    if (titleId != 0) {
        if ((u32)(outBoxSizeMax + inBoxSizeMax) <= 0x100000 && (u32)inBoxMessageNumMax <= 0x63 && (u32)outBoxMessageNumMax <= 0x63 && (u32)messageSizeMax <= 0x19000 && inBoxMessageNumMax != 0 && outBoxMessageNumMax != 0 && inBoxSizeMax != 0 && outBoxSizeMax != 0 && messageSizeMax != 0) {
            if (hmacKey) {
                s32 boxNum = getBoxNum(0);
                s32 i = 0;
                if (boxNum != 0) {
                    while ((s32)((u32)mBoxList.mBoxNames[i].parseTitleId() >> 8) != (s32)((u32)titleId >> 8)) {
                        i++;
                        if ((u32)i >= (u32)boxNum) goto L48;
                    }
                    if (sIsCecDaemonStopped) nn::cec::startDaemon(false);
                    mTitleId = 0;
                    return (s32)(s32)0xC8E10868;
                }
            L48:;
                if ((u32)getBoxNum(1) >= 0xC) {
                    if (sIsCecDaemonStopped) nn::cec::startDaemon(false);
                    mTitleId = 0;
                    return (s32)(s32)0xC8E10867;
                }
                mInboxInfo.mBoxSizeMax = inBoxSizeMax;
                mInboxInfo.mMessageNumMax = inBoxMessageNumMax;
                mOutboxInfo.mBoxSizeMax = outBoxSizeMax;
                mOutboxInfo.mMessageNumMax = outBoxMessageNumMax;
                mInboxInfo.mMessageSizeMax = messageSizeMax;
                mOutboxInfo.mMessageSizeMax = messageSizeMax;
                const char* ownTitleId = ((sead::SafeString*)this)->cstr();
                openFile((s32)ownTitleId, cCecPathType_InboxDirectory, 8, &directorySize);
                writeBoxInfo(0, &mInboxInfo);
                openFile(mTitleId, cCecPathType_OutboxDirectory, 8, &directorySize);
                writeBoxInfo(1, &mOutboxInfo);
                if ((setServiceData(mTitleId, NULL, 0, 0) & (s32)0x80000000) >= 0) readOutboxIndex();
                __aeabi_memclr(&mMetaInfo, 0x60);
                mMetaInfo.mMagic = 0x6363;
                mMetaInfo.mTitleId = titleId;
                field<u8>(this, 0x1A9) = 1;
                mMetaInfo.mPrivateId = privateId;
                mMetaInfo.mFlags = 1;
                memcpy((void*)mMetaInfo.mHmacKey, (void*)hmacKey, 32);
                nn::fnd::DateTime::getNow(&now);
                nn::fnd::DateTime::getParameters(&mMetaInfo.mLastAccessTime, &now);
                s32 metaResult = writeMetaInfo();
                s32 result = metaResult;
                if ((metaResult & (s32)0x80000000) >= 0) {
                    s32 listResult = writeBoxList();
                    result = listResult;
                    if ((listResult & (s32)0x80000000) >= 0) {
                        if ((u32)titleSize > 128) {
                            titleResult = (s32)(s32)0xC8E1086A;
                        } else {
                            titleResult = setData(cCecPathType_BoxTitle, (u8*)title, titleSize);
                        }
                        result = titleResult;
                        if ((titleResult & (s32)0x80000000) >= 0) {
                            s32 iconResult = setData(cCecPathType_BoxIcon, (u8*)icon, iconSize);
                            result = iconResult;
                            if ((iconResult & (s32)0x80000000) >= 0) {
                                createResult = 0;
                                sIsCecBoxDataChanged = true;
                                return createResult;
                            }
                            deleteFile(mTitleId, cCecPathType_BoxDirectory, 0, NULL, 0);
                            writeBoxList();
                            close(false);
                            if (!sIsCecDaemonStopped) goto L10E;
                        } else {
                            deleteFile(mTitleId, cCecPathType_BoxDirectory, 0, NULL, 0);
                            writeBoxList();
                            close(false);
                            if (!sIsCecDaemonStopped) goto L10E;
                        }
                    } else {
                        deleteFile(mTitleId, cCecPathType_BoxDirectory, 0, NULL, 0);
                        writeBoxList();
                        close(false);
                        if (!sIsCecDaemonStopped) goto L10E;
                    }
                } else {
                    deleteFile(mTitleId, cCecPathType_BoxDirectory, 0, NULL, 0);
                    writeBoxList();
                    close(false);
                    if (!sIsCecDaemonStopped) goto L10E;
                }
                nn::cec::startDaemon(false);
            L10E:;
                mTitleId = 0;
                return result;
            }
        } else if (1 != 0) {
            nn::cec::startDaemon(false);
        }
        mTitleId = 0;
        return (s32)(s32)0xE0E10BFD;
    }
    createResult = (s32)(s32)0xC8810BEA;
    return createResult;
}

s32 nn::cec::MessageBox::getBoxNum(s32 flags)
{
    s32 infoSize;
    s32 readSize;
    s32 metaInfo[24];
    s32 result;
    s32 i = 0;
    s32 boxNum = readBoxList();
    if (boxNum != 0) {
        for (s32 j = 0; (u32)mBoxList.mBoxNum > (u32)j; j++) {
            s32 titleId = mBoxList.mBoxNames[j].parseTitleId();
            if (titleId == 0) {
                result = (s32)(s32)0xE0E10BFD;
            } else {
                readSize = 0;
                result = openFile(titleId, cCecPathType_BoxInfo, 2, &infoSize);
                if ((s32)(s32)0xFDC00000 != result << 0x16) {
                    if (infoSize == 0) {
                        result = (s32)(s32)0xC8810BEF;
                    } else {
                        __aeabi_memclr(metaInfo, 0x60);
                        result = readFile(metaInfo, 0x60, &readSize);
                    }
                }
            }
            if ((result >> 0x1F) + 1 != 0 && ((field<u8>(metaInfo, 0xC) & (flags & ~128)) != 0 || flags == 0)) i++;
        }
        boxNum = i;
    }
    return boxNum;
}

// Deletes the box's whole folder of received or waiting messages and makes it anew.
s32 nn::cec::MessageBox::deleteAllMessages(s32 boxType)
{
    s32 directorySize;
    s32 lock[1];
    s32 count;
    s32 isFailed;
    s32 v24;
    s32 v25;
    s32 result;
    new (lock) nn::os::ScopedLock(&sCecBoxLock);
    s32 titleId = mTitleId;
    if (titleId == 0) {
        s32 section = field<s32>(lock, 0x0);
        s32 lockCount = field<s32>(section, 0x8) - 1;
        field<s32>(section, 0x8) = lockCount;
        if (lockCount == 0) {
            field<s32>(section, 0x4) = 0;
            do {
                count = ldrex(section);
                isFailed = strex(-count, section);
            } while (isFailed != 0);
            if (-count > 1) v24 = ::svc<0x22, 0x3f>(v25, sAddressArbiter, section, 0, 1, (s32)(s32)0xC8810BEA, boxType);
        }
        return (s32)(s32)0xC8810BEA;
    }
    directorySize = 0;
    if (boxType != 1) {
        s32 inboxResult = deleteFile(titleId, cCecPathType_InboxDirectory, boxType, NULL, 0);
        result = inboxResult;
        if ((inboxResult >> 0x1F) + 1 != 0) {
            openFile(mTitleId, cCecPathType_InboxDirectory, 8, &directorySize);
            writeBoxInfo(0, &mInboxInfo);
        }
    } else {
        s32 outboxResult = deleteFile(titleId, cCecPathType_OutboxDirectory, boxType, NULL, 0);
        result = outboxResult;
        if ((outboxResult >> 0x1F) + 1 != 0) {
            openFile(mTitleId, cCecPathType_OutboxDirectory, 8, &directorySize);
            writeBoxInfo(1, &mOutboxInfo);
            if ((setServiceData(mTitleId, NULL, 0, 0) & (s32)0x80000000) >= 0) readOutboxIndex();
        }
    }
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    return result;
}

s32 nn::cec::MessageBox::setData(CecPathType pathType, u8* data, s32 size)
{
    s32 fileSize;
    s32 result;
    fileSize = 0;
    s32 titleId = mTitleId;
    if (titleId != 0) {
        if ((u32)size > 0x2800) return (s32)(s32)0xC8E10BE9;
        if (pathType == (CecPathType)140) {
            field<u8>(this, 0x1DC) = *data;
            return writeMetaInfo();
        }
        if (pathType == (CecPathType)141) {
            field<u8>(this, 0x1DD) = *data;
            return writeMetaInfo();
        }
        if (pathType == (CecPathType)142) {
            field<u8>(this, 0x1DE) = *data;
            return writeMetaInfo();
        }
        if (pathType == (CecPathType)143) {
            field<u8>(this, 0x1DF) = *data;
            return writeMetaInfo();
        }
        if ((u32)(pathType - 0x65) >= 0x63) return (s32)(s32)0xE0E10BFD;
        if (size == 0 || !data) return deleteFile(titleId, pathType, 0, NULL, 0);
        result = openFile(titleId, pathType, 0x14, &fileSize);
        if ((result & (s32)0x80000000) >= 0) return writeFile(data, size);
    } else {
        result = (s32)(s32)0xC8810BEA;
    }
    return result;
}

s32 nn::cec::MessageBox::readBoxList()
{
    s32 directorySize;
    s32 readSize;
    readSize = 0;
    if ((s32)(s32)0xFDC00000 != openFile(mTitleId, cCecPathType_BoxList, 0, &readSize) << 0x16) {
        if (readSize == 0) {
            writeBoxList();
            setServiceData(mTitleId, NULL, 0, 5);
            return 0;
        }
        s32 v3 = readFile(&mBoxList, 0x18C, &readSize) & (s32)0x80000000;
        s32 v4 = 0;
        if (v3 >= v4) {
            v3 = mBoxList.mMagic - 0x6800;
            v4 = 0x68;
        }
        if (v3 == v4) {
            s32 i = 0;
            if (mBoxList.mBoxNum != 0) {
                for (;;) {
                    s32 titleId = mBoxList.mBoxNames[i].parseTitleId();
                    s32 openResult = openFile(titleId, cCecPathType_BoxDirectory, 0, &directorySize);
                    if ((s32)((u32)openResult >> 0x1F) != 0) break;
                    i++;
                    if ((u32)mBoxList.mBoxNum <= (u32)i) return readSize;
                }
                s32 writeResult = writeBoxList();
                if ((s32)((u32)writeResult >> 0x1F) != 0) return 0;
            }
            return readSize;
        }
        writeBoxList();
    }
    return 0;
}

// Is StreetPass allowed: the parental controls, the user's agreement (once for each program) and the console's own box list.
s32 nn::cec::MessageBox::checkIsAllowed()
{
    s32 answer[1];
    s32 isAgreed;
    s32 systemInfo = getSystemInfo(answer, 1, 2, NULL, 0);
    if ((s32)((u32)systemInfo >> 0x1F) == 0) {
        if (field<u8>(answer, 0x0) != 0) {
            systemInfo = getSystemInfo(answer, 1, 3, NULL, 0);
            if ((s32)((u32)systemInfo >> 0x1F) != 0) return systemInfo;
            if (field<u8>(answer, 0x0) != 0) {
                systemInfo = (s32)0xE0A1086C | (u32)(s32)(s32)0xE0A1086C >> 0x1F;
                return systemInfo;
            }
            if (!sIsCecEulaChecked) {
                if ((getSystemInfo(answer, 2, 1, NULL, 0) & (s32)0x80000000) >= 0) {
                    void* icon = nn::cec::allocate(0x36C0, 4);
                    if (icon) {
                        if (!nn::fs::isInitialized() || (nn::cfg::readApplicationIcon((nn::cfg::ApplicationIcon*)icon) & (s32)0x80000000) < 0) {
                            nn::cec::free(icon);
                            isAgreed = 0;
                            goto L55;
                        }
                        s32 neededVersion = field<u8>(icon, 0x202C) | field<u8>(icon, 0x202D) << 8;
                        nn::cec::free(icon);
                        if (field<u16>(answer, 0x0) >= (u32)neededVersion) {
                            isAgreed = 1;
                            goto L55;
                        }
                    }
                }
                isAgreed = 0;
            L55:;
                sIsCecEulaChecked = isAgreed;
            }
            if (sIsCecEulaChecked) return 0;
        }
        return (s32)(s32)0xE0A1086C;
    }
    return systemInfo;
}

s32 nn::cec::MessageBox::writeMessageFile(s32 titleId, s32 boxType, nn::cec::MessageId* messageId, s32 idSize, void* message, s32 messageSize, u8* hmacKey)
{
    s32 result = nn::cec::ipcWriteMessageWithHmac(titleId, boxType, messageId, idSize, message, messageSize, hmacKey);
    if ((result & (s32)0x80000000) < 0 && result == (s32)(s32)0xC8A10BF0) {
        nn::cec::stopDaemon(true, false);
        sIsCecDaemonStopped = true;
        result = nn::cec::ipcWriteMessageWithHmac(titleId, boxType, messageId, idSize, message, messageSize, hmacKey);
    }
    return result;
}

s32 nn::cec::MessageBox::deleteFile(s32 titleId, CecPathType pathType, s32 boxType, nn::cec::MessageId* messageId, s32 idSize)
{
    s32 result = nn::cec::ipcDelete(titleId, pathType, boxType, messageId, idSize);
    if ((result & (s32)0x80000000) < 0 && result == (s32)(s32)0xC8A10BF0) {
        nn::cec::stopDaemon(true, false);
        sIsCecDaemonStopped = true;
        result = nn::cec::ipcDelete(titleId, pathType, boxType, messageId, idSize);
    }
    return result;
}

s32 nn::cec::MessageBox::setServiceData(s32 titleId, void* data, s32 size, s32 option)
{
    s32 v = nn::cec::ipcSetData(titleId, data, size, option);
    if ((v & (s32)0x80000000) >= 0 || v != (s32)(s32)0xC8A10BF0) return v;
    nn::cec::stopDaemon(true, false);
    sIsCecDaemonStopped = true;
    return nn::cec::ipcSetData(titleId, data, size, option);
}

bool nn::cec::MessageBox::isOpened()
{
    s32 titleId = mTitleId;
    if (titleId != 0) titleId = 1;
    return titleId;
}

s32 nn::cec::MessageBox::getSystemInfo(void* outInfo, s32 outSize, s32 infoType, void* param, s32 paramSize)
{
    s32 result = nn::cec::ipcReadData(outInfo, outSize, infoType, param, paramSize);
    if ((result & (s32)0x80000000) < 0 && result == (s32)(s32)0xC8A10BF0) {
        nn::cec::stopDaemon(true, false);
        sIsCecDaemonStopped = true;
        result = nn::cec::ipcReadData(outInfo, outSize, infoType, param, paramSize);
    }
    return result;
}

nn::cec::MessageBox::MessageBox(bool isEulaCheckSkipped)
{
    mIsInitialized = false;
    sIsCecInboxBufferAllocated = false;
    sIsCecOutboxBufferAllocated = false;
    mIsInboxInfoCached = false;
    mIsOutboxInfoCached = false;
    field<s32>(this, 0x87C) = 0;
    mCachedInboxInfo.mInfoSize = 0;
    mCachedInboxInfo.mBoxSizeMax = 0;
    mCachedInboxInfo.mBoxSize = 0;
    mCachedInboxInfo.mMessageNumMax = 0;
    mCachedInboxInfo.mMessageNum = 0;
    mCachedInboxInfo.mBatchNumMax = 0;
    mCachedInboxInfo.mMessageSizeMax = 0;
    field<s32>(this, 0x89C) = 0;
    mCachedOutboxInfo.mInfoSize = 0;
    mCachedOutboxInfo.mBoxSizeMax = 0;
    mCachedOutboxInfo.mBoxSize = 0;
    mCachedOutboxInfo.mMessageNumMax = 0;
    mCachedOutboxInfo.mMessageNum = 0;
    mCachedOutboxInfo.mBatchNumMax = 0;
    mCachedOutboxInfo.mMessageSizeMax = 0;
    if (!isEulaCheckSkipped) {
        mInboxInfo.mMagic = 0x6262;
        mOutboxInfo.mMagic = 0x6262;
        mOutboxIndex.mMagic = 0x6767;
        if (!mIsInitialized) {
            mTitleId = 0;
            nn::cec::isInitialized();
            if (func_0023D524() == 0) {
                mIsEulaCheckSkipped = false;
            } else {
                mIsEulaCheckSkipped = true;
            }
            mIsInitialized = true;
        }
    }
}

void nn::cec::setAllocator(nn::fnd::IAllocator* allocator)
{
    sCecAllocator = allocator;
}

s32 nn::cec::ipcReadMessage(s32 titleId, s32 boxType, void* messageId, s32 idSize, s32* outReadSize, void* buffer, s32 bufferSize)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemReadMessage(titleId, boxType, messageId, idSize, outReadSize, buffer, bufferSize);
    if (sCecSession == 0) return (s32)(s32)0xE0810BF8;
    return nn::cec::cmdReadMessage(titleId, boxType, messageId, idSize, outReadSize, buffer, bufferSize);
}

s32 nn::cec::ipcGetState(s32* outState)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemGetState(outState);
    if (sCecSession != 0) return nn::cec::cmdGetState(outState);
    return (s32)(s32)0xE0810BF8;
}

s32 nn::cec::waitForConnection()
{
    while (sCecSession == 0) {
        nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)0xA)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0xA)) >> 32));
    }
    return 0;
}

static const char sCecServiceNames[][7] = { "cecd:u", "cecd:s" };

s32 nn::cec::connect()
{
    s32 result = nn::srv::initialize();
    if (result < 0) return result;
    return nn::srv::GetServiceHandle((nn::Handle*)&sCecSession, sCecServiceNames[0], strlen(sCecServiceNames[0]), 0);
}

s32 nn::cec::ipcWriteMessageWithHmac(s32 titleId, s32 boxType, void* messageId, s32 idSize, void* message, s32 messageSize, void* hmacKey)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemWriteMessageWithHmac(titleId, boxType, messageId, idSize, message, messageSize, hmacKey);
    if (sCecSession == 0) return (s32)(s32)0xE0810BF8;
    return nn::cec::cmdWriteMessageWithHmac(titleId, boxType, messageId, idSize, message, messageSize, hmacKey);
}

s32 nn::cec::ipcGetChangeStateEvent(s32* outEvent)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemGetChangeStateEvent(outEvent);
    if (sCecSession != 0) return nn::cec::cmdGetChangeStateEvent(outEvent);
    return (s32)(s32)0xE0810BF8;
}

s32 nn::cec::cmdReadMessage(s32 titleId, s32 boxType, void* messageId, s32 idSize, s32* outReadSize, void* buffer, s32 bufferSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x30104;
    field<s32>(tls(), 0x84) = titleId;
    field<u8>(tls(), 0x88) = boxType;
    field<s32>(tls(), 0x8C) = idSize;
    field<s32>(tls(), 0x94) = 0xA | idSize << 4;
    field<s32>(tls(), 0x98) = (s32)messageId;
    field<s32>(tls(), 0x90) = bufferSize;
    field<s32>(tls(), 0x9C) = 0xC | bufferSize << 4;
    field<s32>(tls(), 0xA0) = (s32)buffer;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outReadSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdGetState(s32* outState)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xE0000;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outState = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdWriteMessageWithHmac(s32 titleId, s32 boxType, void* messageId, s32 idSize, void* message, s32 messageSize, void* hmacKey)
{
    s32 v2;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x80) = 0x70106;
    field<u8>(tls(), 0x88) = boxType;
    field<s32>(tls(), 0x90) = messageSize;
    field<s32>(tls(), 0x94) = 0xA | messageSize << 4;
    field<s32>(tls(), 0x98) = (s32)message;
    field<s32>(tls(), 0x8C) = idSize;
    field<s32>(tls(), 0x9C) = 0x20A;
    field<s32>(tls(), 0xA0) = (s32)hmacKey;
    field<s32>(tls(), 0xA4) = 0xE | idSize << 4;
    field<s32>(tls(), 0xA8) = (s32)messageId;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdGetChangeStateEvent(s32* outEvent)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x100000;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outEvent = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdOpen(s32 titleId, CecPathType pathType, s32 openFlags, s32* outSize)
{
    s32 v2;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x88) = pathType;
    field<s32>(tls(), 0x8C) = openFlags;
    field<s32>(tls(), 0x90) = 32;
    field<s32>(tls(), 0x80) = 0x100C2;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdRead(s32* outReadSize, void* buffer, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x20042;
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x88) = 0xC | size << 4;
    field<s32>(tls(), 0x8C) = (s32)buffer;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outReadSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdStop(CecCommand command)
{
    s32 v2;
    field<s32>(tls(), 0x84) = command;
    field<s32>(tls(), 0x80) = 0xC0040;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdStart(CecCommand command)
{
    s32 v2;
    field<s32>(tls(), 0x84) = command;
    field<s32>(tls(), 0x80) = 0xB0040;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdWrite(void* buffer, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x50042;
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x8C) = (s32)buffer;
    field<s32>(tls(), 0x88) = 0xA | size << 4;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdDelete(s32 titleId, CecPathType pathType, s32 boxType, void* messageId, s32 idSize)
{
    s32 v2;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x88) = pathType;
    field<s32>(tls(), 0x80) = 0x80102;
    field<u8>(tls(), 0x8C) = boxType;
    field<s32>(tls(), 0x90) = idSize;
    field<s32>(tls(), 0x94) = 0xA | idSize << 4;
    field<s32>(tls(), 0x98) = (s32)messageId;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSetData(s32 titleId, void* data, s32 size, s32 option)
{
    s32 v2;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = option;
    field<s32>(tls(), 0x90) = 0xA | size << 4;
    field<s32>(tls(), 0x94) = (s32)data;
    field<s32>(tls(), 0x80) = 0x900C2;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdReadData(void* outData, s32 outSize, s32 infoType, void* param, s32 paramSize)
{
    s32 v2;
    field<s32>(tls(), 0x84) = outSize;
    field<s32>(tls(), 0x88) = infoType;
    field<s32>(tls(), 0x8C) = paramSize;
    field<s32>(tls(), 0x90) = 0xA | paramSize << 4;
    field<s32>(tls(), 0x94) = (s32)param;
    field<s32>(tls(), 0x9C) = (s32)outData;
    field<s32>(tls(), 0x98) = 0xC | outSize << 4;
    field<s32>(tls(), 0x80) = 0xA00C4;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::ipcOpen(s32 titleId, CecPathType pathType, s32 openFlags, s32* outSize)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemOpen(titleId, pathType, openFlags, outSize);
    if (sCecSession != 0) return nn::cec::cmdOpen(titleId, pathType, openFlags, outSize);
    return (s32)(s32)0xE0810BF8;
}

s32 nn::cec::ipcRead(s32* outReadSize, void* buffer, s32 size)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemRead(outReadSize, buffer, size);
    if (sCecSession != 0) return nn::cec::cmdRead(outReadSize, buffer, size);
    return (s32)(s32)0xE0810BF8;
}

s32 nn::cec::ipcStart(CecCommand command)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemStart(command);
    if (sCecSession != 0) return nn::cec::cmdStart(command);
    return (s32)(s32)0xE0810BF8;
}

s32 nn::cec::ipcWrite(void* buffer, s32 size)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemWrite(buffer, size);
    if (sCecSession != 0) return nn::cec::cmdWrite(buffer, size);
    return (s32)(s32)0xE0810BF8;
}

s32 nn::cec::cmdSystemReadMessage(s32 titleId, s32 boxType, void* messageId, s32 idSize, s32* outReadSize, void* buffer, s32 bufferSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x30104;
    field<s32>(tls(), 0x84) = titleId;
    field<u8>(tls(), 0x88) = boxType;
    field<s32>(tls(), 0x8C) = idSize;
    field<s32>(tls(), 0x94) = 0xA | idSize << 4;
    field<s32>(tls(), 0x98) = (s32)messageId;
    field<s32>(tls(), 0x90) = bufferSize;
    field<s32>(tls(), 0x9C) = 0xC | bufferSize << 4;
    field<s32>(tls(), 0xA0) = (s32)buffer;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outReadSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdSystemGetState(s32* outState)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xE0000;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outState = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdSystemWriteMessageWithHmac(s32 titleId, s32 boxType, void* messageId, s32 idSize, void* message, s32 messageSize, void* hmacKey)
{
    s32 v2;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x80) = 0x70106;
    field<u8>(tls(), 0x88) = boxType;
    field<s32>(tls(), 0x90) = messageSize;
    field<s32>(tls(), 0x94) = 0xA | messageSize << 4;
    field<s32>(tls(), 0x98) = (s32)message;
    field<s32>(tls(), 0x8C) = idSize;
    field<s32>(tls(), 0x9C) = 0x20A;
    field<s32>(tls(), 0xA0) = (s32)hmacKey;
    field<s32>(tls(), 0xA4) = 0xE | idSize << 4;
    field<s32>(tls(), 0xA8) = (s32)messageId;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSystemGetChangeStateEvent(s32* outEvent)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x100000;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outEvent = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdSystemOpen(s32 titleId, CecPathType pathType, s32 openFlags, s32* outSize)
{
    s32 v2;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x88) = pathType;
    field<s32>(tls(), 0x8C) = openFlags;
    field<s32>(tls(), 0x90) = 32;
    field<s32>(tls(), 0x80) = 0x100C2;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdSystemRead(s32* outReadSize, void* buffer, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x20042;
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x88) = 0xC | size << 4;
    field<s32>(tls(), 0x8C) = (s32)buffer;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) {
        *outReadSize = field<s32>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::cec::cmdSystemStop(CecCommand command)
{
    s32 v2;
    field<s32>(tls(), 0x84) = command;
    field<s32>(tls(), 0x80) = 0xC0040;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSystemStart(CecCommand command)
{
    s32 v2;
    field<s32>(tls(), 0x84) = command;
    field<s32>(tls(), 0x80) = 0xB0040;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSystemWrite(void* buffer, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x50042;
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x8C) = (s32)buffer;
    field<s32>(tls(), 0x88) = 0xA | size << 4;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSystemDelete(s32 titleId, CecPathType pathType, s32 boxType, void* messageId, s32 idSize)
{
    s32 v2;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x88) = pathType;
    field<s32>(tls(), 0x80) = 0x80102;
    field<u8>(tls(), 0x8C) = boxType;
    field<s32>(tls(), 0x90) = idSize;
    field<s32>(tls(), 0x94) = 0xA | idSize << 4;
    field<s32>(tls(), 0x98) = (s32)messageId;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSystemSetData(s32 titleId, void* data, s32 size, s32 option)
{
    s32 v2;
    field<s32>(tls(), 0x84) = titleId;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = option;
    field<s32>(tls(), 0x90) = 0xA | size << 4;
    field<s32>(tls(), 0x94) = (s32)data;
    field<s32>(tls(), 0x80) = 0x900C2;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::cmdSystemReadData(void* outData, s32 outSize, s32 infoType, void* param, s32 paramSize)
{
    s32 v2;
    field<s32>(tls(), 0x84) = outSize;
    field<s32>(tls(), 0x88) = infoType;
    field<s32>(tls(), 0x8C) = paramSize;
    field<s32>(tls(), 0x90) = 0xA | paramSize << 4;
    field<s32>(tls(), 0x94) = (s32)param;
    field<s32>(tls(), 0x9C) = (s32)outData;
    field<s32>(tls(), 0x98) = 0xC | outSize << 4;
    field<s32>(tls(), 0x80) = 0xA00C4;
    s32 result = ::svc<0x32, 0x1>(v2, sCecSystemSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::ipcDelete(s32 titleId, CecPathType pathType, s32 boxType, void* messageId, s32 idSize)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemDelete(titleId, pathType, boxType, messageId, idSize);
    if (sCecSession == 0) return (s32)(s32)0xE0810BF8;
    return nn::cec::cmdDelete(titleId, pathType, boxType, messageId, idSize);
}

s32 nn::cec::ipcSetData(s32 titleId, void* data, s32 size, s32 option)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemSetData(titleId, data, size, option);
    if (sCecSession != 0) return nn::cec::cmdSetData(titleId, data, size, option);
    return (s32)(s32)0xE0810BF8;
}

s32 nn::cec::ipcReadData(void* outData, s32 outSize, s32 infoType, void* param, s32 paramSize)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemReadData(outData, outSize, infoType, param, paramSize);
    if (sCecSession == 0) return (s32)(s32)0xE0810BF8;
    return nn::cec::cmdReadData(outData, outSize, infoType, param, paramSize);
}

s32 nn::ndm::resume(s32 daemon)
{
    if ((u32)daemon < 4) return nn::ndm::ipcResumeDaemons(lsl(1, daemon));
    return (s32)(s32)0xD8E06BED;
}

// Reads the program's own icon file.
s32 nn::cfg::readApplicationIcon(nn::cfg::ApplicationIcon* out)
{
    s32 work[22];
    s32 result;
    field<s32>(work, 0x44) = (s32)data_003D7DD8;
    field<s32>(work, 0x48) = 0;
    field<s32>(work, 0x38) = 1;
    field<s32>(work, 0x3C) = (s32)work + 0x3C;
    field<s32>(work, 0x40) = 1;
    void* archivePath = (void*)field<s32>(work, 0x3C);
    field<s32>(work, 0x8) = sFsSession;
    s32 archiveResult = nn::fs::ipcOpenArchive((s32*)((s32)work + 8), (s32*)((s32)work + 0x30), 3, 1, archivePath, 1);
    if ((s32)((u32)archiveResult >> 0x1F) == 0) {
        s32 sFsSession2 = sFsSession;
        copy<2>((void*)((s32)work + 0x4C), (void*)((s32)work + 0x30));
        field<s32>(work, 0x48) = sFsSession2;
        field<s32>(work, 0x20) = 2;
        field<s32>(work, 0x24) = 0x6E6F6369;
        field<s32>(work, 0x28) = 0;
        field<s32>(work, 0x0) = 2;
        field<s32>(work, 0x4) = (s32)work + 32;
        field<s32>(work, 0x8) = 0xC;
        s32 openResult = ((nn::fs::ServerArchive*)((s32)work + 0x44))->nn::fs::ServerArchive::openFile((nn::fs::ServerFile**)((s32)work + 0x2C), (nn::fs::Path*)work, 1);
        if ((s32)((u32)openResult >> 0x1F) == 0) {
            s32 file = field<s32>(work, 0x2C);
            s32 readResult = vcall<s32>(file, 0x0, (s32)work + 0x1C, 0, 0, (s32)out, 0x36C0);
            s32 v8 = field<s32>(work, 0x2C);
            if ((s32)((u32)readResult >> 0x1F) != 0) {
                vcall<void>(v8, 0x20);
                s32 v23 = field<s32>(work, 0x4C);
                if (field<s32>(work, 0x50) != 0 || v23 != 0) {
                    field<s32>(work, 0x10) = ((nn::fs::ServerArchive*)((s32)work + 0x44))->getSession();
                    nn::fs::ipcCloseArchive((s32*)((s32)work + 16), 0, field<s32>(work, 0x4C), field<s32>(work, 0x50));
                    field<s32>(work, 0x4C) = 0;
                    field<s32>(work, 0x50) = 0;
                }
                field<s32>(work, 0x44) = (s32)data_003D7DD8;
                field<s32>(work, 0x48) = 0;
                s32 v26 = field<s32>(work, 0x4C);
                if (field<s32>(work, 0x50) != 0 || v26 != 0) {
                    field<s32>(work, 0xC) = ((nn::fs::ServerArchive*)((s32)work + 0x44))->getSession();
                    nn::fs::ipcCloseArchive((s32*)((s32)work + 0xC), 0, field<s32>(work, 0x4C), field<s32>(work, 0x50));
                    field<s32>(work, 0x4C) = 0;
                    field<s32>(work, 0x50) = 0;
                }
                return readResult;
            }
            vcall<void>(v8, 0x20);
            s32 v11 = field<s32>(work, 0x4C);
            s32 v12 = field<s32>(work, 0x50);
            if (v12 != 0 || v11 != 0) {
                field<s32>(work, 0x8) = ((nn::fs::ServerArchive*)((s32)work + 0x44))->getSession();
                nn::fs::ipcCloseArchive((s32*)((s32)work + 8), 0, v11, v12);
                field<s32>(work, 0x4C) = 0;
                field<s32>(work, 0x50) = 0;
            }
            field<s32>(work, 0x48) = 0;
            field<s32>(work, 0x44) = (s32)data_003D7DD8;
            s32 v15 = field<s32>(work, 0x4C);
            s32 v16 = field<s32>(work, 0x50);
            s32 v17 = v16;
            s32 v18 = 0;
            if (v17 == v18) {
                v17 = v15;
                v18 = 0;
            }
            if (v17 != v18) {
                field<s32>(work, 0x8) = ((nn::fs::ServerArchive*)((s32)work + 0x44))->getSession();
                nn::fs::ipcCloseArchive((s32*)((s32)work + 8), 0, v15, v16);
                field<s32>(work, 0x4C) = 0;
                field<s32>(work, 0x50) = 0;
            }
            return 0;
        }
        result = openResult;
        field<s32>(work, 0x44) = (s32)data_003D7DD8;
        s32 v30 = field<s32>(work, 0x4C);
        s32 v31 = field<s32>(work, 0x50);
        s32 v32 = 0;
        if (v31 == v32) {
            v31 = v30;
            v32 = 0;
        }
        if (v31 != v32) {
            field<s32>(work, 0x14) = ((nn::fs::ServerArchive*)((s32)work + 0x44))->getSession();
            nn::fs::ipcCloseArchive((s32*)((s32)work + 0x14), 0, field<s32>(work, 0x4C), field<s32>(work, 0x50));
            field<s32>(work, 0x4C) = 0;
            field<s32>(work, 0x50) = 0;
        }
    } else {
        result = archiveResult;
        field<s32>(work, 0x44) = (s32)data_003D7DD8;
        s32 v35 = field<s32>(work, 0x4C);
        s32 v36 = field<s32>(work, 0x50);
        s32 v37 = 0;
        if (v36 == v37) {
            v36 = v35;
            v37 = 0;
        }
        if (v36 != v37) {
            field<s32>(work, 0x18) = ((nn::fs::ServerArchive*)((s32)work + 0x44))->getSession();
            nn::fs::ipcCloseArchive((s32*)((s32)work + 0x18), 0, field<s32>(work, 0x4C), field<s32>(work, 0x50));
            field<s32>(work, 0x4C) = 0;
            field<s32>(work, 0x50) = 0;
        }
    }
    return result;
}

s32 nn::cec::MessageBox::writeBoxList()
{
    s32 fileSize;
    const char* ownTitleId = ((sead::SafeString*)this)->cstr();
    s32 result = openFile((s32)ownTitleId, cCecPathType_BoxList, 0x14, &fileSize);
    if ((s32)((u32)result >> 0x1F) == 0) {
        result = writeFile(&mBoxList, 0x18C);
        if ((s32)((u32)result >> 0x1F) == 0) {
            result = openFile(mTitleId, cCecPathType_BoxList, 0x12, &fileSize);
            if ((s32)((u32)result >> 0x1F) == 0) result = readFile(&mBoxList, 0x18C, &fileSize);
        }
    }
    return result;
}

s32 nn::cec::BoxName::parseTitleId()
{
    s32 characters[4];
    field<s32>(characters, 0x0) = 0;
    field<s32>(characters, 0x4) = 0;
    field<s32>(characters, 0x8) = 0;
    field<s32>(characters, 0xC) = 0;
    memcpy(characters, this, 9);
    s32 i = 0;
    s32 titleId = i;
    if (field<u8>(characters, 0x0) != 0) {
        do {
            u8 character = field<u8>(characters, i);
            titleId <<= 4;
            i++;
            s32 digit = (u32)(character - 0x30) > 9 ? character - 0x57 : character - 0x30;
            if ((u32)(digit - 1) < 0xF) titleId += digit;
        } while (field<u8>(characters, i) != 0);
    }
    data_003EF670 = titleId;
    return titleId;
}

// Asks the console's StreetPass program to stop and waits for up to a minute until it has.
s32 nn::cec::stopDaemon(bool isForced, bool isAsync)
{
    s32 event3;
    nn::Handle handle2;
    s32 event2;
    nn::Handle handle;
    s32 event;
    s32 state;
    s32 lock[1];
    s32 result;
    s32 v27;
    s32 v28;
    s32 count;
    s32 isFailed;
    s32 isLocked;
    if (!sIsCecInitialized && func_0023D524() == 0) {
        result = (s32)(s32)0xC8A10BF0;
    } else {
        field<s32>(lock, 0x0) = (s32)&sCecDaemonLock;
        if (tls() != sCecDaemonLock.mOwner) {
            for (;;) {
                count = ldrex((s32)&sCecDaemonLock);
                if (count <= 0) break;
                isFailed = strex(-count, (s32)&sCecDaemonLock);
                if (isFailed != 0) continue;
                isLocked = 1;
            L1C:;
                if (isLocked != 0) {
                    sCecDaemonLock.mOwner = tls();
                    goto L22;
                }
                sCecDaemonLock.enterImplWithoutBarrier();
                goto L22;
            }
            clrex();
            isLocked = 0;
            goto L1C;
        }
    L22:;
        data_00421290 = (S_00421290*)((u8*)data_00421290 + 0x1);
        if (!sIsCecDaemonSuspended) {
            s32 suspendResult = nn::ndm::suspend(0);
            if ((suspendResult & (s32)0x80000000) < 0) {
                (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
                return suspendResult;
            }
            nn::os::sleep((s32)((s64)((u64)(u32)0xF4240 * (u32)16)), 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)16)) >> 32));
            sIsCecDaemonSuspended = true;
        }
        if (!isAsync) {
            s32 waitNum = 0;
            s32 changeEvent = 0;
            event = 0;
            if ((nn::cec::ipcGetChangeStateEvent(&event) >> 0x1F) + 1 != 0) changeEvent = event;
            if (!isForced) {
                result = nn::cec::ipcStop(cCecCommand_Stop);
            } else {
                result = nn::cec::ipcStop(cCecCommand_StopForce);
            }
            handle.mValue = changeEvent;
            s32 waitResult = nn::svc::WaitSynchronizationN(&event2, &handle, 1, false, (s32)((s64)((u64)(u32)0x3B9ACA00 * (u32)1)), 0x3B9ACA00 * 0 + (s32)(((s64)((u64)(u32)0x3B9ACA00 * (u32)1)) >> 32));
            if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailedResult(waitResult);
            s32 v18 = (s32)(s32)0xFF800000;
            s32 v19 = waitResult << 0x16;
            if (v18 == v19) {
                for (;;) {
                    nn::cec::ipcGetState(&state);
                    v18 = state;
                    v19 = 1;
                    if (v18 == v19) goto L86;
                    v18 = waitNum;
                    v19 = 0x3C;
                    if (v18 > v19) break;
                    waitNum++;
                    handle2.mValue = changeEvent;
                    s32 retryResult = nn::svc::WaitSynchronizationN(&event3, &handle2, 1, false, (s32)((s64)((u64)(u32)0x3B9ACA00 * (u32)1)), 0x3B9ACA00 * 0 + (s32)(((s64)((u64)(u32)0x3B9ACA00 * (u32)1)) >> 32));
                    if ((s32)((u32)retryResult >> 0x1F) != 0) nn::err::handleFailedResult(retryResult);
                    v18 = (s32)(s32)0xFF800000;
                    v19 = retryResult << 0x16;
                    if (v18 != v19) goto L86;
                }
                result = (s32)(s32)0xC8A10BF0;
            }
        L86:;
            s32 v26 = changeEvent;
            if (v26 != 0) v27 = ::svc<0x23, 0x1>(v28, v26);
        } else if (!isForced) {
            result = nn::cec::ipcStop(cCecCommand_Stop);
        } else {
            result = nn::cec::ipcStop(cCecCommand_StopForce);
        }
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    }
    return result;
}

s32 memcmp(void* a, void* b, u32 size)
{
    u8 v;
    u8 v2;
    s32 v3;
    u8 v4;
    u8 v5;
L0_0:;
    if ((((s32)a | (s32)b) & 3) != 0) goto L1A;
L3:;
    if (size < 4) goto L1A;
    goto L5;
L1A:;
    if ((s32)size == 0) goto L1B_1;
    goto L1D;
L1B_1:;
    return 0;
L1D:;
    if ((s32)(size & 1) != 0) goto L1E_1;
    goto L20;
L1E_1:;
    size = (s32)size + 1;
    goto L24;
L20:;
    v = field<u8>(a, 0x0);
    a = (u8*)a + 0x1;
    v2 = field<u8>(b, 0x0);
    b = (u8*)b + 0x1;
    v3 = v - v2;
    if (v != v2) goto L2A;
L24:;
    v4 = field<u8>(a, 0x0);
    a = (u8*)a + 0x1;
    v5 = field<u8>(b, 0x0);
    b = (u8*)b + 0x1;
    v3 = v4 - v5;
    if (v4 != v5) goto L2A;
L28:;
    size = (s32)size - 2;
    if ((s32)size != 0) goto L20;
L2A:;
    return v3;
L5:;
    s32 v6 = field<s32>(a, 0x0);
    a = (u8*)a + 0x4;
    s32 v7 = field<s32>(b, 0x0);
    b = (u8*)b + 0x4;
    size = (s32)size - 4;
    if (v6 == v7) goto L3;
LA:;
    if ((u8)v6 != (u8)v7) goto LD_1;
    goto LE;
LD_1:;
    return (u8)v6 - (u8)v7;
LE:;
    if ((u16)v6 != (u16)v7) goto L13_1;
    goto L14;
L13_1:;
    return (u16)v6 - (u16)v7;
L14:;
    return (v6 & 0xFFFFFF) == (v7 & 0xFFFFFF) ? (s32)(((u32)v6 >> 0x18) - ((u32)v7 >> 0x18)) : (v6 & 0xFFFFFF) - (v7 & 0xFFFFFF);
}

s32 nn::cec::MessageBox::writeMetaInfo()
{
    s32 fileSize;
    s32 titleId = mTitleId;
    if (titleId == 0) return (s32)(s32)0xC8810BEA;
    s32 result = openFile(titleId, cCecPathType_BoxInfo, 0x14, &fileSize);
    if ((result & (s32)0x80000000) >= 0) result = writeFile(&mMetaInfo, 0x60);
    return result;
}

// Lets the console look for other consoles again.
s32 nn::cec::startDaemon(bool isFilterReset)
{
    s32 lock[1];
    s32 isFailed;
    s32 result = 0;
    if (!sIsCecInitialized && func_0023D524() == 0) {
        result = (s32)(s32)0xC8A10BF0;
    } else {
        field<s32>(lock, 0x0) = (s32)&sCecDaemonLock;
        if (tls() != sCecDaemonLock.mOwner) {
            s32 isLocked = 1;
            do {
                s32 count = ldrex((s32)&sCecDaemonLock);
                if (count <= 0) {
                    clrex();
                    isLocked = 0;
                    break;
                }
                isFailed = strex(-count, (s32)&sCecDaemonLock);
            } while (isFailed != 0);
            if (isLocked != 0) {
                sCecDaemonLock.mOwner = tls();
            } else {
                sCecDaemonLock.enterImplWithoutBarrier();
            }
        }
        data_00421290 = (S_00421290*)((u8*)data_00421290 + 0x1);
        if (isFilterReset) {
            s32 v7 = func_0023D524();
            if ((v7 | sIsCecDebugMode) == 0) {
                (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
                return (s32)(s32)0xC8810BEA;
            }
            result = nn::cec::ipcStart(cCecCommand_ResetFilter);
        }
        if (sIsCecDaemonSuspended) {
            s32 resumeResult = nn::ndm::resume(0);
            result = resumeResult;
            if ((resumeResult & (s32)0x80000000) < 0) {
                (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
                return result;
            }
            sIsCecDaemonSuspended = false;
        }
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    }
    return result;
}

void nn::cec::MessageBox::close(bool isDiscarded)
{
    s32 bufferLock[1];
    s32 lock[1];
    new (lock) nn::os::ScopedLock(&sCecBoxLock);
    if (!isDiscarded) {
        if (mTitleId != 0) {
            if (mIsInboxInfoCached) writeBoxInfo(0, &mInboxInfo);
            if (mIsOutboxInfoCached) writeBoxInfo(1, &mOutboxInfo);
            if (sIsCecBoxDataChanged) {
                openFile(mTitleId, cCecPathType_BoxProgramId, 0x14, (s32*)bufferLock);
                writeMetaInfo();
            }
        }
        setServiceData(mTitleId, NULL, 0, 5);
    }
    mTitleId = 0;
    field<s32>(this, 0x1FC) = 0;
    mInboxInfo.mInfoSize = 0;
    mInboxInfo.mBoxSizeMax = 0;
    mInboxInfo.mBoxSize = 0;
    mInboxInfo.mMessageNumMax = 0;
    mInboxInfo.mMessageNum = 0;
    mInboxInfo.mBatchNumMax = 0;
    mInboxInfo.mMessageSizeMax = 0;
    field<s32>(this, 0x3AC) = 0;
    mOutboxInfo.mInfoSize = 0;
    mOutboxInfo.mBoxSizeMax = 0;
    mOutboxInfo.mBoxSize = 0;
    mOutboxInfo.mMessageNumMax = 0;
    mOutboxInfo.mMessageNum = 0;
    mOutboxInfo.mBatchNumMax = 0;
    mOutboxInfo.mMessageSizeMax = 0;
    __aeabi_memclr((void*)mInboxHeaders, 0x18C);
    __aeabi_memclr((void*)mOutboxHeaders, 0x18C);
    field<s32>(this, 0x55C) = 0;
    mOutboxIndex.mMessageNum = 0;
    __aeabi_memclr((void*)mOutboxIndex.mMessageIds, 0x318);
    new (bufferLock) nn::os::ScopedLock(&sCecBufferLock);
    if (sIsCecInboxBufferAllocated) {
        nn::cec::free(mInboxBuffer);
        sIsCecInboxBufferAllocated = false;
    }
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)bufferLock))->~ScopedLock();
    new (bufferLock) nn::os::ScopedLock(&sCecBufferLock);
    if (sIsCecOutboxBufferAllocated) {
        nn::cec::free(mOutboxBuffer);
        sIsCecOutboxBufferAllocated = false;
    }
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)bufferLock))->~ScopedLock();
    mInboxInfo.mMagic = 0x6262;
    mOutboxInfo.mMagic = 0x6262;
    mOutboxIndex.mMagic = 0x6767;
    if (!isDiscarded) {
        nn::cec::startDaemon(false);
        sIsCecDaemonStopped = false;
    }
    sIsCecBoxDataChanged = false;
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
}

s32 nn::cec::MessageBox::readOutboxIndex()
{
    s32 fileSize;
    s32 readSize;
    if (mTitleId != 0) {
        readSize = 0;
        void* buffer = nn::cec::allocate(0x320, 4);
        s32* outFileSize = &fileSize;
        s32 openResult = openFile(mTitleId, cCecPathType_OutboxIndex, 2, outFileSize);
        if ((s32)(s32)0xFDC00000 != openResult << 0x16) {
            if (fileSize == 0 || ((s32)((u32)(openResult & 0x3FC00) >> 0xA) == 0x11 && (openResult & 0x3FF) >= 0x64 && (openResult & 0x3FF) <= 0xB3)) {
                if ((setServiceData(mTitleId, NULL, 0, 0) & (s32)0x80000000) < 0) {
                    nn::cec::free(buffer);
                    return 0;
                }
                outFileSize = &fileSize;
                openFile(mTitleId, cCecPathType_OutboxIndex, 2, outFileSize);
            }
            if (!buffer) {
                mOutboxIndex.mMessageNum = 0;
                return 0;
            }
            readFile(buffer, fileSize, &readSize);
            if (readSize != 0) copy8Bytes(&mOutboxIndex, buffer);
            if (mOutboxIndex.mMagic != 0x6767 || mOutboxIndex.mMessageNum != (s32)((u32)(fileSize - 8) >> 3)) {
                if ((setServiceData(mTitleId, NULL, 0, 0) & (s32)0x80000000) < 0) goto L19;
                openFile(mTitleId, cCecPathType_OutboxIndex, 2, &fileSize);
                readFile(buffer, fileSize, &readSize);
                copy8Bytes(&mOutboxIndex, buffer);
                if (mOutboxIndex.mMagic != 0x6767 || mOutboxIndex.mMessageNum != (s32)((u32)(fileSize - 8) >> 3)) {
                    mOutboxIndex.mMessageNum = 0;
                    goto L19;
                }
            }
            void* source = (u8*)buffer + 0x8;
            s32 i = 0;
            if (mOutboxIndex.mMessageNum != 0) {
                do {
                    copy8Bytes(&mOutboxIndex.mMessageIds[i], source);
                    i++;
                    source = (u8*)source + 0x8;
                } while ((u32)mOutboxIndex.mMessageNum > (u32)i);
            }
            nn::cec::free(buffer);
            return mOutboxIndex.mMessageNum;
        }
        if (!buffer) return 0;
    L19:;
        nn::cec::free(buffer);
    }
    return 0;
}

s32 nn::cec::MessageBox::writeBoxInfo(s32 boxType, nn::cec::BoxInfo* info)
{
    s32 fileSize;
    s32 openResult;
    s32 result;
    s32 titleId = mTitleId;
    if (titleId != 0) {
        if (boxType != 0) {
            openResult = openFile(titleId, cCecPathType_OutboxInfo, 0x14, &fileSize);
            if ((openResult & (s32)0x80000000) < 0) return openResult;
            s32 outboxResult = writeFile(info, 32);
            result = outboxResult;
            if ((outboxResult & (s32)0x80000000) >= 0) {
                s32 readOutboxResult = readBoxInfo(&mOutboxInfo, &mOutboxHeaders[0], mOutboxBuffer, 1);
                mIsOutboxInfoCached = false;
                return readOutboxResult;
            }
        } else {
            openResult = openFile(titleId, cCecPathType_InboxInfo, 0x14, &fileSize);
            if ((openResult & (s32)0x80000000) < 0) return openResult;
            s32 inboxResult = writeFile(info, 32);
            result = inboxResult;
            if ((inboxResult & (s32)0x80000000) >= 0) {
                s32 readInboxResult = readBoxInfo(&mInboxInfo, &mInboxHeaders[0], mInboxBuffer, 0);
                mIsInboxInfoCached = false;
                return readInboxResult;
            }
        }
        return result;
    }
    openResult = (s32)(s32)0xC8810BEA;
    return openResult;
}

bool nn::cec::MessageId::isEmpty()
{
    s32 isZero = 0;
    while (mCharacters[isZero] == 0 && mCharacters[isZero + 1] == 0) {
        isZero += 2;
        if (isZero >= 8) return true;
    }
    return false;
}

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

nn::cec::MessageId* nn::cec::copyMessageId(nn::cec::MessageId* out, nn::cec::MessageId* in)
{
    if (in) copy8Bytes(out, in);
    return out;
}

void* nn::cec::allocate(s32 size, s32 alignment)
{
    nn::fnd::IAllocator* sCecAllocator2 = sCecAllocator;
    return (void*)vcall<s32>(sCecAllocator2, 0x0, size, alignment);
}

void nn::cec::free(void* buffer)
{
    if (!buffer) return;
    nn::fnd::IAllocator* sCecAllocator2 = sCecAllocator;
    vcall<void>(sCecAllocator2, 0x4, (s32)buffer, (s32)sCecAllocator2);
}

s32 nn::cec::ipcStop(CecCommand command)
{
    if (sCecSystemSession != 0) return nn::cec::cmdSystemStop(command);
    if (sCecSession != 0) return nn::cec::cmdStop(command);
    return (s32)(s32)0xE0810BF8;
}

s32 nn::ndm::suspend(s32 daemon)
{
    if ((u32)daemon < 4) return nn::ndm::ipcSuspendDaemons(lsl(1, daemon));
    return (s32)(s32)0xD8E06BED;
}

s32 func_0023D524()
{
    return data_003EF678;
}

s32 nn::ndm::ipcSuspendDaemons(u32 daemons)
{
    s32 v2;
    field<s32>(tls(), 0x84) = daemons;
    field<s32>(tls(), 0x80) = 0x60040;
    s32 result = ::svc<0x32, 0x1>(v2, sNdmSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cec::MessageBox::openFile(s32 titleId, CecPathType pathType, s32 openFlags, s32* outSize)
{
    s32 result;
    s32 i = 0;
    do {
        result = nn::cec::ipcOpen(titleId, pathType, openFlags, outSize);
        s32 v3 = result & (s32)0x80000000;
        s32 v4 = 0;
        if (v3 < v4) {
            v3 = i;
            v4 = 2;
        }
        if (v3 >= v4 || result != (s32)(s32)0xC8A10BF0) break;
        nn::cec::stopDaemon(true, false);
        i++;
        sIsCecDaemonStopped = true;
    } while (i < 3);
    return result;
}

s32 nn::cec::MessageBox::readFile(void* buffer, s32 size, s32* outReadSize)
{
    s32 v = nn::cec::ipcRead(outReadSize, buffer, size);
    if (v != (s32)(s32)0xC8A10BF0) return v;
    nn::cec::stopDaemon(true, false);
    sIsCecDaemonStopped = true;
    return nn::cec::ipcRead(outReadSize, buffer, size);
}

s32 nn::cec::MessageBox::writeFile(void* buffer, s32 size)
{
    s32 v = nn::cec::ipcWrite(buffer, size);
    if (v != (s32)(s32)0xC8A10BF0) return v;
    nn::cec::stopDaemon(true, false);
    sIsCecDaemonStopped = true;
    return nn::cec::ipcWrite(buffer, size);
}
