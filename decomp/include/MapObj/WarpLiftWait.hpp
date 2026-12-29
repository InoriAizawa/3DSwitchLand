#pragma once

#include "Library/Nerve/NerveAction.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
struct S_002CF5C0;
struct S_002CF5C0_0;
struct S_002CF5C0_0_0;
class WarpLiftNrvWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_002CF5C0
{
    S_002CF5C0_0* unk0; // 0
};

// 0x88 bytes, as far as is known
struct S_002CF5C0_0_0
{
    u8 unk0[0x84];
    s32 unk84; // 84
};

// 0x4 bytes, as far as is known
struct S_002CF5C0_0
{
    S_002CF5C0_0_0* unk0; // 0
};

// 0x8 bytes, as far as is known
class WarpLiftNrvWait : public al::NerveAction
{
public:
    virtual void execute(al::NerveKeeper* nerveKeeper); // 0034DF20 v00
    virtual const char* getActionName(); // 0034DF10 v08

};

namespace rp { bool isPuppetHoldSquat(PlayerBindPuppet* puppet); } // 002CF1A0
namespace rp { void endBindSquatAndPuppetNull(PlayerBindPuppet** puppet); } // 002CF5C0
