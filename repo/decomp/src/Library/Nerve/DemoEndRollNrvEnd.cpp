#include "Library/Nerve/DemoEndRollNrvEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void DemoEndRollNrvEnd::execute(al::NerveKeeper* a1)
{
    DemoEndRoll* host = (DemoEndRoll*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mCompletePhoto->mIsIgnoreAccel = true;
        host->mBlackFade->startClose(0x3C);
        host->mGuideButton->end();
    }
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x96)) return;
    host->end();
}
