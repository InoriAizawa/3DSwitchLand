#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class PunpunStateMoveNrvLand;
struct S_0032C0E4;
struct S_0032C0E4_0;
struct S_0032C0E4_0_0;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_0032C0E4
{
    S_0032C0E4_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_0032C0E4_0_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_0032C0E4_0
{
    S_0032C0E4_0_0* unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
class PunpunStateMoveNrvLand : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0032C0E4 v00

};
