#include "Library/Nerve/ItemStateScaleNrvSpring.hpp"

#include "Item/ItemStateScale.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Types.hpp"

void ItemStateScale::updateSpring(f32 spring, f32 damping)
{
    f32 y = mScale.y;
    f32 newVelocityY = (mVelocityY + (1.0f - y) * spring) * damping;
    mVelocityY = newVelocityY;
    f32 newScaleY = y + newVelocityY;
    mScale.y = newScaleY;
    f32* scaleLimits = &mParam->mScaleMin;
    f32 scaleMin = *scaleLimits;
    f32 scaleMax = scaleLimits[1];
    if (newScaleY < scaleMin) {
        newScaleY = scaleMin;
    } else if (newScaleY > scaleMax) {
        newScaleY = scaleMax;
    }
    mScale.y = newScaleY;
    f32 scaleXZ = __builtin_sqrtf(1.0f / newScaleY);
    mScale.x = scaleXZ;
    mScale.z = scaleXZ;
}

void ItemStateScaleNrvSpring::execute(al::NerveKeeper* a1)
{
    ItemStateScale* host = (ItemStateScale*)a1->mHost;
    ItemStateScaleParam* param = host->mParam;
    host->updateSpring(param->mSpring, param->mDamping);
    host->tryEndSpring();
}
