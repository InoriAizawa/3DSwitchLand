#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Types.hpp"

struct S_C_003D875C_0;
struct S_C_003D875C_14;
namespace nw { namespace lyt { class AnimTransform; } }
namespace nw { namespace lyt { class AnimationLink; } }

// 0x18 bytes, as far as is known
struct S_C_003D875C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_C_003D875C_14
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
class nw::lyt::AnimationLink
{
public:
    nw::ut::internal::LinkListNode mLink; // 0
    nw::lyt::AnimTransform* mAnimTransform; // 8
    u16 mIndex; // C
    bool mIsDisabled; // E
    u8 unkF[0x1];
};
