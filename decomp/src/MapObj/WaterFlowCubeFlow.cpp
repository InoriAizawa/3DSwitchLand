#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaShapeTypes.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"
#include "MapObj/WaterFlowCube.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void WaterFlowCube::calcFlow(sead::Vector3f* outFlow, const sead::Vector3f& position)
{
    sead::Vector3f localPos;
    mAreaShape->calcLocalPos(&localPos, position);
    outFlow->x = mBaseMtx.m[0][1];
    outFlow->y = mBaseMtx.m[1][1];
    outFlow->z = mBaseMtx.m[2][1];
    al::normalizeOrZero(outFlow);
    f32 rate = 1.0f - localPos.y * 0.001f;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    f32 endSpeed = mEndSpeed;
    outFlow->setMul(*outFlow, endSpeed + (mSpeed - endSpeed) * (rate * rate));
}

bool WaterFlowCube::isInFlow(const sead::Vector3f& position)
{
    al::AreaShape* areaShape = mAreaShape;
    return areaShape->isInVolume(position);
}

bool WaterFlowCube::isDead()
{
    return al::isDead(this);
}
