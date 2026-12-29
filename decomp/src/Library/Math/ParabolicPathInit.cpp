#include "Library/Math/ParabolicPath.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::ParabolicPath::initFromUpVectorAddHeight(const sead::Vector3f& start, const sead::Vector3f& end, const sead::Vector3f& up, f32 height)
{
    sead::Vector3f diff;
    diff.setSub(end, start);
    f32 upDiff = up.x * diff.x + up.y * diff.y + up.z * diff.z;
    if (upDiff < 0.0f) upDiff = 0.0f;
    initFromUpVector(start, end, up, height + upDiff);
}
