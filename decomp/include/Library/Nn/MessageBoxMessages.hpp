#pragma once

#include "Types.hpp"

struct S_001EFFEC__0;
struct S_001F0AC4;
namespace nn { namespace cec { class MessageHeader; } }
namespace nn { namespace cec { class MessageId; } }

// 0x2c bytes, as far as is known
struct S_001EFFEC__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x18];
    s32 unk24; // 24
    s32 unk28; // 28
};

// Eight characters that are different for each message.
// 0x8 bytes, as far as is known
class nn::cec::MessageId
{
public:
    MessageId(); // 002448A0
    MessageId(const nn::cec::MessageId& other); // 0023BFDC
    bool isEmpty(); // 0023CED8
    void clear(); // 00377CF0
    bool equals(nn::cec::MessageId* other); // 00338584

    char mCharacters[8]; // 0
};

// 0x8 bytes, as far as is known
struct S_001F0AC4
{
    u8 unk0[0x4];
    S_001F0AC4* unk4; // 4
};

// 0x70 bytes, as far as is known
class nn::cec::MessageHeader
{
public:
    u16 mMagic; // 0
    u8 unk2[0x2];
    s32 mMessageSize; // 4
    s32 mHeaderSize; // 8
    s32 mBodySize; // C
    s32 mTitleId; // 10
    s32 mTitleId2; // 14
    s32 mBatchId; // 18
    u8 unk1C[0x4];
    nn::cec::MessageId mMessageId; // 20
    s32 mVersion; // 28
    nn::cec::MessageId mMessageId2; // 2C
    u8 mTypeFlag; // 34
    u8 mSendMode; // 35
    bool mIsUnopened; // 36
    bool mIsNew; // 37
    u8 unk38[0x34];
    u8 mSendCount; // 6C
    u8 mPropagationCount; // 6D
    u16 mTag; // 6E
};
