#include "Library/LiveActor/ActorOnGroundStep.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Item/Collider.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorStateParabolicMove.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__ActorStateParabolicMoveNrvMove.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::isOnGround_002684F8(al::LiveActor* actor, u32 step)
{
    al::Collider* collider = actor->mCollider;
    if (!collider) {
        sead::Vector3f* trans = &al::getTrans(actor);
        if (trans->y <= 0.0f) return true;
    } else if (0.0f <= collider->mFloorDepth || collider->mTimeInAir <= step) {
        return true;
    }
    return false;
}

bool al::ActorStateParabolicMove::isEnd()
{
    s32 isEnded;
    if (al::isNerve((al::LiveActor*)this, &sActorStateParabolicMoveNrvMove) && al::isGreaterEqualStep((al::IUseNerve*)this, mMoveTime)) {
        isEnded = 1;
    } else {
        isEnded = 0;
    }
    return isEnded;
}

bool rp::isInUpperScreen(const sead::Vector3f& trans)
{
    sead::Vector2f screenPos;
    s32 isInScreen;
    screenPos.x = 0.0f;
    screenPos.y = 0.0f;
    sead::Viewport* viewport = &al::getApplication()->mUpperViewport;
    sead::PerspectiveProjection* perspectiveProjection = al::getSceneProjection();
    al::getSceneLookAtCamera()->worldPosToScreenPos(&screenPos, trans, *perspectiveProjection, *viewport);
    f32 screenX = screenPos.x;
    if (screenX >= -200.0f && screenX + 0.0f <= 200.0f) {
        f32 screenY = screenPos.y;
        if (screenY - 0.0f >= -120.0f && screenY + 0.0f <= 120.0f) {
            isInScreen = 1;
            return isInScreen;
        }
    }
    isInScreen = 0;
    return isInScreen;
}
