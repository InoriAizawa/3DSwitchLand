#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvRailDot { class RailDotNrvWait; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvRailDot::RailDotNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034C4E0 v00

};
