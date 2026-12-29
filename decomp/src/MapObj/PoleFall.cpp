#include "MapObj/PoleFall.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Input/PadHoldDown.hpp"
#include "Input/PadHoldUp.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorSensingArea.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PoleNrvBindWait.hpp"
#include "Library/Nerve/PoleNrvClimb.hpp"
#include "Library/Nerve/PoleNrvJump.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "MapObj/Pole.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

void Pole::exeFall()
{
    sead::Vector3f up;
    f32 animRate;
    if (al::isFirstStep(this)) {
        rp::startPuppetAction(mPuppet, sead::SafeString("SquarePoleFall"));
        mFallSpeed = 17.0f;
    }
    if (rp::isPadHoldDash(0)) {
        animRate = 1.5f;
    } else {
        animRate = 1.0f;
    }
    rp::setPuppetAnimRate(mPuppet, animRate);
    mFallSpeed *= 0.99f;
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    bool isDash = rp::isPadHoldDash(0);
    f32 fallSpeed = mFallSpeed;
    f32 upY = up.y;
    if (isDash) fallSpeed *= 1.5f;
    f32 puppetHeight = mPuppetHeight;
    if (upY > 0.0f) fallSpeed = -fallSpeed;
    mPuppetHeight = puppetHeight + fallSpeed;
    if (!rp::isPadHoldUp(0)) {
        if (!rp::isPadHoldDown(0)) {
            rp::setPuppetAnimRate(mPuppet, 1.0f);
            al::setNerve(this, &sPoleNrvBindWait);
            return;
        }
        if (rp::isPadTriggerJump(0)) {
            rp::setPuppetAnimRate(mPuppet, 1.0f);
            al::setNerve(this, &sPoleNrvJump);
        }
    } else {
        al::setNerve(this, &sPoleNrvClimb);
    }
}
