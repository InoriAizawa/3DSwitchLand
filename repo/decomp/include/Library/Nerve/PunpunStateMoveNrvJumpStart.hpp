#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class PunpunStateMoveNrvJumpStart;
struct S_001665A8;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_001665A8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class PunpunStateMoveNrvJumpStart : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 001665A8 v00

};
