#include "Library/Area/AreaShapeSphere.hpp"

#include "Math/Vector.hpp"
#include "Types.hpp"

al::AreaShapeSphere::AreaShapeSphere()
{

}

bool al::AreaShapeSphere::isInVolume(const sead::Vector3f& position)
{
    sead::Vector3f localPos;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    localPos.x = sead::Vector3f::zero.x;
    localPos.y = y;
    localPos.z = z;
    calcLocalPos(&localPos, position);
    f32 x5 = localPos.x;
    f32 y2 = localPos.y;
    f32 z2 = localPos.z;
    return x5 * x5 + y2 * y2 + z2 * z2 <= 250000.0f ? 1 : 0;
}

bool al::AreaShapeSphere::checkArrowCollision(sead::Vector3f* hitPos, const sead::Vector3f& start, const sead::Vector3f& end)
{
    return false;
}
