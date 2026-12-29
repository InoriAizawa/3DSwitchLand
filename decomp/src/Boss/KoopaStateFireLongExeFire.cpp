#include "Boss/KoopaStateFireLongExeFire.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaStateFireLong.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"

void KoopaStateFireLong::exeFire()
{
    sead::Vector3f fireVelocity;
    sead::Vector3f mouthToPlayer;
    sead::Vector3f vector2;
    sead::Vector3f fireDir;
    sead::Vector3f mouthPos;
    sead::Vector3f vector;
    sead::Vector3f playerPos;
    if (al::isFirstStep((al::IUseNerve*)this)) al::tryStartAction(mKoopa, "FireLong");
    if (al::isStep((al::IUseNerve*)this, 5)) {
        rp::calcKoopaMouthPos(&mouthPos, mKoopa, sFireLongMouthOffset.x, sFireLongMouthOffset.y, sFireLongMouthOffset.z);
        playerPos.setAdd(rp::getPlayerPos(), sFireLongPlayerOffset);
        vector2 = playerPos;
        mouthToPlayer.setSub(vector2, mouthPos);
        fireDir = mouthToPlayer;
        if (al::normalizeOrZero(&fireDir)) al::calcFrontDir(&fireDir, mKoopa);
        rp::calcKoopaFireDir(&fireDir, mKoopa, fireDir);
        fireVelocity.setMul(fireDir, 40.0f);
        vector = fireVelocity;
        mKoopa->shootFireLong(mouthPos, vector, 0x87);
    }
    if (!al::isActionEnd(mKoopa)) return;
    kill();
}
