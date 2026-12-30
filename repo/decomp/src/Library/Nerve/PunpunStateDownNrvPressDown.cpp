#include "Library/Nerve/PunpunStateDownNrvPressDown.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateDown.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunNrvBattle.hpp"
#include "Library/Nerve/PunpunStateDownNrvInterval.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"

void PunpunStateDownNrvPressDown::execute(al::NerveKeeper* a1)
{
    PunpunStateDown* host = (PunpunStateDown*)a1->mHost;
    if (!al::updateNerveStateAndNextNerve((al::IUseNerve*)host, &sPunpunStateDownNrvInterval)) return;
    al::hideModel(host->mActor);
    al::invalidateHitSensors(host->mActor);
    sead::Vector3f* trans = &al::getTrans(host->mActor);
    rp::appearPopCoinsRandom(host->mActor, *trans, sead::Vector3f::ey, 0xA, 0.5f, true);
    al::startHitReactionDeath(host->mActor);
}
