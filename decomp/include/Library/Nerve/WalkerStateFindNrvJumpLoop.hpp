#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

struct S_0032E5E4;
class WalkerStateFindNrvJumpLoop;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_0032E5E4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class WalkerStateFindNrvJumpLoop : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0032E5E4 v00

};
