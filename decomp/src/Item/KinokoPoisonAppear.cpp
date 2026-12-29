#include "Item/ItemAppear.hpp"
#include "Item/KinokoPoison.hpp"
#include "Library/Nerve/KinokoPoisonNrvAppear.hpp"
#include "Library/Nerve/KinokoPoisonNrvPopUpAbove.hpp"
#include "Library/Nerve/KinokoPoisonNrvPopUpFront.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"

void KinokoPoison::appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sKinokoPoisonNrvAppear);
}

void KinokoPoison::appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    appearPopUpForward(trans, quat);
}

void KinokoPoison::appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sKinokoPoisonNrvPopUpAbove);
}
