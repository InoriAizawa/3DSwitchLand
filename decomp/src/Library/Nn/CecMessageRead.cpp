#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Nn/CecMessage.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/MessageBoxMessages.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nn::cec::Message::getExHeader(s32 type, s32* outSize, void** outData)
{
    s8 exHeaderNum = mExHeaderNum;
    if (exHeaderNum != 0) {
        s32 i = 0;
        if (exHeaderNum > 0) {
            while (mExHeaders[i].mType != type) {
                i++;
                if (exHeaderNum <= i) return (s32)(s32)0xC8810BEF;
            }
            s32 exHeader = (s32)((u8*)this + i * 12);
            *outSize = field<s32>(exHeader, 0x74);
            *outData = (void*)field<s32>(exHeader, 0x78);
            return 0;
        }
    }
    return (s32)(s32)0xC8810BEF;
}

s32 nn::cec::Message::getMessageBody(void* buffer, s32 size)
{
    s32 bodySize = mBodySize;
    void* body = mBody;
    if ((u32)bodySize < (u32)size) size = bodySize;
    if (body) {
        memcpy(buffer, body, size);
    } else {
        memcpy(buffer, mReceivedBody, size);
    }
    return mBodySize;
}

s32 nn::cec::Message::writeTo(nn::cec::MessageHeader* buffer)
{
    memcpy(buffer, this, 0x70);
    void* p = (u8*)buffer + 0x70;
    s32 i = 0;
    if (mExHeaderNum > 0) {
        do {
            s32 v3 = (s32)((u8*)this + i * 12);
            copy8Bytes(p, (void*)(v3 + 0x70));
            memcpy((u8*)p + 0x8, (void*)field<s32>(v3, 0x78), field<s32>(v3, 0x74));
            s32 v6 = field<s32>(v3, 0x74);
            i++;
            p = (u8*)p + v6 + (4 - v6 & 3) + 0x8;
        } while (mExHeaderNum > i);
    }
    void* body = mBody;
    s32 bodySize = mBodySize;
    void* p2 = p;
    if (!body) body = mReceivedBody;
    memcpy(p2, body, bodySize);
    void* hmac = mHmac;
    void* p3 = (u8*)p + mBodySize;
    if (hmac) memcpy(p3, hmac, 32);
    return mHeader.mMessageSize;
}

bool nn::cec::MessageId::equals(nn::cec::MessageId* other)
{
    if (!other || memcmp(other, this, 8) != 0) return false;
    return true;
}
