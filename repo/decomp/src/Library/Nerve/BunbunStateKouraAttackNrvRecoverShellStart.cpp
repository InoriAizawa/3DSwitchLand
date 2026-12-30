#include "Library/Nerve/BunbunStateKouraAttackNrvRecoverShellStart.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunKouraAttackParam.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunStateBattle.hpp"
#include "Boss/BunbunStateKouraAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/Bug.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Collision/VelocityRebound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Library/Nerve/BunbunStateKouraAttackNrvRecoverShell.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Save/GameDataFileReset.hpp"

void BunbunStateKouraAttackNrvRecoverShellStart::execute(al::NerveKeeper* a1)
{
    BunbunStateKouraAttack* host = (BunbunStateKouraAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::LiveActor* shell = host->mShell;
        shell->kill();
        al::tryStartAction(host->mBunbun, "RecoverShellStart");
        sead::Vector3f* playerTrans = &rp::getPlayerPos();
        sead::Vector3f* frontPtr = al::getFrontPtr(host->mBunbun);
        al::turnVecToTarget(host->mBunbun, frontPtr, *playerTrans, 180.0f);
        al::setColliderFollowFloor(host->mBunbun, true);
        al::setColliderRadius(host->mBunbun, host->mColliderRadius);
        al::setColliderOffsetY(host->mBunbun, host->mColliderOffsetY);
    }
    Bunbun* bunbun = host->mBunbun;
    sead::Vector3f* front = &al::getFront(bunbun);
    al::ActorParamMove* walkParam = host->mParam->mStopMove;
    al::walkAndTurnToDirection(bunbun, *front, false, walkParam->mMoveAccel, walkParam->mGravity, walkParam->mMoveFriction, walkParam->mTurnSpeedDegree);
    if (!al::isActionEnd(host->mBunbun)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateKouraAttackNrvRecoverShell);
}
