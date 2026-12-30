#include "Library/Rail/RailClippingInit.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Rail/RailClippingInfo.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::initRailClippingInfo(sead::Vector3f* clippingTrans, al::LiveActor* actor, f32 margin, f32 interval)
{
    f32 clippingRadius;
    clippingRadius = 0.0f;
    al::calcRailClippingInfo(clippingTrans, &clippingRadius, actor, margin, interval);
    al::setClippingInfo(actor, clippingTrans, clippingRadius);
}

void al::calcJumpArcCoef(f32* quadCoef, f32* linearCoef, f32 maxHeight, f32 endHeight)
{
    f32 x6;
    f32 x = (maxHeight - endHeight) * maxHeight;
    if (x <= 0.0f) {
        *quadCoef = -maxHeight;
        *linearCoef = endHeight + maxHeight;
        return;
    }
    f32 absEndHeight = endHeight;
    if (!(endHeight > 0.0f)) absEndHeight = -absEndHeight;
    if (absEndHeight >= 0.0001f) {
        f32 endRate = (maxHeight + __builtin_sqrtf(x)) / endHeight;
        f32 otherRate = (maxHeight - __builtin_sqrtf(x)) / endHeight;
        if (!(0.0f <= endRate) || endRate > 1.0f) endRate = 0.0f <= otherRate && otherRate <= 1.0f ? otherRate : 1.0f;
        f32 quad = -maxHeight / (endRate * endRate);
        *quadCoef = quad;
        x6 = quad * (endRate * -2.0f);
    } else {
        x6 = maxHeight * 4.0f;
        *quadCoef = maxHeight * -4.0f;
    }
    *linearCoef = x6;
}
