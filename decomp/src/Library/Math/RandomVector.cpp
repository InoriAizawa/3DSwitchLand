#include "Library/Math/RandomVector.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::addRandomVector(sead::Vector3f* out, const sead::Vector3f& vec, f32 range)
{
    sead::Vector3f randomVec;
    sead::Vector3f vector;
    f32 x = -range + sGlobalRandom->getF32() * (range + range);
    f32 x2 = -range + sGlobalRandom->getF32() * (range + range);
    f32 x3 = sGlobalRandom->getF32();
    randomVec.x = x;
    randomVec.y = x2;
    randomVec.z = -range + x3 * (range + range);
    vector.setAdd(vec, randomVec);
    *out = vector;
}
