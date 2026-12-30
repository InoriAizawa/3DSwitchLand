#pragma once

#include "Library/Nw/LinkListImpl.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00231F10_;
struct S_00232388;
struct S_00232388_4;
struct S_00232408_4;
namespace nw { namespace anim { class ResAnimGroupMember; } }
namespace nw { namespace anim { class ResAnimGroupMemberPtr; } }
namespace nw { namespace ut { namespace internal { class LinkListNode; } } }

// 0x4 bytes, as far as is known
class nw::anim::ResAnimGroupMemberPtr
{
public:
    nw::anim::ResAnimGroupMember* mMember; // 0
};

// 0x24 bytes, as far as is known
struct S_00231F10_
{
    sead::Vector3f unk0; // 0
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
};

// 0x20 bytes, as far as is known
struct S_00232408_4
{
    S_00232408_4* unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x4];
    nw::ut::internal::LinkListImpl unk14; // 14
};

// 0x8 bytes, as far as is known
struct S_00232388
{
    u8 unk0[0x4];
    nw::ut::internal::LinkListNode* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00232388_4
{
    nw::ut::internal::LinkListNode* unk0; // 0
};

namespace nw { namespace gfx { void setAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value); } } // 00231F10
