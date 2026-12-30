#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { namespace NrvRailMoveMovement { class RailMoveMovementNrvMove; } }

// 0x4 bytes, as far as is known
class al::NrvRailMoveMovement::RailMoveMovementNrvMove : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036973C v00

};
