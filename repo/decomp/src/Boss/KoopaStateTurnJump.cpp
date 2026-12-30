#include "Boss/KoopaStateTurnJump.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaStateTurnJumpNrvTurn.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Types.hpp"

void KoopaStateTurnJump::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKoopaStateTurnJumpNrvTurn);
}

void KoopaStateTurnJumpNrvTurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f front;
    sead::Vector3f dirToPlayer;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    KoopaStateTurnJump* host = (KoopaStateTurnJump*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mKoopa, "TurnJump");
    if (al::isStep((al::IUseNerve*)host, 8)) {
        sead::Vector3f* playerTrans = &rp::getPlayerPos();
        vector2.setSub(*playerTrans, al::getTrans(host->mKoopa));
        vector = vector2;
        al::tryNormalize(&dirToPlayer, vector);
        al::calcFrontDir(&front, host->mKoopa);
        f32 cosAngle = dirToPlayer.x * front.x + dirToPlayer.y * front.y + dirToPlayer.z * front.z;
        if (cosAngle < -1.0f) {
            cosAngle = -1.0f;
        } else if (cosAngle > 1.0f) {
            cosAngle = 1.0f;
        }
        host->mTurnDegree = acosF(cosAngle) * 57.295776f * 0.07692308f;
    }
    if (al::isGreaterEqualStep((al::IUseNerve*)host, 8) && al::isLessStep((al::IUseNerve*)host, 0x15)) {
        sead::Vector3f* vector3f2 = &rp::getPlayerPos();
        rp::turnToTargetDegree(host->mKoopa, *vector3f2, host->mTurnDegree);
    }
    if (!al::isActionEnd(host->mKoopa)) return;
    host->kill();
}

KoopaStateTurnJump::KoopaStateTurnJump(Koopa* koopa)
{
    mKoopa = koopa;
    mTurnDegree = 0.0f;
    initNerve(&sKoopaStateTurnJumpNrvTurn, 0);
}
