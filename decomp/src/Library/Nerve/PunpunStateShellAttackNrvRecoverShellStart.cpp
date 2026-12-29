#include "Library/Nerve/PunpunStateShellAttackNrvRecoverShellStart.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/PunpunStateShellAttackRecoverShell.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Collision/VelocityRebound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvRecoverShell.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "Scene/SceneUpdate.hpp"

void PunpunStateShellAttackNrvRecoverShellStart::execute(al::NerveKeeper* a1)
{
    PunpunStateShellAttack* host = (PunpunStateShellAttack*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::PartsModel* shell = host->mShell;
        shell->kill();
        al::tryStartAction(host->mPunpun, "RecoverShellStart");
        al::setColliderRadius(host->mPunpun, host->mColliderRadius);
        al::setColliderOffsetY(host->mPunpun, host->mColliderOffsetY);
        al::setSensorRadius(host->mPunpun, "Body", host->mSensorRadius);
        al::setSensorFollowPosOffset(host->mPunpun, "Body", host->mSensorOffset);
        al::validateHitSensors(host->mPunpun);
    }
    if (!al::isActionEnd(host->mPunpun)) return;
    al::setNerve((al::LiveActor*)host, &sPunpunStateShellAttackNrvRecoverShell);
}
