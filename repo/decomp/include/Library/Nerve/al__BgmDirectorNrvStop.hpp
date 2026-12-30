#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

struct S_001CEB00;
namespace al { class BgmDirectorNrvStop; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_001CEB00
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
class al::BgmDirectorNrvStop : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036AF48 v00
    void func_00377D9C(); // 00377D9C

};

s32 func_00377FB8(s32 a0); // 00377FB8
