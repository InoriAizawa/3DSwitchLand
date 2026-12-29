#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// Until the stage switch turns it on.
// 0x4 bytes, as far as is known
class LiftGeyserStepNrvStandBy : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035D5E8 v00
    virtual const char* getActionName(); // 0035D5D8 v08

};
