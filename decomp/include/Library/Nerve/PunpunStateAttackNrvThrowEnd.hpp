#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PunpunStateAttackNrvInterval;
class PunpunStateAttackNrvThrowWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PunpunStateAttackNrvThrowEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00367444 v00

};

extern PunpunStateAttackNrvInterval sPunpunStateAttackNrvInterval;
extern PunpunStateAttackNrvThrowWait sPunpunStateAttackNrvThrowWait;
