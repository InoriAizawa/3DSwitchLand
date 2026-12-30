#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { class PropellerCameraNrvFly; }

// 0x4 bytes, as far as is known
class al::PropellerCameraNrvFly : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 001946E4 v00

};
