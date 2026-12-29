#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

struct S_0018626C;
class WalkerStateWanderNrvWalk;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_0018626C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class WalkerStateWanderNrvWalk : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0018626C v00

};
