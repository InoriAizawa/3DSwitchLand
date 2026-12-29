#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class PunpunStateMoveNrvJump;
struct S_0032C250;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_0032C250
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class PunpunStateMoveNrvJump : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0032C250 v00

};
