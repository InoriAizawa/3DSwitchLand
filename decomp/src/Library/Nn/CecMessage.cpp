#include "Library/Nn/CecMessage.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/MessageBoxMessages.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nn::cec::Message::create(s32 titleId, s32 batchId, u8 typeFlag, u8 sendMode, u8 sendCount, u8 propagationCount)
{
    s32 result;
    if (titleId != 0) {
        mHeader.mTitleId = titleId;
        result = 0;
    } else {
        result = (s32)(s32)0xE0E10BFD;
    }
    if ((result & (s32)0x80000000) >= 0) {
        mHeader.mBatchId = batchId;
        mHeader.mTypeFlag = typeFlag;
        if (sendMode < 4) {
            result = 0;
            mHeader.mSendMode = sendMode;
        } else {
            result = (s32)(s32)0xE0E10BFD;
        }
        if ((result & (s32)0x80000000) >= 0) {
            mHeader.mSendCount = sendCount;
            mHeader.mPropagationCount = propagationCount;
            return (s32)(propagationCount > 1 && sendCount > 1 ? (void*)(s32)0xE0E10BEE : NULL);
        }
    }
    return result;
}

s32 nn::cec::Message::setExHeader(s32 type, s32 size, void* data)
{
    s32 result;
    nn::cec::MessageId messageId;
    nn::cec::MessageId messageId3(mHeader.mMessageId);
    nn::cec::MessageId messageId2(mHeader.mMessageId);
    if (!mIsReceived && messageId3.isEmpty()) {
        result = setExHeaderData(type, size, data);
        if ((result >> 0x1F) + 1 != 0) {
            updateSize();
            return 0;
        }
    } else {
        result = (s32)(s32)0xC8810BEA;
    }
    return result;
}

void nn::cec::Message::clear()
{
    s8 exHeaderNum = mExHeaderNum;
    if (exHeaderNum > 0) {
        s32 data = (s32)((u8*)this + 0x68);
        s32 size = (s32)((u8*)this + 0x64);
        if ((exHeaderNum & 1) != 0) {
            field<s32>(data, 0xC) = 0;
            data += 0xC;
            field<s32>(size, 0xC) = 0;
            size += 0xC;
        }
        s8 exHeaderNum2 = mExHeaderNum;
        s32 pairNum = exHeaderNum2 >> 1;
        if (pairNum != 0) {
            do {
                field<s32>(data, 0xC) = 0;
                field<s32>(size, 0xC) = 0;
                field<s32>(data, 0x18) = 0;
                data += 0x18;
                pairNum--;
                field<s32>(size, 0x18) = 0;
                size += 0x18;
            } while (pairNum != 0);
        }
    }
    __aeabi_memclr(this, 0x70);
    mBodySize = 0;
    mReceivedBody = NULL;
    mExHeaderNum = 0;
    mHeader.mMagic = 0x6060;
    mIsReceived = false;
}

s32 nn::cec::Message::readFrom(nn::cec::MessageHeader* buffer, s32 size)
{
    clear();
    mIsReceived = true;
    s32 result = (s32)(s32)0xC8E10BE9;
    if (buffer && (u32)size >= 0x70 && (u32)size <= 0x19000) {
        if (buffer->mMagic - 0x6000 != 0x60) {
            result = (s32)(s32)0xE0E10BFD;
        } else if ((u32)buffer->mMessageSize <= (u32)size) {
            memcpy(this, buffer, 0x70);
            s32 headerSize = mHeader.mHeaderSize;
            s32 restSize = headerSize - 0x70;
            if (headerSize != 0x70) {
                s32 exHeader = (s32)((u8*)buffer + 0x70);
                while (restSize != 0 && (u32)(mHeader.mHeaderSize - 0x70) >= (u32)restSize) {
                    s32 dataSize = field<s32>(exHeader, 0x4);
                    setExHeaderData(field<s32>(exHeader, 0x0), dataSize, (void*)(exHeader + 8));
                    s32 paddingSize = 4 - dataSize & 3;
                    restSize = restSize - (dataSize + paddingSize) - 8;
                    exHeader = dataSize + exHeader + paddingSize + 8;
                }
            }
            mHmacSize = 32;
            s32 headerSize2 = mHeader.mHeaderSize;
            s32 bodySize = mHeader.mBodySize;
            if ((u32)(mHeader.mMessageSize - (headerSize2 + bodySize)) < 32) return (s32)(s32)0xC8810BEF;
            mHmac = (u8*)buffer + bodySize + headerSize2;
            if (bodySize != 0) {
                mBodySize = bodySize;
                mBody = (u8*)buffer + headerSize2;
                updateSize();
            }
            return 0;
        }
    }
    return result;
}

s32 nn::cec::Message::setBody(void* body, s32 size)
{
    s32 result;
    if (!body) return (s32)(s32)0xE0E10BFD;
    if ((size & 3) == 0) {
        result = (s32)(s32)0xC8E10BE9;
        if ((u32)(size + 0x70) <= 0x19000 && (u32)size <= 0x18000) {
            nn::cec::MessageId messageId;
            nn::cec::MessageId messageId3(mHeader.mMessageId);
            nn::cec::MessageId messageId2(mHeader.mMessageId);
            if (mIsReceived || !messageId3.isEmpty()) return (s32)(s32)0xC8810BEA;
            mBodySize = size;
            mBody = body;
            mHeader.mBodySize = size;
            updateSize();
            return 0;
        }
    } else {
        result = (s32)(s32)0xC8A10BF2;
    }
    return result;
}

s32 nn::cec::Message::setExHeaderData(s32 type, s32 size, void* data)
{
    if ((u32)size > 0x2000) return (s32)(s32)0xC8E10BE9;
    if (!data) return (s32)(s32)0xE0E10BFD;
    s8 exHeaderNum = mExHeaderNum;
    if (exHeaderNum > 0) {
        s32 i = 0;
        while (mExHeaders[i].mType != type) {
            i++;
            if (exHeaderNum <= i) goto L1C;
        }
        s32 exHeader = (s32)((u8*)this + i * 12);
        field<s32>(exHeader, 0x74) = size;
        field<s32>(exHeader, 0x78) = (s32)data;
        return 0;
    }
L1C:;
    mExHeaders[exHeaderNum].mType = type;
    s8 exHeaderNum2 = mExHeaderNum;
    mExHeaders[exHeaderNum2].mSize = size;
    s8 exHeaderNum3 = mExHeaderNum;
    mExHeaders[exHeaderNum3].mData = data;
    mExHeaderNum = (u8)mExHeaderNum + 1;
    return 0;
}

nn::cec::Message::Message()
{
    mExHeaderNum = 0;
    mReceivedBody = NULL;
    mBodySize = 0;
    mBody = NULL;
    mHmac = NULL;
    mHmacSize = 0;
    mIsReceived = false;
    unk148 = 0;
    unk14C = 0;
    unk150 = 0;
    unk154 = 0;
    unk158 = 0;
    unk15C = 0;
    unk160 = 0;
    unk164 = 0;
    clear();
}
