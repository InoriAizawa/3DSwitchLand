#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

struct S_00177E08;
class WalkerStateChaseNrvChase;
class WalkerStateChaseNrvEnd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_00177E08
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class WalkerStateChaseNrvChase : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00177E08 v00

};

extern WalkerStateChaseNrvEnd sWalkerStateChaseNrvEnd;
