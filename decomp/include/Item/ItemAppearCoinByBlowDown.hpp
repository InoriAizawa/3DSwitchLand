#pragma once

#include "Math/Vector.hpp"

class EnemyStateBlowDown;
class WaterFlowChecker;
namespace al { class LiveActor; }

namespace rp { void appearCoinByBlowDown(al::LiveActor* actor, const sead::Vector3f& trans, EnemyStateBlowDown* state); } // 002CD1F8
namespace rp { void calcWaterFlow(sead::Vector3f* outFlow, WaterFlowChecker* flowChecker, const sead::Vector3f& position); } // 002CD200
