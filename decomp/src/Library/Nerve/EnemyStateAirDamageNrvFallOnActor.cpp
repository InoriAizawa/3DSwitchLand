#include "Library/Nerve/EnemyStateAirDamageNrvFallOnActor.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyStateAirDamage.hpp"
#include "Enemy/EnemyStateAirDamageParam.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/EnemyStateAirDamageNrvLandDie.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/NoteObj.hpp"

void EnemyStateAirDamageNrvFallOnActor::execute(al::NerveKeeper* a1)
{
    EnemyStateAirDamageNrvLandDie* enemyStateAirDamageNrvLandDie;
    EnemyStateAirDamage* host = (EnemyStateAirDamage*)a1->mHost;
    al::addVelocityToGravity(host->mActor, *host->mParam->mGravityTrampled);
    al::scaleVelocity(host->mActor, *host->mParam->mAirResistanceTrampled);
    if (!al::isGreaterStep((al::IUseNerve*)host, 0x78)) return;
    if (host->isDie()) {
        enemyStateAirDamageNrvLandDie = &sEnemyStateAirDamageNrvLandDie;
    } else {
        enemyStateAirDamageNrvLandDie = (EnemyStateAirDamageNrvLandDie*)&sEnemyStateAirDamageNrvLand;
    }
    al::setNerve((al::LiveActor*)host, enemyStateAirDamageNrvLandDie);
}
