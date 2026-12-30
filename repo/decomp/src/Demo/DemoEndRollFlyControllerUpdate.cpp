#include "Demo/DemoEndRollFlyControllerUpdate.hpp"

#include "Demo/DemoEndRollFlyController.hpp"
#include "Input/PadHoldDown.hpp"
#include "Input/PadHoldUp.hpp"
#include "Layout/DualWipe.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Util/PadHoldUtil.hpp"

void DemoEndRollFlyController::updateInput()
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (rp::isPadHoldUp(0)) {
        vector.setMul(mUpDir, 1.0f);
        vector2 = vector;
        mVelocity.setAdd(mVelocity, vector2);
    }
    if (rp::isPadHoldDown(0)) {
        vector3.setMul(mUpDir, -1.0f);
        vector4 = vector3;
        mVelocity.setAdd(mVelocity, vector4);
    }
    if (rp::isPadHoldLeft(0)) {
        vector5.setMul(mSideDir, -1.0f);
        vector6 = vector5;
        mVelocity.setAdd(mVelocity, vector6);
    }
    if (rp::isPadHoldRight(0)) {
        vector7.setMul(mSideDir, 1.0f);
        vector8 = vector7;
        mVelocity.setAdd(mVelocity, vector8);
    }
    mVelocity.setMul(mVelocity, 0.93f);
}

void DemoEndRollFlyControllerNrvMove::execute(al::NerveKeeper* a1)
{
    DemoEndRollFlyController* host = (DemoEndRollFlyController*)a1->mHost;
    host->updateInput();
    if (!host->mIsSpin) {
        if (!rp::isPadTriggerJump(0) && !rp::isPadTriggerXY(0)) {
            if (!host->mIsSpin) goto L28;
        } else {
            al::tryStartAction(host->mPlayer, "DemoEndRollSpin");
            al::tryStartAction(host->mPeach, "DemoEndRollSpin");
            host->mIsSpin = true;
        }
    }
    if (al::isActionEnd(host->mPlayer)) {
        al::tryStartAction(host->mPlayer, "DemoEndRollB");
        al::tryStartAction(host->mPeach, "DemoEndRollB");
        host->mIsSpin = false;
    }
L28:;
    host->updateTrans();
}
