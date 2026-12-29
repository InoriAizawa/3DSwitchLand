#pragma once

#include "Item/ItemType.hpp"
#include "Math/Vector.hpp"

namespace al { class LiveActor; }

namespace rp { void appearItemOnSpot(ItemType itemType, al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002CDE9C
