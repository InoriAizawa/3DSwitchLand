#include "Library/Nerve/BunbunStateKouraAttackNrvSpinSign.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunKouraAttackParam.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunStateKouraAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Nerve/BunbunStateKouraAttackNrvSpinStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void BunbunStateKouraAttackNrvSpinSign::execute(al::NerveKeeper* a1)
{
    BunbunStateKouraAttack* host = (BunbunStateKouraAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host->mShell, "SpinSign");
        al::hideModel(host->mBunbun);
    }
    al::ActorParamMove* walkParam = host->mParam->mSignMove;
    rp::walkAndTurnToPlayer(host->mBunbun, false, walkParam->mMoveAccel, walkParam->mGravity, walkParam->mMoveFriction, walkParam->mTurnSpeedDegree);
    if (!al::isActionEnd(host->mShell)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateKouraAttackNrvSpinStart);
}
