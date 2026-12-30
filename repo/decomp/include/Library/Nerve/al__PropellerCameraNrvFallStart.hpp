#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { class PropellerCameraNrvFallStart; }

// 0x4 bytes, as far as is known
class al::PropellerCameraNrvFallStart : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 001941F4 v00

};
