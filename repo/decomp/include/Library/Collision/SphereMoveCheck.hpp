#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class CollisionPartsFilterBase; }
namespace al { class SphereMoveHitInfo; }
namespace al { class SphereMoveTriangleFilter; }
namespace al { class TriangleFilterBase; }

namespace al { s32 checkStrikeSphereMove(al::SphereMoveHitInfo* hitInfos, s32 maxHitInfoNum, const sead::Vector3f& position, const sead::Vector3f& moveVec, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter, f32 radius); } // 00269A58
namespace al { void turnQuatUpToDir(sead::Quatf* outQuat, const sead::Quatf& quat, const sead::Vector3f& dir, f32 rate); } // 0026A7E0

extern al::SphereMoveTriangleFilter sSphereMoveTriangleFilter;
