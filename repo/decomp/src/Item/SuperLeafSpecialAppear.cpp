#include "Item/ItemAppear.hpp"
#include "Item/SuperLeafSpecial.hpp"
#include "Library/Nerve/SuperLeafSpecialNrvAppearOnSpot.hpp"
#include "Library/Nerve/SuperLeafSpecialNrvPopUpAbove.hpp"
#include "Library/Nerve/SuperLeafSpecialNrvPopUpFront.hpp"
#include "Library/Nerve/SuperLeafSpecialNrvTakeOut.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void SuperLeafSpecial::appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sSuperLeafSpecialNrvAppearOnSpot);
}

void SuperLeafSpecial::appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sSuperLeafSpecialNrvTakeOut);
}

void SuperLeafSpecial::appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    appearPopUpForward(trans, quat);
}

void SuperLeafSpecial::appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sSuperLeafSpecialNrvPopUpAbove);
}
