#include "MapObj/GyroLauncherExeBindStart.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/DokanGuide.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/GyroLauncherNrvInside.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "MapObj/GyroLauncher.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Brings the player who touched it to its middle within 5 steps.
void GyroLauncher::exeBindStart()
{
    sead::Quatf quat;
    sead::Vector3f trans;
    if (al::isFirstStep(this)) {
        DokanGuide* dokanGuide = mDokanGuide;
        if (dokanGuide) dokanGuide->tryEnd();
        rp::hidePuppetSilhouette(mPlayerPuppet);
        rp::setPuppetVelocity(mPlayerPuppet, sead::Vector3f::zero);
        sead::Vector3f* vector3f = &rp::getPuppetTrans(mPlayerPuppet);
        mStartTrans.x = vector3f->x;
        mStartTrans.y = vector3f->y;
        mStartTrans.z = vector3f->z;
        rp::startPuppetAction(mPlayerPuppet, sead::SafeString("DokanReady"));
        rp::calcPuppetQuat(&mStartQuat, mPlayerPuppet);
        al::calcTransLocalOffsetY(&mInsideTrans, this, 150.0f);
    }
    al::lerpVec(&trans, mStartTrans, mInsideTrans, al::calcNerveRate(this, 5));
    rp::setPuppetTrans(mPlayerPuppet, trans);
    f32 rate = al::calcNerveRate(this, 5);
    al::slerpQuat(&quat, mStartQuat, al::getQuat(this), rate);
    rp::setPuppetQuat(mPlayerPuppet, quat);
    if (al::isGreaterStep(this, 5)) al::setNerve(this, &sGyroLauncherNrvInside);
}
