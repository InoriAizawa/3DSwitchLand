#pragma once

#include "Math/Vector.hpp"

class WalkerStateParam;
namespace al { class LiveActor; }

namespace rp { bool isFindPlayer(al::LiveActor* actor, const sead::Vector3f& front, WalkerStateParam* param); } // 00259750
