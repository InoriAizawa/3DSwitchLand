#include "Item/AssistItem.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Nerve/AssistItemNrvAppear.hpp"
#include "Library/Nerve/AssistItemNrvPopUpAbove.hpp"
#include "Library/Nerve/AssistItemNrvPopUpFront.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void AssistItem::appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sAssistItemNrvAppear);
}

void AssistItem::appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    appearPopUpForward(trans, quat);
}

void AssistItem::appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sAssistItemNrvPopUpAbove);
}
