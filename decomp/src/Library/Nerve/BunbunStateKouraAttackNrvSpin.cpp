#include "Library/Nerve/BunbunStateKouraAttackNrvSpin.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunKouraAttackParam.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunStateKouraAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Library/Nerve/BunbunStateKouraAttackNrvSpinBrake.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Save/GameDataFileReset.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void BunbunStateKouraAttackNrvSpin::execute(al::NerveKeeper* a1)
{
    BunbunStateKouraAttack* host = (BunbunStateKouraAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mShell, "Spin");
    host->tryReboundWall();
    Bunbun* bunbun = host->mBunbun;
    sead::Vector3f* front = &al::getFront(bunbun);
    al::ActorParamMove* walkParam = host->mParam->mAttackMove;
    al::walkAndTurnToDirection(bunbun, *front, false, walkParam->mMoveAccel, walkParam->mGravity, walkParam->mMoveFriction, walkParam->mTurnSpeedDegree);
    if (!al::isStep((al::IUseNerve*)host, *host->mParam->mAttackTime)) return;
    al::setNerve((al::LiveActor*)host, &sBunbunStateKouraAttackNrvSpinBrake);
}
