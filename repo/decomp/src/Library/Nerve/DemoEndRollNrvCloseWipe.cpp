#include "Library/Nerve/DemoEndRollNrvCloseWipe.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/DemoEndRollNrvCompletePhoto.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void DemoEndRollNrvCloseWipe::execute(al::NerveKeeper* a1)
{
    DemoEndRoll* host = (DemoEndRoll*)a1->mHost;
    bool v = al::isFirstStep((al::IUseNerve*)host);
    if (v) {
        host->endPhoto();
        host->mBlackFade->startClose(host->mCompletePhoto ? 0x2D : 0x3C);
        host->mGuideButton->end();
    }
    if (!host->mCompletePhoto) {
        bool v9 = al::isGreaterEqualStep((al::IUseNerve*)host, 0x96);
        if (v9) host->end();
    } else {
        bool v13 = al::isStep((al::IUseNerve*)host, 0x2D);
        if (v13) host->mSceneObjHolder->mPhoto->startEnd();
        bool v17 = al::isGreaterEqualStep((al::IUseNerve*)host, 0x4B);
        if (v17) al::setNerve((al::LiveActor*)host, &sDemoEndRollNrvCompletePhoto);
    }
}
