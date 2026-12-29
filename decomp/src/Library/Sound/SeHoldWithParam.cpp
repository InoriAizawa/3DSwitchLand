#include "Library/Sound/SeHoldWithParam.hpp"

#include "Item/Collider.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::tryHoldSeWithParam(al::IUseAudioKeeper* user, const sead::SafeString& actionName, s32 param)
{
    if (!user->getAudioKeeper()) return;
    user->getAudioKeeper()->holdSeByAction(actionName, param);
}

f32 al::isSameSign(f32 a, f32 b)
{
    return (f32)(u32)(a * b > 0.0f ? 1 : 0);
}

bool al::isCollidedGroundEdge(al::LiveActor* actor)
{
    s32 isEdge;
    al::Collider* collider = actor->mCollider;
    if (0.0f <= collider->mFloorDepth && !collider->mFloorHitInfo.isCollisionAtFace()) {
        isEdge = 1;
    } else {
        isEdge = 0;
    }
    return isEdge;
}
