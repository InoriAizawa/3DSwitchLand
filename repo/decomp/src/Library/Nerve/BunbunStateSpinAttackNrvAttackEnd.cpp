#include "Library/Nerve/BunbunStateSpinAttackNrvAttackEnd.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunSpinAttackParam.hpp"
#include "Boss/BunbunStateBattle.hpp"
#include "Boss/BunbunStateSpinAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/Bug.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"

void BunbunStateSpinAttackNrvAttackEnd::execute(al::NerveKeeper* a1)
{
    BunbunStateSpinAttack* host = (BunbunStateSpinAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mBunbun, "AttackEnd");
        sead::Vector3f* cameraPos = al::getSceneCameraPos();
        al::faceToTarget(host->mBunbun, *cameraPos);
        al::tryStartAction(host->mSpin, "SpinEnd");
        al::setColliderFollowFloor(host->mBunbun, true);
    }
    al::ActorParamMove* walkParam = host->mParam->mStopMove;
    rp::walkAndTurnToPlayer(host->mBunbun, false, walkParam->mMoveAccel, walkParam->mGravity, walkParam->mMoveFriction, walkParam->mTurnSpeedDegree);
    if (al::isStep((al::IUseNerve*)host, 0x28)) al::hideShadow(host->mSpin);
    if (!al::isActionEnd(host->mBunbun)) return;
    al::LiveActor* spin = host->mSpin;
    spin->makeActorDead();
    host->kill();
}
