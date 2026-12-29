#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0024B9AC_0;
struct S_0024B9AC_220;
struct S_0024B9AC_220_0;
namespace nw { namespace gfx { class Model; } }

// 0xc bytes, as far as is known
struct S_0024B9AC_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x24 bytes, as far as is known
struct S_0024B9AC_220_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_0024B9AC_220
{
    S_0024B9AC_220_0* unk0; // 0
};

namespace al { sead::Matrix34f* getJointWorldMtxPtr(nw::gfx::Model* model, s32 jointIndex); } // 0024B9AC
