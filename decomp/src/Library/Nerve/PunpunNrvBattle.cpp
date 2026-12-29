#include "Library/Nerve/PunpunNrvBattle.hpp"

#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateBattle.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateDown.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunNrvBattleEnd.hpp"
#include "Library/Nerve/PunpunStateDownNrvInterval.hpp"
#include "Library/Nerve/PunpunStateDownNrvPressDown.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"

void PunpunStateDown::startPressDown()
{
    al::setNerve((al::LiveActor*)this, &sPunpunStateDownNrvPressDown);
}

void PunpunStateDown::startInAir()
{
    al::hideModel(mActor);
    al::invalidateHitSensors(mActor);
    sead::Vector3f* trans = &al::getTrans(mActor);
    rp::appearPopCoinsRandom(mActor, *trans, sead::Vector3f::ey, 0xA, 0.5f, true);
    al::startHitReactionDeath(mActor);
    al::setNerve((al::LiveActor*)this, &sPunpunStateDownNrvInterval);
}

void PunpunStateDown::startByDeathArea()
{
    al::hideModel(mActor);
    al::invalidateHitSensors(mActor);
    sead::Vector3f* trans = &al::getTrans(mActor);
    rp::appearPopCoinsRandom(mActor, *trans, sead::Vector3f::ey, 0xA, 0.5f, true);
    al::startHitReactionDeath(mActor);
    al::setNerve((al::LiveActor*)this, &sPunpunStateDownNrvInterval);
}

void PunpunNrvBattle::execute(al::NerveKeeper* a1)
{
    Punpun* host = (Punpun*)a1->mHost;
    if (al::isFirstStep(host)) al::invalidateShadow(host, "DemoBody");
    if (al::updateNerveStateAndNextNerve(host, &sPunpunNrvBattleEnd)) {
        PunpunStateBattle* stateBattle = host->mStateBattle;
        if (!stateBattle->isDownByTrample()) {
            PunpunStateBattle* stateBattle2 = host->mStateBattle;
            if (!stateBattle2->isDownByHipDrop()) {
                PunpunStateBattle* stateBattle3 = host->mStateBattle;
                if (stateBattle3->isDownInAir()) {
                    host->mStateDown->startInAir();
                    return;
                }
                PunpunStateBattle* stateBattle4 = host->mStateBattle;
                if (!stateBattle4->isDownByDeathArea()) return;
                host->mStateDown->startByDeathArea();
                return;
            }
        }
        host->mStateDown->startPressDown();
    }
}
