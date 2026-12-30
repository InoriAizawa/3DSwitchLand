#include "Library/Nerve/EnemyStateAirDamageNrvLandDie.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/EnemyStateAirDamage.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void EnemyStateAirDamageNrvLandDie::execute(al::NerveKeeper* a1)
{
    EnemyStateAirDamage* host = (EnemyStateAirDamage*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::startHitReaction(host->mActor, "\203\137\203\201\201\133\203\127\222\205\222\156" /* ダメージ着地 */);
        const char* actionName = host->getLandActionName();
        al::tryStartAction(host->mActor, actionName);
        al::offCollide(host->mActor);
        al::setVelocityZero(host->mActor);
    }
    if (!al::isActionEnd(host->mActor)) return;
    host->kill();
}
