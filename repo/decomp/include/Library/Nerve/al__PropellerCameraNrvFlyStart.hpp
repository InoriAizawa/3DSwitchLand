#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { class PropellerCameraNrvFly; }
namespace al { class PropellerCameraNrvFlyStart; }

// 0x4 bytes, as far as is known
class al::PropellerCameraNrvFlyStart : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00194370 v00

};

extern al::PropellerCameraNrvFly sPropellerCameraNrvFly;
