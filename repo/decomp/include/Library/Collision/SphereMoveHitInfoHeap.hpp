#pragma once

#include "Types.hpp"

namespace al { class SphereMoveHitInfo; }

namespace al { void adjustSphereMoveHitInfoHeap(al::SphereMoveHitInfo* hitInfos, s32 hole, s32 num, al::SphereMoveHitInfo value, void* isLess); } // 00204E20
