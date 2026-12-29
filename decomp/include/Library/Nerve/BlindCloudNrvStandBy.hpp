#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class BlindCloudNrvStandBy : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00350A44 v00
    virtual const char* getActionName(); // 00350A34 v08

};
