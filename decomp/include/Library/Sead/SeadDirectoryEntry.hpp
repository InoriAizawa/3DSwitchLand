#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class DirectoryEntry; }

// 0x110 bytes, as far as is known
class sead::DirectoryEntry
{
public:
    ~DirectoryEntry(); // 002DD330

    sead::FixedSafeString<256> mName; // 0
    bool mIsDirectory; // 10C
    u8 unk10D[0x3];
};
