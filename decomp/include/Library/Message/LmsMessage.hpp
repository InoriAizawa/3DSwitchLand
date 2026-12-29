#pragma once

#include "Types.hpp"

class LmsBinary;
class LmsBlock;
struct S_001109AC_C;
struct S_001109AC_C_0;
struct S_00110A00_C;
struct S_00110A00_C_0;

// 0x10 bytes, as far as is known
struct S_001109AC_C
{
    S_001109AC_C_0* unk0; // 0
    u8 unk4[0xc];
};

// 0x10 bytes, as far as is known
struct S_00110A00_C
{
    S_00110A00_C_0* unk0; // 0
    u8 unk4[0xc];
};

// 0x4 bytes, as far as is known
struct S_00110A00_C_0
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001109AC_C_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 14 is the colors' block in a project and the texts' block in a message file.
// 0x40 bytes, as far as is known
class LmsBinary
{
public:
    u8* mData; // 0
    s32 mFileSize; // 4
    u8 mEncoding; // 8
    u8 unk9[0x1];
    u16 mBlockNum; // A
    LmsBlock* mBlocks; // C
    s32 mLabelBlock; // 10
    s32 mDataBlock; // 14
    s32 mAttributeLabelBlock; // 18
    s32 mAttributeBlock; // 1C
    s32 mAttributeListBlock; // 20
    s32 mTagGroupBlock; // 24
    s32 mTagBlock; // 28
    s32 mTagParameterBlock; // 2C
    s32 mTagListBlock; // 30
    s32 mStyleBlock; // 34
    s32 mStyleLabelBlock; // 38
    s32 mContentBlock; // 3C
};

const char* LMS_GetTextByLabel(LmsBinary* message, const char* label); // 001109AC
s32 LMS_GetTextNum(LmsBinary* message); // 00110A00
s32 LMS_GetTextSize(LmsBinary* message, s32 index); // 00110A1C
LmsBinary* LMS_InitMessage(void* data); // 00110B24
