#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PunpunStateShellAttackNrvRecoverShellStart;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PunpunStateShellAttackNrvBrake : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036BF44 v00

};

extern PunpunStateShellAttackNrvRecoverShellStart sPunpunStateShellAttackNrvRecoverShellStart;
