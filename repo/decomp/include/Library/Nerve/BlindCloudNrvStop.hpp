#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class BlindCloudNrvStop : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003509C8 v00
    virtual const char* getActionName(); // 003509B8 v08

};
