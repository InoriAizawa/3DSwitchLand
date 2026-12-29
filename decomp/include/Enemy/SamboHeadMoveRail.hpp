#pragma once

#include "Library/Effect/Effect.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

struct S_00323050;
struct S_0034F304;
struct S_0034F304_0;
class SamboHeadNrvTurnWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_00323050
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0034F304
{
    S_0034F304_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0034F304_0
{
    u8 unk0[0x4];
    S_001EA314 unk4; // 4
};

// 0x4 bytes, as far as is known
class SamboHeadNrvTurnWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034F31C v00

};
