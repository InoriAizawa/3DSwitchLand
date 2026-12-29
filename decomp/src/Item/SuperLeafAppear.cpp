#include "Item/ItemAppear.hpp"
#include "Item/SuperLeaf.hpp"
#include "Library/Nerve/SuperLeafNrvAppearOnSpot.hpp"
#include "Library/Nerve/SuperLeafNrvPopUpAbove.hpp"
#include "Library/Nerve/SuperLeafNrvPopUpFront.hpp"
#include "Library/Nerve/SuperLeafNrvTakeOut.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void SuperLeaf::appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sSuperLeafNrvAppearOnSpot);
}

void SuperLeaf::appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sSuperLeafNrvTakeOut);
}

void SuperLeaf::appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    appearPopUpForward(trans, quat);
}

void SuperLeaf::appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sSuperLeafNrvPopUpAbove);
}
