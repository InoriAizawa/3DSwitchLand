#pragma once

#include "Types.hpp"

namespace al { class NerveAction; }
namespace al { class NerveKeeper; }
namespace alNerveFunction { class NerveActionCollector; }

// 0x8 bytes, as far as is known
class al::NerveAction
{
public:
    NerveAction(); // 00211BD0
    virtual void execute(al::NerveKeeper* nerveKeeper) {} // v00
    virtual void vf04() {} // 00336F64, v04
    virtual const char* getActionName() { return NULL; } // v08

    al::NerveAction* mNext; // 4
};

extern alNerveFunction::NerveActionCollector* sNerveActionCollector;
