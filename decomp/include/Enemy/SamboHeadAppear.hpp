#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

struct S_C_003BC40C_60;
struct S_C_003BC40C_60_0;
struct S_C_003BC40C_60_0_0;
class SamboBodyNrvLand;
class SamboHeadNrvRise;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_C_003BC40C_60
{
    S_C_003BC40C_60_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_C_003BC40C_60_0_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003BC40C_60_0
{
    S_C_003BC40C_60_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
class SamboBodyNrvLand : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034F008 v00

};

extern SamboHeadNrvRise sSamboHeadNrvRise;
