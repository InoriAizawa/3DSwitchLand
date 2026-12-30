#include "Library/Area/AreaShapeCylinder.hpp"

#include "Math/Vector.hpp"
#include "Types.hpp"

al::AreaShapeCylinder::AreaShapeCylinder()
{

}

bool al::AreaShapeCylinder::isInVolume(const sead::Vector3f& position)
{
    sead::Vector3f localPos;
    s32 v3;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    localPos.x = sead::Vector3f::zero.x;
    localPos.y = y;
    localPos.z = z;
    calcLocalPos(&localPos, position);
    f32 y2 = localPos.y;
    if (!(y2 < 0.0f) && y2 <= 500.0f) {
        f32 x5 = localPos.x;
        f32 z2 = localPos.z;
        if (x5 * x5 + z2 * z2 <= 250000.0f) {
            v3 = 1;
            return v3;
        }
    }
    v3 = 0;
    return v3;
}

bool al::AreaShapeCylinder::checkArrowCollision(sead::Vector3f* hitPos, const sead::Vector3f& start, const sead::Vector3f& end)
{
    return false;
}
