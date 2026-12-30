#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

struct S_C_003B2B0C_8;
namespace al { class NerveKeeper; }
namespace al { class SimpleLayoutAppearWaitNrvWait; }

// 0x4 bytes, as far as is known
struct S_C_003B2B0C_8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
class al::SimpleLayoutAppearWaitNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003725E8 v00

};
