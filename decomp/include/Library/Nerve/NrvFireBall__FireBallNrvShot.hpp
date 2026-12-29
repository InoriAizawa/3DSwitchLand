#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvFireBall { class FireBallNrvShot; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvFireBall::FireBallNrvShot : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034CD50 v00

};
