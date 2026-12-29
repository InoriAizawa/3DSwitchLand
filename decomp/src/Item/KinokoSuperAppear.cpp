#include "Item/KinokoSuperAppear.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/KinokoSuper.hpp"
#include "Library/Nerve/KinokoSuperNrvAppearOnSpot.hpp"
#include "Library/Nerve/KinokoSuperNrvPopUpAbove.hpp"
#include "Library/Nerve/KinokoSuperNrvPopUpFront.hpp"
#include "Library/Nerve/KinokoSuperNrvPopUpStop.hpp"
#include "Library/Nerve/KinokoSuperNrvTakeOut.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"

void KinokoSuper::appearOnSpot(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sKinokoSuperNrvAppearOnSpot);
}

void KinokoSuper::appearTakeOut(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sKinokoSuperNrvTakeOut);
}

void KinokoSuper::appearPopUpStop(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sKinokoSuperNrvPopUpStop);
}

void KinokoSuper::appearPopUpAbove(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sKinokoSuperNrvPopUpAbove);
}
