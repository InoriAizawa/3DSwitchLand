#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Movement/DampedWave.hpp"
#include "Library/Nerve/BlockStateNoteNrvWait.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/BlockNote.hpp"
#include "MapObj/BlockStateNote.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Types.hpp"

void BlockStateNote::exeJump()
{
    sead::Vector3f up;
    sead::Vector3f puppetTrans;
    sead::Vector3f vector;
    f32 startHeight;
    f32 waveHeight;
    if (rp::isPadTriggerJump(0)) mJumpInputTimer = 5;
    al::calcUpDirByQuat(&up, mActor);
    f32 rate = al::calcNerveRate((al::IUseNerve*)this, 0, 0xF);
    if (mJumpInputTimer <= 0 && !rp::isPadTriggerJump(0)) {
        startHeight = -35.0f;
    } else {
        startHeight = -60.0f;
    }
    if (mJumpInputTimer <= 0 && !rp::isPadTriggerJump(0)) {
        waveHeight = 20.0f;
    } else {
        waveHeight = 60.0f;
    }
    al::moveTransDampedWave(mActor, mStartTrans, up, rate, waveHeight, startHeight, 2.0f);
    if (!al::isStep((al::IUseNerve*)this, 0)) {
        if (al::isLessStep((al::IUseNerve*)this, 0) && mPuppet) {
            vector.setAdd(al::getTrans(mActor), mPuppetOffset);
            puppetTrans = vector;
            rp::setPuppetTrans(mPuppet, puppetTrans);
        }
    } else {
        al::tryStartAction(mActor, "Jump");
        al::invalidateClipping(mActor);
        PlayerBindPuppet* puppet = mPuppet;
        mClippingTimer = 0x28;
        if (puppet) startPuppetJump(up);
    }
    if (al::isGreaterStep((al::IUseNerve*)this, 0)) {
        if (!al::isLessEqualStep((al::IUseNerve*)this, 2)) {
            PlayerBindPuppet* puppet2 = mPuppet;
            if (puppet2) {
                rp::movePuppetInAirNoGround(puppet2);
                rp::endPuppetAndNull(&mPuppet, NULL);
            }
        } else if (!mIsHighJump && mPuppet) {
            if (!rp::isPadTriggerJump(0)) {
                rp::movePuppetInAirNoGround(mPuppet);
            } else {
                startPuppetJump(up);
            }
        }
    }
    if (al::isGreaterStep((al::IUseNerve*)this, 0xF)) {
        mJumpInputTimer = 0;
        mIsHighJump = false;
        al::setNerve((al::LiveActor*)this, &sBlockStateNoteNrvWait);
    }
}
