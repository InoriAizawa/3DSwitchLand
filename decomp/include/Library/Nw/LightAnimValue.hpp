#pragma once

#include "Types.hpp"

struct S_00343134;
struct S_00343564;
struct S_00343614;
struct S_00343614_0;
struct S_00343780;
namespace nw { namespace anim { class ResAnimGroupMemberPtr; } }

// 0xc bytes, as far as is known
struct S_00343134
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00343564
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_00343614_0
{
    u8 unk0[0x14];
    S_00343614* unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_00343614
{
    S_00343614_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00343780
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

namespace nw { namespace gfx { void setVertexLightAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value); } } // 00342FA0
namespace nw { namespace gfx { void setFragmentLightAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value); } } // 00343134
namespace nw { namespace gfx { void setMaterialColorAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value); } } // 003433E0
namespace nw { namespace gfx { void setHemiSphereLightAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value); } } // 00343564
namespace nw { namespace gfx { void setCameraProjectionAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value); } } // 00343614
namespace nw { namespace gfx { void setTextureCoordinatorAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value); } } // 00343780
