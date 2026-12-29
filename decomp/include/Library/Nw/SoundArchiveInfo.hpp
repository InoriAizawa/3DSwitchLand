#pragma once

#include "Types.hpp"

struct S_00214A58_;
namespace nw { namespace snd { namespace internal { class OptionalParameters; } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::OptionalParameters
{
public:
    bool getValue(u32* outValue, s32 bit); // 00214A58

    u32 mBits; // 0
};

// 0x4 bytes, as far as is known
struct S_00214A58_
{
    s32 unk0; // 0
};
