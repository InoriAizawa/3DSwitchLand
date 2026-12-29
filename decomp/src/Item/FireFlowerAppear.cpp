#include "Item/FireFlowerAppear.hpp"

#include "Item/FireFlower.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Nerve/FireFlowerNrvAppearOnSpot.hpp"
#include "Library/Nerve/FireFlowerNrvPopUpAbove.hpp"
#include "Library/Nerve/FireFlowerNrvPopUpFront.hpp"
#include "Library/Nerve/FireFlowerNrvTakeOut.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"

void FireFlower::appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sFireFlowerNrvAppearOnSpot);
}

void FireFlower::appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sFireFlowerNrvTakeOut);
}

void FireFlower::appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    appearPopUpForward(trans, quat);
}

void FireFlower::appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sFireFlowerNrvPopUpAbove);
}
