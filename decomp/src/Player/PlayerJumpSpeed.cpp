#include "Player/PlayerJumpSpeed.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetControl.hpp"
#include "Types.hpp"

// The faster the player runs, the higher the jump.
f32 rp::calcJumpSpeed(const sead::Vector3f& velocity, const sead::Vector3f& upDir, f32 speedRate)
{
    sead::Vector3f velocityH;
    PlayerConst* playerConst = rp::getPlayerConst();
    al::verticalizeVec(&velocityH, upDir, velocity);
    f32 x5 = velocityH.x;
    f32 y = velocityH.y;
    f32 z = velocityH.z;
    f32 speed = __builtin_sqrtf(x5 * x5 + y * y + z * z) * speedRate;
    if (playerConst->getWalkSpeedMax() >= speed) {
        f32 walkRate = speed / playerConst->getWalkSpeedMax();
        if (walkRate < 0.0f) {
            walkRate = 0.0f;
        } else if (walkRate > 1.0f) {
            walkRate = 1.0f;
        }
        f32 x13 = playerConst->getJumpSpeedWalk() * walkRate;
        return x13 + playerConst->getJumpSpeedStand() * (1.0f - walkRate);
    }
    f32 x7 = velocityH.x;
    f32 y2 = velocityH.y;
    f32 z2 = velocityH.z;
    f32 overWalkSpeed = __builtin_sqrtf(x7 * x7 + y2 * y2 + z2 * z2) - playerConst->getWalkSpeedMax();
    f32 dashRate = overWalkSpeed / playerConst->getDashSpeedMax();
    if (dashRate < 0.0f) {
        dashRate = 0.0f;
    } else if (dashRate > 1.0f) {
        dashRate = 1.0f;
    }
    f32 dashRestRate = 1.0f - dashRate;
    f32 x11 = playerConst->getJumpSpeedWalk();
    return x11 * (1.0f + playerConst->getJumpSpeedDashAddRate() * (1.0f - dashRestRate * dashRestRate));
}
