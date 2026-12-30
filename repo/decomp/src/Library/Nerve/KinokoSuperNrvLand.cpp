#include "Library/Nerve/KinokoSuperNrvLand.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/KinokoSuper.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KinokoSuperNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersPackunFire.hpp"

void KinokoSuperNrvLand::execute(al::NerveKeeper* a1)
{
    KinokoSuper* host = (KinokoSuper*)a1->mHost;
    if (al::isFirstStep(host)) rp::startItemWait(host, "Land");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKinokoSuperNrvWait);
}
