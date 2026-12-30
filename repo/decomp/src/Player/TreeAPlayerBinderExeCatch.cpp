#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvClimb.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHang.hpp"
#include "MapObj/TreeA.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void TreeAPlayerBinder::exeCatch()
{
    sead::Vector3f zeroVelocity;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        mTree->startBind();
        rp::startPuppetSe(mPuppet, "SePvCatchPole");
        rp::startPuppetSe(mPuppet, "SePmGrabPole");
        rp::startPuppetAction(mPuppet, sead::SafeString("SquarePoleWait"));
        zeroVelocity.x = 0.0f;
        zeroVelocity.y = 0.0f;
        zeroVelocity.z = 0.0f;
        rp::setPuppetVelocity(mPuppet, zeroVelocity);
        sead::Vector3f* puppetTrans = &rp::getPuppetTrans(mPuppet);
        mTree->calcCatchPose(*puppetTrans, &mCatchHeight, &mAngle);
    }
    bool isCatchEnd = al::isStep((al::IUseNerve*)this, 3);
    f32 catchHeight = mCatchHeight;
    if (isCatchEnd) {
        if (catchHeight < 80.0f) {
            catchHeight = 80.0f;
        } else if (catchHeight > 510.0f) {
            catchHeight = 510.0f;
        }
        mHeight = catchHeight;
        al::setNerve((al::LiveActor*)this, &sTreeAPlayerBinderNrvHang);
        return;
    }
    if (catchHeight < 80.0f) {
        catchHeight = 80.0f;
    } else if (catchHeight > 510.0f) {
        catchHeight = 510.0f;
    }
    s32 nerveStep = al::getNerveStep((al::IUseNerve*)this);
    f32 catchHeight2 = mCatchHeight;
    mHeight = catchHeight2 + (f32)nerveStep * (catchHeight - catchHeight2) * 0.33333334f;
}

void TreeAPlayerBinder::exeTurn(const char* actionName, al::Nerve* waitNerve, al::Nerve* jumpNerve)
{
    f32 wrappedAngle;
    f32 turnSign = 1.0f;
    if (al::isFirstStep((al::IUseNerve*)this)) {
        rp::startPuppetAction(mPuppet, sead::SafeString(actionName));
        rp::setPuppetAnimRate(mPuppet, turnSign);
    }
    if (rp::isPadTriggerJump(0)) {
        rp::getPuppetAnimFrame(mPuppet);
        rp::getPuppetAnimFrameMax(mPuppet);
        rp::setPuppetAnimRate(mPuppet, turnSign);
        al::setNerve((al::LiveActor*)this, jumpNerve);
        return;
    }
    if (rp::isPadHoldLeft(0)) {
        turnSign = -1.0f;
    } else if (!rp::isPadHoldRight(0)) {
        rp::setPuppetAnimRate(mPuppet, turnSign);
        al::setNerve((al::LiveActor*)this, waitNerve);
        return;
    }
    if (rp::isActorUpsideDown(mTree)) turnSign = -turnSign;
    f32 newAngle = mAngle + turnSign * 120.0f * 0.033333335f;
    mAngle = newAngle;
    if (newAngle < 0.0f) {
        wrappedAngle = newAngle + 360.0f;
    } else {
        if (newAngle <= 360.0f) return;
        wrappedAngle = newAngle - 360.0f;
    }
    mAngle = wrappedAngle;
}
