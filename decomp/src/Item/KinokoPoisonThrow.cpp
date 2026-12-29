#include "Item/KinokoPoison.hpp"
#include "Math/Vector.hpp"

void KinokoPoison::startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity)
{
    appearPopUpForward(trans, quat);
}
