#pragma once

#include "Library/Nw/LinkListImpl.hpp"

struct S_002BE8E0_4;
namespace nw { namespace snd { namespace internal { class SoundInstanceManager; } } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x4 bytes, as far as is known
struct S_002BE8E0_4
{
    S_002BE8E0_4* unk0; // 0
};

// 0x18 bytes, as far as is known
class nw::snd::internal::SoundInstanceManager
{
public:
    nw::ut::internal::LinkListImpl mPriorityList; // 0
    nw::ut::internal::LinkListImpl mFreeList; // C
};

extern nw::ut::internal::RuntimeTypeInfo sStreamSoundTypeInfo;
