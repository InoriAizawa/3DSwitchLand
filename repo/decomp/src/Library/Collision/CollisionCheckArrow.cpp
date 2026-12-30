#include "Library/Collision/CollisionCheckArrow.hpp"

#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

s32 al::checkStrikeArrow(const sead::Vector3f& start, const sead::Vector3f& arrow, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::CollisionDirector* collisionDirector = liveActorKit->mCollisionDirector;
    collisionDirector->mPartsFilter = partsFilter;
    collisionDirector->mTriangleFilter = triangleFilter;
    return collisionDirector->checkStrikeArrow(start, arrow);
}
