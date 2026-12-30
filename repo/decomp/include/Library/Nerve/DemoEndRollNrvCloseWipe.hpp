#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class DemoEndRollNrvCompletePhoto;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class DemoEndRollNrvCloseWipe : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00361C2C v00

};

extern DemoEndRollNrvCompletePhoto sDemoEndRollNrvCompletePhoto;
