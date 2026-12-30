#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LayoutActor; }

namespace rp { void calcPlayerMiddleLayoutPos(sead::Vector2f* layoutPos); } // 002D0E18
namespace rp { bool isPlayerFigureRaccoonDogSpecial(); } // 002D0E84
namespace rp { void setPaneCollectCoin(al::LayoutActor* layout, const char* paneName, s32 serialIndex); } // 002D0E9C
