#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { class PropellerCameraNrvWait; }

// 0x4 bytes, as far as is known
class al::PropellerCameraNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036B36C v00

};
