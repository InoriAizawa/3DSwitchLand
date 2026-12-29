#pragma once

#include "Types.hpp"

struct S_00216968_;
struct S_00216968_0;
struct S_0032ED60;
struct S_0032ED60__0;
struct S_00335AF4_0;
struct S_00335B5C;
struct S_00335B5C__0;
namespace al { class MessageTag; }
namespace al { class MessageTagData; }
namespace nw { namespace font { class PrintContext; } }

// 0x4 bytes, as far as is known
class al::MessageTag
{
public:
    MessageTag(nw::font::PrintContext* context); // 00244A28
    s32 getSize(); // 00244B08
    void* getParam(s32 offset); // 00244B1C
    s32 getParamU16(s32 index); // 00244B2C
    s32 getParamS32(s32 index); // 00216968
    bool isPageBreak(); // 002D5390

    al::MessageTagData* mData; // 0
};

// 0x6 bytes, as far as is known
struct S_0032ED60__0
{
    u8 unk0[0x4];
    u16 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0032ED60
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x4 bytes, as far as is known
struct S_00335B5C
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0xc bytes, as far as is known
struct S_00335B5C__0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00216968_
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00216968_0
{
    u8 unk0[0x2];
    u16 unk2; // 2
};

// 0x4 bytes, as far as is known
struct S_00335AF4_0
{
    u16 unk0; // 0
    u16 unk2; // 2
};
