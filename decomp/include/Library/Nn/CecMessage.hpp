#pragma once

#include "Library/Nn/MessageBoxMessages.hpp"
#include "Library/Nn/MessageExHeader.hpp"
#include "Types.hpp"

namespace nn { namespace cec { class Message; } }

// One StreetPass message: header, up to 16 extra headers and the body.
// 0x168 bytes, as far as is known
class nn::cec::Message
{
public:
    Message(); // 001F2980
    s32 getMessageBody(void* buffer, s32 size); // 00338484
    s32 create(s32 titleId, s32 batchId, u8 typeFlag, u8 sendMode, u8 sendCount, u8 propagationCount); // 001F2524
    s32 setExHeader(s32 type, s32 size, void* data); // 001F25A8
    void clear(); // 001F2640
    s32 readFrom(nn::cec::MessageHeader* buffer, s32 size); // 001F26C8
    s32 setBody(void* body, s32 size); // 001F2800
    s32 setExHeaderData(s32 type, s32 size, void* data); // 001F28CC
    s32 getExHeader(s32 type, s32* outSize, void** outData); // 00338414
    s32 writeTo(nn::cec::MessageHeader* buffer); // 003384CC
    void copyHeaderTo(nn::cec::MessageHeader* outHeader); // 00292338
    s32 updateSize(); // 0023BEF8

    nn::cec::MessageHeader mHeader; // 0
    nn::cec::MessageExHeader mExHeaders[16]; // 70
    s8 mExHeaderNum; // 130
    u8 unk131[0x1];
    bool mIsReceived; // 132
    u8 unk133[0x1];
    void* mReceivedBody; // 134
    s32 mBodySize; // 138
    void* mBody; // 13C
    void* mHmac; // 140
    s32 mHmacSize; // 144
    s32 unk148; // 148
    s32 unk14C; // 14C
    s32 unk150; // 150
    s32 unk154; // 154
    s32 unk158; // 158
    s32 unk15C; // 15C
    s32 unk160; // 160
    s32 unk164; // 164
};
