#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvRailDotEnd { class RailDotEndNrvWait; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvRailDotEnd::RailDotEndNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00353084 v00

};
