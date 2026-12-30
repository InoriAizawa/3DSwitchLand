#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PatapataWingWarperNrvJump;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PatapataWingWarperNrvStart : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003642B8 v00

};

extern PatapataWingWarperNrvJump sPatapataWingWarperNrvJump;
