#include "Library/Nerve/BunbunStateKouraAttackNrvSpinBrake.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunKouraAttackParam.hpp"
#include "Boss/BunbunParam.hpp"
#include "Boss/BunbunStateKouraAttack.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Library/Nerve/BunbunStateKouraAttackNrvRecoverShellStart.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Save/GameDataFileReset.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void BunbunStateKouraAttackNrvSpinBrake::execute(al::NerveKeeper* a1)
{
    BunbunStateKouraAttack* host = (BunbunStateKouraAttack*)a1->mHost;
    host->tryReboundWall();
    Bunbun* bunbun = host->mBunbun;
    sead::Vector3f* front = &al::getFront(bunbun);
    al::ActorParamMove* walkParam = host->mParam->mBrakeMove;
    al::walkAndTurnToDirection(bunbun, *front, false, walkParam->mMoveAccel, walkParam->mGravity, walkParam->mMoveFriction, walkParam->mTurnSpeedDegree);
    if (!al::isStep((al::IUseNerve*)host, *host->mParam->mBrakeTime)) return;
    al::showModel(host->mBunbun);
    al::setNerve((al::LiveActor*)host, &sBunbunStateKouraAttackNrvRecoverShellStart);
}
