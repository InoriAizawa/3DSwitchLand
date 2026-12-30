#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PunpunStateShellAttackNrvJump;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PunpunStateShellAttackNrvJumpStart : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036BF90 v00

};

extern PunpunStateShellAttackNrvJump sPunpunStateShellAttackNrvJump;
