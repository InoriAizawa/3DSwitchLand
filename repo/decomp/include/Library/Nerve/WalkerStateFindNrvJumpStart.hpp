#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

struct S_0032E6AC;
class WalkerStateFindNrvJumpStart;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_0032E6AC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class WalkerStateFindNrvJumpStart : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0032E6AC v00

};
