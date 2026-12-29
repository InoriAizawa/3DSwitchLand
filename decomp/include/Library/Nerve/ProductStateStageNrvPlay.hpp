#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class ProductStateStageNrvPlay;
struct S_00326670;
struct S_00326670_0;
namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
struct S_00326670
{
    S_00326670_0* unk0; // 0
    u8 unk4[0x4];
};

// 0x64 bytes, as far as is known
struct S_00326670_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x4 bytes, as far as is known
class ProductStateStageNrvPlay : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00366D04 v00

};
