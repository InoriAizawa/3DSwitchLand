#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WooGanSand.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WooGanSandNrvAttackStart.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// A player who is a statue isn't found: after half a second it goes for a place near it instead.
static void aimAtPlayer(sead::Vector3f* targetPos)
{
    if (rp::isPlayerStatueOnGround()) {
        sead::Vector3f offset;
        al::getRandomVector(&offset, 1000.0f);
        targetPos->setAdd(rp::getPlayerTrans(), offset);
    } else {
        *targetPos = rp::getPlayerTrans();
    }
}

void WooGanSand::exeMove()
{
    if (al::isFirstStep((al::IUseNerve*)this)) {
        al::invalidateClipping(this);
        mIsPlayerLost = false;
        mPlayerLostTime = 0;
    }

    if (rp::isPlayerStatueOnGround()) {
        if (!mIsPlayerLost) {
            setVelocityX(0.0f);
            setVelocityZ(0.0f);
            aimAtPlayer(&mTargetPos);
            mIsPlayerLost = true;
        }
        if (++mPlayerLostTime < 30) return;
    }

    if (!rp::isPlayerStatueOnGround()) aimAtPlayer(&mTargetPos);
    al::holdSeByName((al::IUseAudioKeeper*)((u8*)this + 0x8), "SeEmLvWooGanSandSinkMove", 2);
    walkToTarget(0);

    s32 lostTime = mIsPlayerLost ? mPlayerLostTime : 0;
    if (al::isGreaterEqualStep((al::IUseNerve*)this, lostTime + 90)) al::setNerve(this, &sWooGanSandNrvAttackStart);

    if (mTargetDistance < 50.0f) {
        if (rp::isPlayerStatueOnGround()) {
            aimAtPlayer(&mTargetPos);
        } else {
            al::setNerve(this, &sWooGanSandNrvAttackStart);
        }
    }
}
