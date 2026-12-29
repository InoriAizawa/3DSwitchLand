#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
namespace al { class LiveActor; }

namespace rp { void appearCountUpCoinThreeByBlowDown(al::LiveActor* actor, EnemyStateBlowDown* state); } // 002CD420
namespace rp { void appearCountUpCoinThreeByMsg(al::LiveActor* actor, const sead::Vector3f& trans, u32 msg); } // 002CD444
