#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerWaterFlow.hpp"
#include "Player/PlayerWaterFlowBlend.hpp"

void PlayerWaterFlow::update(const sead::Vector3f& position)
{
    if (al::isInWater(position)) {
        rp::blendWaterFlow(&mVelocity, mFlowChecker, position);
        return;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}
