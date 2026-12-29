#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

struct S_00125ACC_44;
struct S_00125ACC_44_0;
class TitleSceneNrvStreetPassConfig;
namespace al { class NerveKeeper; }

// 0x14 bytes, as far as is known
struct S_00125ACC_44_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00125ACC_44
{
    S_00125ACC_44_0* unk0; // 0
};

// 0x4 bytes, as far as is known
class TitleSceneNrvStreetPassConfig : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00354290 v00

};
