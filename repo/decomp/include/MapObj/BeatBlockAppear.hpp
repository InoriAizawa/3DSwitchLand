#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class BeatBlockNrvAppear;
class BeatBlockNrvDisappear;
class BlockDragonNrvDown;
namespace al { class HitSensor; }
namespace al { class LiveActor; }

namespace al { bool isMsgKickKouraReflect(u32 msg); } // 002620AC
namespace rp { bool reflectFireBall(al::HitSensor* fireBall, al::HitSensor* self); } // 002620BC
namespace rp { bool isPlayingStarBgm(); } // 00262320
namespace rp { bool isBgmBeat(s32 division); } // 00262398
namespace al { f32 getMclAnimFrameRate(al::LiveActor* actor); } // 00262418
namespace al { f32 getSklAnimFrameRate(al::LiveActor* actor, s32 index); } // 00262434

extern BlockDragonNrvDown sBlockDragonNrvDown;
extern BeatBlockNrvAppear sBeatBlockNrvAppear;
extern BeatBlockNrvDisappear sBeatBlockNrvDisappear;
extern sead::Vector3f sPopCoinOffset;
extern sead::Vector3f sCountUpCoinOffset;
