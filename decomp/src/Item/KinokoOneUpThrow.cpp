#include "Item/KinokoOneUp.hpp"
#include "Math/Vector.hpp"

void KinokoOneUp::startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity)
{
    appearPopUpForward(trans, quat);
}
