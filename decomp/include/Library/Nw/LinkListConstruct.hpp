#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Types.hpp"

struct S_00392A68;
struct S_00392A80;
struct S_00392A98;
struct S_00392AC8;
namespace nw { namespace ut { namespace internal { class LinkListImpl; } } }

// 0xc bytes, as far as is known
struct S_00392A98
{
    s32 unk0; // 0
    nw::ut::internal::LinkListNode unk4; // 4
};

// 0xc bytes, as far as is known
struct S_00392A68
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00392A80
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00392AC8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace nw { namespace snd { namespace internal { namespace driver { void constructEffectList(nw::ut::internal::LinkListImpl* list); } } } } // 00392A68
namespace nw { namespace snd { void constructPriorityList(nw::ut::internal::LinkListImpl* list); } } // 00392A80
namespace nw { namespace snd { void constructStreamPriorityList(nw::ut::internal::LinkListImpl* list); } } // 00392A98
namespace nw { namespace snd { void constructSequencePriorityList(nw::ut::internal::LinkListImpl* list); } } // 00392AB0
namespace nw { namespace snd { namespace internal { void constructTaskList(nw::ut::internal::LinkListImpl* list); } } } // 00392AC8
namespace nw { namespace snd { void constructWavePriorityList(nw::ut::internal::LinkListImpl* list); } } // 00392AE0
