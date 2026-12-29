#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class DemoEndRollNrvEnd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class DemoEndRollNrvCompletePhoto : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00361D7C v00

};

extern DemoEndRollNrvEnd sDemoEndRollNrvEnd;
