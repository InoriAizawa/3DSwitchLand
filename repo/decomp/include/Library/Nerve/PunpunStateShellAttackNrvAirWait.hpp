#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PunpunStateShellAttackNrvFall;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PunpunStateShellAttackNrvAirWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036C0C4 v00

};

extern PunpunStateShellAttackNrvFall sPunpunStateShellAttackNrvFall;
