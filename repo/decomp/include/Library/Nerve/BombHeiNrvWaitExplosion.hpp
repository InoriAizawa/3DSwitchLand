#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// Lies there until the fuse has burnt down; control starts the explosion.
// 0x4 bytes, as far as is known
class BombHeiNrvWaitExplosion : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00217F58 v00

};
