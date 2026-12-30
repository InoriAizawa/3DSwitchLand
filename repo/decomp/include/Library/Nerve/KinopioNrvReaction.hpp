#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class KinopioNrvReaction;
struct S_C_003BFF44_74;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_C_003BFF44_74
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
class KinopioNrvReaction : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034BC80 v00

};
