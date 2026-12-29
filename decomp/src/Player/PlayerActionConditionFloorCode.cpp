#include "Player/PlayerActionConditionFloorCode.hpp"

#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PlayerDamageInvalidTimer.hpp"
#include "Types.hpp"

PlayerActionConditionFloorCode::PlayerActionConditionFloorCode(PlayerCollision* collision, s32 floorCode, PlayerDamageInvalidTimer* damageInvalidTimer)
{
    mCollision = collision;
    mFloorCode = floorCode;
    mDamageInvalidTimer = damageInvalidTimer;
}

bool PlayerActionConditionFloorCode::isMet()
{
    PlayerDamageInvalidTimer* damageInvalidTimer = mDamageInvalidTimer;
    if (damageInvalidTimer && damageInvalidTimer->isInvalid()) return false;
    return rp::isPlayerCollidedFloorCode(mCollision, mFloorCode);
}
