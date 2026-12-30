#pragma once

#include "Types.hpp"

namespace al { class Se; }
namespace al { class SeUpdaterOneShot; }

// Sounds that are started once need no updating.
// 0x4 bytes, as far as is known
class al::SeUpdaterOneShot
{
public:
    virtual void vf00(); // 001E7E70 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void update(al::Se* se); // 00336B38 v08
    virtual void updateBySound(al::Se* se); // 001E7E6C v0C

};
