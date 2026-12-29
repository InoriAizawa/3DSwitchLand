#include "Item/BoomerangFlower.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Nerve/BoomerangFlowerNrvAppearOnSpot.hpp"
#include "Library/Nerve/BoomerangFlowerNrvPopUpAbove.hpp"
#include "Library/Nerve/BoomerangFlowerNrvPopUpFront.hpp"
#include "Library/Nerve/BoomerangFlowerNrvTakeOut.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"

void BoomerangFlower::appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sBoomerangFlowerNrvAppearOnSpot);
}

void BoomerangFlower::appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sBoomerangFlowerNrvTakeOut);
}

void BoomerangFlower::appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    appearPopUpForward(trans, quat);
}

void BoomerangFlower::appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sBoomerangFlowerNrvPopUpAbove);
}
