#pragma once

#include "Types.hpp"

class MiiTexture;
class MiiTextureEntry;
class MiiTextureHolder;
struct S_001C7424_4;
struct S_001C7424_4_8;
namespace cfl { class StoreData; }

// The pictures of Miis made so far, by Mii and background color.
// 0x10 bytes, as far as is known
class MiiTextureHolder
{
public:
    MiiTextureHolder(); // 001C74A4
    MiiTextureEntry* find(cfl::StoreData* mii, s32 color); // 0024D674
    void add(cfl::StoreData* mii, s32 width, s32 height, s32 format, s32 color); // 002651CC
    void* findTexture(cfl::StoreData* mii, s32 color); // 00265654
    void drawAll(s32 a1, s32 a2, s32 a3); // 001C7424

    MiiTextureEntry* mLast; // 0
    MiiTextureEntry* mFirst; // 4
    s32 mEntryNum; // 8
    bool mIsDrawn; // C
    u8 unkD[0x3];
};

// 0xc bytes, as far as is known
struct S_001C7424_4
{
    u8 unk0[0x4];
    S_001C7424_4* unk4; // 4
    S_001C7424_4_8* unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_001C7424_4_8
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x4];
    MiiTexture* unk18; // 18
};
