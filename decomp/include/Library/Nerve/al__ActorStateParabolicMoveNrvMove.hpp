#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class ActorStateParabolicMoveNrvMove; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class al::ActorStateParabolicMoveNrvMove : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0037171C v00

};
