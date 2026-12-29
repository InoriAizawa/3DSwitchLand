#include "Library/Collision/CollidedWallUtil.hpp"

#include "Item/Collider.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"

bool al::isCollidedWall_001DB554(al::LiveActor* actor)
{
    al::Collider* collider = actor->mCollider;
    return 0.0f <= collider->mWallDepth && (collider->mFlags & 16) != 0 ? 1 : 0;
}

bool al::isInPane(al::LayoutActor* actor, const char* paneName, const sead::Vector2f& position)
{
    return al::isInPane(al::getPane(actor, sead::SafeString(paneName)), position);
}
