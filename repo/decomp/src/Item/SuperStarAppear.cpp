#include "Item/ItemAppear.hpp"
#include "Item/SuperStar.hpp"
#include "Library/Nerve/SuperStarNrvAppearOnSpot.hpp"
#include "Library/Nerve/SuperStarNrvAppearPopUpAbove.hpp"
#include "Library/Nerve/SuperStarNrvAppearPopUpForward.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void SuperStar::appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sSuperStarNrvAppearOnSpot);
}

void SuperStar::appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    appearPopUpForward(trans, quat);
}

void SuperStar::appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sSuperStarNrvAppearPopUpAbove);
}
