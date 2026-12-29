#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class PunpunStateMoveNrvJumpStartRecoverShell;
struct S_0032C34C;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
struct S_0032C34C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class PunpunStateMoveNrvJumpStartRecoverShell : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0032C34C v00

};

extern PunpunStateMoveNrvJumpStartRecoverShell sPunpunStateMoveNrvJumpStartRecoverShell;
extern al::Nerve sPunpunStateMoveNrvJump;
