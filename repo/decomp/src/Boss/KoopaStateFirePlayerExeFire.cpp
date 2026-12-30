#include "Boss/KoopaStateFirePlayerExeFire.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaStateFirePlayer.hpp"
#include "Boss/KoopaStateFirePlayerParts.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateFirePlayerNrvStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void KoopaStateFirePlayer::exeFire()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f target;
    sead::Vector3f fireDir;
    sead::Vector3f mouthPos;
    sead::Vector3f fireVelocity;
    sead::Vector3f vector;
    if (al::isFirstStep((al::IUseNerve*)this)) al::tryStartAction(mKoopa, "Fire");
    if (al::isStep((al::IUseNerve*)this, 5)) {
        rp::calcKoopaMouthPos(&mouthPos, mKoopa, sFirePlayerMouthOffset.x, sFirePlayerMouthOffset.y, sFirePlayerMouthOffset.z);
        vector.setAdd(rp::getPlayerPos(), sFirePlayerPlayerOffset);
        target = vector;
        vector2.setSub(target, mouthPos);
        fireDir = vector2;
        if (al::normalizeOrZero(&fireDir)) al::calcFrontDir(&fireDir, mKoopa);
        rp::calcKoopaFireDir(&fireDir, mKoopa, fireDir);
        vector3.setMul(fireDir, 20.0f);
        fireVelocity = vector3;
        mKoopa->shootFireNear(mouthPos, fireVelocity, 0x87);
    }
    if (!al::isActionEnd(mKoopa)) return;
    s32 fireCount = mFireCount + 1;
    mFireCount = fireCount;
    if (fireCount >= 1) {
        kill();
        return;
    }
    al::setNerve((al::LiveActor*)this, &sKoopaStateFirePlayerNrvStart);
}
