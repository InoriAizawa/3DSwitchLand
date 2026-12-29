#include "Library/Nerve/BunbunStateKouraAttackNrvRecoverShell.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunKouraAttackParam.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunStateKouraAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Save/GameDataFileReset.hpp"

void BunbunStateKouraAttackNrvRecoverShell::execute(al::NerveKeeper* a1)
{
    BunbunStateKouraAttack* host = (BunbunStateKouraAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mBunbun, "RecoverShell");
    Bunbun* bunbun = host->mBunbun;
    sead::Vector3f* front = &al::getFront(bunbun);
    al::ActorParamMove* walkParam = host->mParam->mStopMove;
    al::walkAndTurnToDirection(bunbun, *front, false, walkParam->mMoveAccel, walkParam->mGravity, walkParam->mMoveFriction, walkParam->mTurnSpeedDegree);
    if (!al::isActionEnd(host->mBunbun)) return;
    host->kill();
}
