#pragma once

#include "Library/Sead/CalendarTime.hpp"
#include "Types.hpp"

namespace nn { namespace cec { class MetaInfo; } }

// What the box is and how its messages are signed.
// 0x60 bytes, as far as is known
class nn::cec::MetaInfo
{
public:
    u16 mMagic; // 0
    u8 unk2[0x2];
    s32 mTitleId; // 4
    s32 mPrivateId; // 8
    u8 mFlags; // C
    u8 unkD[0x3];
    u8 mHmacKey[32]; // 10
    u8 unk30[0x4];
    nn::fnd::DateTimeParameters mLastAccessTime; // 34
    u8 unk40[0x20];
};
