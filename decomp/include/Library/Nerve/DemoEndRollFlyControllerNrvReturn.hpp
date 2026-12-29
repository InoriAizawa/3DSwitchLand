#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class DemoEndRollFlyControllerNrvEnd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class DemoEndRollFlyControllerNrvReturn : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035AD30 v00

};

extern DemoEndRollFlyControllerNrvEnd sDemoEndRollFlyControllerNrvEnd;
