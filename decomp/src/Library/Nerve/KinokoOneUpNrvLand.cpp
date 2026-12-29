#include "Library/Nerve/KinokoOneUpNrvLand.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/KinokoOneUp.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KinokoOneUpNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersPackunFire.hpp"

void KinokoOneUpNrvLand::execute(al::NerveKeeper* a1)
{
    KinokoOneUp* host = (KinokoOneUp*)a1->mHost;
    if (al::isFirstStep(host)) rp::startItemWait(host, "Land");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKinokoOneUpNrvWait);
}
