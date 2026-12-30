#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PatapataWingWarperNrvEnd;
class PatapataWingWarperNrvWarp;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PatapataWingWarperNrvWarp : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00364244 v00

};

namespace al { void endCurrentObjectCamera(); } // 002D12AC

extern PatapataWingWarperNrvEnd sPatapataWingWarperNrvEnd;
