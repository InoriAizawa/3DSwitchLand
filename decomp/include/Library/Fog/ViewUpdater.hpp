#pragma once

#include "Types.hpp"

struct S_001BD778;
struct S_001BD900_258_0;
struct S_001BD900_260_0;
struct S_001BD900_C;
struct S_001BD900_C_0;
namespace nw { namespace gfx { class ProjectionUpdater; } }
namespace nw { namespace gfx { class ViewUpdater; } }
namespace nw { namespace os { class IAllocator; } }

// 0x24 bytes, as far as is known
struct S_001BD778
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    s32 unk20; // 20
};

// 0x10 bytes, as far as is known
struct S_001BD900_258_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x18 bytes, as far as is known
struct S_001BD900_C_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_001BD900_260_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001BD900_C
{
    S_001BD900_C_0* unk0; // 0
};

// 0x8 bytes, as far as is known
class nw::gfx::ViewUpdater
{
public:
    u8 unk0[0x4];
    nw::os::IAllocator* mAllocator; // 4
};

// 0x8 bytes, as far as is known
class nw::gfx::ProjectionUpdater
{
public:
    u8 unk0[0x4];
    nw::os::IAllocator* mAllocator; // 4
};

extern u8 data_003D85BC[];
