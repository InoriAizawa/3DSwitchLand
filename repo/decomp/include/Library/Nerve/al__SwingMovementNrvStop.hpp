#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }
namespace al { class SwingMovementNrvMove; }
namespace al { class SwingMovementNrvStop; }

// 0x4 bytes, as far as is known
class al::SwingMovementNrvStop : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003611E8 v00

};

extern al::SwingMovementNrvMove sSwingMovementNrvMove;
