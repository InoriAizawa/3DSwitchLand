#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PunpunStateShellAttackNrvJumpStart;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PunpunStateShellAttackNrvSpinSign : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036BEE8 v00

};

extern PunpunStateShellAttackNrvJumpStart sPunpunStateShellAttackNrvJumpStart;
