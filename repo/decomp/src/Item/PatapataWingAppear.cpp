#include "Item/PatapataWingAppear.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/PatapataWing.hpp"
#include "Library/Nerve/PatapataWingNrvAppear.hpp"
#include "Library/Nerve/PatapataWingNrvPopUpAbove.hpp"
#include "Library/Nerve/PatapataWingNrvPopUpFront.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"

void PatapataWing::appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sPatapataWingNrvAppear);
}

void PatapataWing::appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    appearPopUpForward(trans, quat);
}

void PatapataWing::appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sPatapataWingNrvPopUpAbove);
}
