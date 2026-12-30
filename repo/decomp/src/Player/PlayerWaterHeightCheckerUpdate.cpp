#include "Item/ItemAppearKinokoSuper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerWaterHeightChecker.hpp"
#include "Types.hpp"

// Looks for the water's surface up to 400 above the position.
void PlayerWaterHeightChecker::update(const sead::Vector3f& position, const sead::Vector3f& upVec)
{
    sead::Vector3f vector;
    mIsFoundSurface = al::calcWaterSurfacePos(&mSurfacePos, position, NULL, 400.0f);
    vector.setSub(mSurfacePos, position);
    mHeight = upVec.x * vector.x + upVec.y * vector.y + upVec.z * vector.z;
}
