#include "Library/Nerve/GyroLauncherNrvCancel.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GyroLauncherNrvDokanOut.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/GyroLauncher.hpp"

void GyroLauncherNrvCancel::execute(al::NerveKeeper* a1)
{
    GyroLauncher* host = (GyroLauncher*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Cancel");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGyroLauncherNrvDokanOut);
}
