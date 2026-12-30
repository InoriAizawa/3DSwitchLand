#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WooGanSandNrvDeath.hpp"
#include "MapObj/AppearStepNrvDisappearTypes.hpp"
#include "MapObj/AppearStepNrvEndTypes.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void NrvAppearStep::AppearStepNrvDisappear::execute(al::NerveKeeper* a1)
{
    WooGanSandNrvDeath* host = (WooGanSandNrvDeath*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartActionIfExist((al::LiveActor*)host, "Disappear");
    if (!al::isActionEnd((al::LiveActor*)host)) return;
    al::setNerve((al::LiveActor*)host, &sAppearStepNrvEnd);
}
