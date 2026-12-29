#include "Library/Nerve/TitleSceneStateStreetPassNrvOpenBackground.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"

void TitleSceneStateStreetPassNrvOpenBackground::execute(al::NerveKeeper* a1)
{
    TitleSceneStateStreetPass* host = (TitleSceneStateStreetPass*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    host->mBackground->startOpen(-1);
}
