#pragma once

#include "Types.hpp"

struct S_0024DA78;
struct S_0024DA78_;
namespace sead { class Color4u8; }

// 0xc bytes, as far as is known
struct S_0024DA78
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_0024DA78_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
class sead::Color4u8
{
public:
    Color4u8(); // 002F25C8
    void setf(f32 r_, f32 g_, f32 b_, f32 a_); // 0024DB60

    u8 a; // 0
    u8 b; // 1
    u8 g; // 2
    u8 r; // 3
};
