#include "Item/KinokoOneUpAppear.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/KinokoOneUp.hpp"
#include "Library/Nerve/KinokoOneUpNrvAppearOnSpot.hpp"
#include "Library/Nerve/KinokoOneUpNrvPopUpAbove.hpp"
#include "Library/Nerve/KinokoOneUpNrvPopUpFront.hpp"
#include "Library/Nerve/KinokoOneUpNrvPopUpStop.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"

void KinokoOneUp::appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sKinokoOneUpNrvAppearOnSpot);
}

void KinokoOneUp::appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sKinokoOneUpNrvPopUpStop);
}

void KinokoOneUp::appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sKinokoOneUpNrvPopUpAbove);
}
