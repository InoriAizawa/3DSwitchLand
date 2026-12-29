#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { class PropellerCameraNrvAir; }

// 0x4 bytes, as far as is known
class al::PropellerCameraNrvAir : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036B1F0 v00

};
