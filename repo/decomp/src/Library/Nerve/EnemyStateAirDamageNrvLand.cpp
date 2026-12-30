#include "Library/Nerve/EnemyStateAirDamageNrvLand.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/SphereHitInfo.hpp"
#include "Enemy/EnemyStateAirDamage.hpp"
#include "Enemy/EnemyStateAirDamageParam.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/NoteObj.hpp"

void EnemyStateAirDamageNrvLand::execute(al::NerveKeeper* a1)
{
    EnemyStateAirDamage* host = (EnemyStateAirDamage*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::startHitReaction(host->mActor, "\203\137\203\201\201\133\203\127\222\205\222\156" /* ダメージ着地 */);
        const char* actionName = host->getLandActionName();
        al::tryStartAction(host->mActor, actionName);
        if (host->isDie()) al::offCollide(host->mActor);
    }
    al::addVelocityToGravity(host->mActor, *host->mParam->mGravityTrampled);
    bool isCollidedGround = al::isCollidedGroundOrWallEdge(host->mActor);
    al::LiveActor* actor = host->mActor;
    EnemyStateAirDamageParam* param = host->mParam;
    if (!isCollidedGround) {
        al::scaleVelocity(actor, *param->mAirResistanceAbyss);
    } else {
        al::scaleVelocity(actor, *param->mGroundFriction);
    }
    if (!al::isActionEnd(host->mActor)) return;
    al::setVelocityZero(host->mActor);
    host->kill();
}
