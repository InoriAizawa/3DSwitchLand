#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class PunpunStateMoveNrvFall;
struct S_0032C134;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_0032C134
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class PunpunStateMoveNrvFall : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0032C134 v00

};
