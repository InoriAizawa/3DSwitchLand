#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { class PropellerCameraNrvStandBy; }

// The player wears a propeller box, but has not left the ground yet.
// 0x4 bytes, as far as is known
class al::PropellerCameraNrvStandBy : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036B2F4 v00

};
