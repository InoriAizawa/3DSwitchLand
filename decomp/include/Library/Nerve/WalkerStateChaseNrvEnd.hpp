#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

struct S_0032C50C;
class WalkerStateChaseNrvEnd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_0032C50C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class WalkerStateChaseNrvEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0032C50C v00

};
