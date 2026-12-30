#pragma once

#include "Types.hpp"

struct S_001CC958;
struct S_001CC958_C;
namespace al { class ExecuteTableHolderDraw; }
namespace al { class ExecuteTableHolderUpdate; }
namespace al { class FunctorBase; }

// 0x4 bytes, as far as is known
struct S_001CC958_C
{
    al::ExecuteTableHolderDraw* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001CC958
{
    u8 unk0[0x4];
    al::ExecuteTableHolderUpdate* unk4; // 4
    s32 unk8; // 8
    S_001CC958_C* unkC; // C
};

namespace al { void registerExecutorFunctor(const char* listName, const al::FunctorBase& functor); } // 001CC934
