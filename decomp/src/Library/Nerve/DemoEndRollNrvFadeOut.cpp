#include "Library/Nerve/DemoEndRollNrvFadeOut.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/DemoEndRollNrvLetter.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void DemoEndRollNrvFadeOut::execute(al::NerveKeeper* a1)
{
    DemoEndRoll* host = (DemoEndRoll*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mBlackFade->startClose(0x3C);
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x96)) return;
    if (!host->mSceneObjHolder->mPhoto) {
        host->end();
        return;
    }
    al::setNerve((al::LiveActor*)host, &sDemoEndRollNrvLetter);
}
