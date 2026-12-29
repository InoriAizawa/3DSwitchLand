#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }
namespace sead { class Color4f; }

namespace rp { void updateCoinRotateInWater(al::LiveActor* actor, const sead::Quatf& startQuat, f32 addDegree); } // 00214648
namespace rp { bool tryAppearCountUpCoinAtStep7(al::LiveActor* actor); } // 00214678
namespace nw { namespace ut { u32 convertColorToRGBA8(const sead::Color4f& color); } } // 002146AC
