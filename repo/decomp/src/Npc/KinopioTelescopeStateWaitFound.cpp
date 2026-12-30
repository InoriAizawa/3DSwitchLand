#include "Npc/KinopioTelescopeStateWaitFound.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/KinopioTelescopeStateWaitFoundNrvFound.hpp"
#include "Library/Nerve/KinopioTelescopeStateWaitFoundNrvWait.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Npc/KinopioTelescope.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void KinopioTelescopeStateWaitFound::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sKinopioTelescopeStateWaitFoundNrvWait);
}

KinopioTelescopeStateWaitFound::KinopioTelescopeStateWaitFound(KinopioTelescope* kinopio, f32 judgeRadius)
{
    mKinopio = kinopio;
    mJudgeRadius = judgeRadius;
    initNerve(&sKinopioTelescopeStateWaitFoundNrvWait, 0);
}

void KinopioTelescopeStateWaitFoundNrvFound::execute(al::NerveKeeper* a1)
{
    KinopioTelescopeStateWaitFound* host = (KinopioTelescopeStateWaitFound*)a1->mHost;
    if (!host->isFound()) {
        al::setNerve((al::LiveActor*)host, &sKinopioTelescopeStateWaitFoundNrvWait);
        return;
    }
    if (!al::isStep((al::IUseNerve*)host, 0xF)) return;
    host->kill();
}

void KinopioTelescopeStateWaitFoundNrvWait::execute(al::NerveKeeper* a1)
{
    KinopioTelescopeStateWaitFound* host = (KinopioTelescopeStateWaitFound*)a1->mHost;
    if (!host->isFound()) return;
    al::setNerve((al::LiveActor*)host, &sKinopioTelescopeStateWaitFoundNrvFound);
}
