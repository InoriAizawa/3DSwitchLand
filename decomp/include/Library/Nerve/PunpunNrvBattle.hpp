#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PunpunNrvBattleEnd;
class PunpunStateDownNrvInterval;
class PunpunStateDownNrvPressDown;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PunpunNrvBattle : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00348E80 v00

};

extern PunpunNrvBattleEnd sPunpunNrvBattleEnd;
extern PunpunStateDownNrvPressDown sPunpunStateDownNrvPressDown;
extern PunpunStateDownNrvInterval sPunpunStateDownNrvInterval;
