#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class EffectObjSwitchNrvOff;
namespace al { class NerveKeeper; }

// Lets the effect run for a second, then turns it off.
// 0x4 bytes, as far as is known
class EffectObjSwitchNrvOn : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035EB88 v00

};

extern EffectObjSwitchNrvOff sEffectObjSwitchNrvOff;
