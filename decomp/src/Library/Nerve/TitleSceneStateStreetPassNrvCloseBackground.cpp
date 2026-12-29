#include "Library/Nerve/TitleSceneStateStreetPassNrvCloseBackground.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "Types.hpp"

void TitleSceneStateStreetPassNrvCloseBackground::execute(al::NerveKeeper* a1)
{
    TitleSceneStateStreetPass* host = (TitleSceneStateStreetPass*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mBackground->startClose(-1);
    if (host->mBackground->isCloseEnd()) {
        al::setNerve((al::LiveActor*)host, host->mNextNerve);
        host->mNextNerve = NULL;
    }
}
