#pragma once

#include "Types.hpp"

class DossunTailNrvFall;
class DossunTailNrvFallSign;
class DossunTailNrvJump;
class DossunTailNrvJumpSign;
class DossunTailNrvLand;
class DossunTailNrvTurn;
class DossunTailNrvWait;
namespace al { class LiveActor; }

namespace al { f32 calcRailSectionRate(al::LiveActor* actor); } // 001D24FC
namespace al { f32 getSklAnimFrame(al::LiveActor* actor, s32 index); } // 00262530

extern DossunTailNrvWait sDossunTailNrvWait;
extern DossunTailNrvJumpSign sDossunTailNrvJumpSign;
extern DossunTailNrvJump sDossunTailNrvJump;
extern DossunTailNrvFallSign sDossunTailNrvFallSign;
extern DossunTailNrvFall sDossunTailNrvFall;
extern DossunTailNrvLand sDossunTailNrvLand;
extern DossunTailNrvTurn sDossunTailNrvTurn;
