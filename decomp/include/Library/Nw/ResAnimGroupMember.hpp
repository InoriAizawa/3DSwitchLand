#pragma once

#include "Library/Nw/AnimObjectType.hpp"
#include "Types.hpp"

namespace nw { namespace anim { class ResAnimGroupMember; } }

// One value that animations can change: the kind of object that it is in, and which one it is there.
// 0x1c bytes, as far as is known
class nw::anim::ResAnimGroupMember
{
public:
    u32 mTypeInfo; // 0
    u8 unk4[0x4];
    s32 mTargetOffset; // 8
    u8 unkC[0x4];
    AnimObjectType mObjectType; // 10
    s32 mMemberType; // 14
    u8 unk18[0x4];
};
