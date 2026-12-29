#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PunpunStateShellAttackNrvAirWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PunpunStateShellAttackNrvJump : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00198F38 v00

};

extern PunpunStateShellAttackNrvAirWait sPunpunStateShellAttackNrvAirWait;
