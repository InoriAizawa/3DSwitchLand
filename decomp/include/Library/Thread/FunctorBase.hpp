#pragma once

#include "Types.hpp"

struct S_0028EF30_0;
namespace al { class FunctorBase; }

// 0x8 bytes, as far as is known
struct S_0028EF30_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// Something to call later; what calls a member function has the object at 4 and the function's pointer behind it.
// 0x10 bytes, as far as is known
class al::FunctorBase
{
public:
    u8 unk0[0x4];
    void* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
