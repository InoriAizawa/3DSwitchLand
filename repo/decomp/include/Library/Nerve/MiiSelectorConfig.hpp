#pragma once

#include "Types.hpp"

// What the system's Mii selector is started with.
// 0x104 bytes, as far as is known
class MiiSelectorConfig
{
public:
    bool mIsCancelEnabled; // 0
    bool mIsGuestEnabled; // 1
    bool mIsTopScreen; // 2
    u8 unk3[0x5];
    char16 mTitle[65]; // 8
    u8 unk8A[0x2];
    bool mIsGuestPageFirst; // 8C
    u8 unk8D[0x3];
    u16 mInitialIndex; // 90
    u8 unk92[0x2];
    u8 mGuestWhitelist[6]; // 94
    u8 mMiiWhitelist[100]; // 9A
    u8 unkFE[0x2];
    u32 mMagic; // 100
};
