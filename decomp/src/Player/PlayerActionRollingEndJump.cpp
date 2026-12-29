#include "Player/PlayerActionRollingEndJump.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionJump.hpp"
#include "Player/PlayerActionMove_8.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerGroundSpeedAverage.hpp"
#include "Player/PlayerMoveDistance.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

void PlayerActionRollingEndJump::setup()
{
    sead::Vector3f velocityH;
    PlayerProperty* property = mParts->mProperty;
    al::verticalizeVec(&velocityH, property->mOppositeGravity, property->mVelocity);
    PlayerConst* playerConst = rp::getPlayerConst();
    f32 x5 = velocityH.x;
    f32 y = velocityH.y;
    f32 z = velocityH.z;
    if (__builtin_sqrtf(x5 * x5 + y * y + z * z) > playerConst->getDashSpeedMax()) {
        sead::Vector3f* vector3f = &mParts->mProperty->mVelocity;
        vector3f->setSub(*vector3f, velocityH);
        PlayerConst* playerConst2 = rp::getPlayerConst();
        f32 dashSpeedMax8 = playerConst2->getDashSpeedMax();
        f32 x10 = velocityH.x;
        f32 y2 = velocityH.y;
        f32 z2 = velocityH.z;
        f32 speedH = __builtin_sqrtf(x10 * x10 + y2 * y2 + z2 * z2);
        if (speedH > 0.0f) {
            f32 rate = dashSpeedMax8 / speedH;
            velocityH.x = x10 * rate;
            velocityH.y = y2 * rate;
            velocityH.z = z2 * rate;
        }
        sead::Vector3f* vector3f2 = &mParts->mProperty->mVelocity;
        vector3f2->setAdd(*vector3f2, velocityH);
    }
    PlayerActionJump::setup();
}

PlayerActionRollingEndJump::PlayerActionRollingEndJump(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerJumpCounter* jumpCounter, PlayerGroundSpeedAverage* groundSpeedAverage, PlayerActionMove_8* moveFrameResetter, PlayerMoveDistance* moveDistance)
    : PlayerActionJump(parts, flag, jumpCounter, groundSpeedAverage, moveFrameResetter, moveDistance)
{

}
