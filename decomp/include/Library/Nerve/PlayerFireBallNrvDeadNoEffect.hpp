#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PlayerFireBallNrvDeadNoEffect : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035D78C v00
    virtual const char* getActionName(); // 0035D774 v08

};
