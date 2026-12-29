#include "Npc/KinopioExeWait.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/KabeheiMove.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KinopioNrvTakeOut.hpp"
#include "Library/Nerve/KinopioNrvTurn.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Npc/Kinopio.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Types.hpp"

void Kinopio::exeWait()
{
    if (al::isFirstStep((al::IUseNerve*)this)) {
        al::tryStartAction(this, "Wait");
        mFaceStep = 0;
    }
    sead::Vector3f lookAtPos = sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&lookAtPos);
    if (mItemKind != 0 && !mIsItemThrown) {
        const sead::Vector3f& playerPos = rp::getPlayerPos();
        sead::Vector3f frontDir;
        al::calcFrontDir(&frontDir, this);
        if (al::isNear(this, playerPos, 200.0f) && al::isFaceToTargetDegree(this, playerPos, frontDir, 16.0f)) {
            al::setNerve(this, &sKinopioNrvTakeOut);
            return;
        }
    }
    if (al::isNear(this, rp::getPlayerPos(), 250.0f)) {
        al::startMtpAnim(this, "Smile");
        if (!mIsSmile && (mItemKind == 0 || mIsItemThrown)) {
            al::startSeByName((al::IUseAudioKeeper*)((u8*)this + 0x8), "SeSvKinopioSmile");
            mIsSmile = true;
        }
    } else {
        al::startMtpAnim(this, "Blink");
        mIsSmile = false;
    }

    const sead::Vector3f& playerPos = rp::getPlayerPos();
    sead::Vector3f frontDir;
    al::calcFrontDir(&frontDir, this);
    if (!al::isNear(this, playerPos, 500.0f) || al::isFaceToTargetDegreeHV(this, playerPos, frontDir, 1.0f, 180.0f)) {
        mFaceStep = 0;
        return;
    }
    if (++mFaceStep == 10) al::setNerve(this, &sKinopioNrvTurn);
}
