#pragma once

#include "Types.hpp"

struct S_002B3494_1C;
struct S_002B3494_1C_0;
struct S_002B3494_30;
namespace nw { namespace gfx { class CalculatedTransform; } }
namespace nw { namespace gfx { class TransformPose; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x40 bytes, as far as is known
struct S_002B3494_30
{
    u8 unk0[0x30];
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0x10 bytes, as far as is known
struct S_002B3494_1C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002B3494_1C
{
    S_002B3494_1C_0* unk0; // 0
};

// 0x10 bytes, as far as is known
class nw::gfx::TransformPose
{
public:
    nw::os::IAllocator* mAllocator; // 0
    nw::gfx::CalculatedTransform* mBegin; // 4
    nw::gfx::CalculatedTransform* mEnd; // 8
    u32 mCapacity; // C
};

extern nw::ut::internal::RuntimeTypeInfo sBasicSkeletonTypeInfo;
