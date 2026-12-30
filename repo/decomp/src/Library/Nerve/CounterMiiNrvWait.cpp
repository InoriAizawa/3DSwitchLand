#include "Library/Nerve/CounterMiiNrvWait.hpp"

#include "Layout/CounterMii.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Types.hpp"

void CounterMiiNrvWait::execute(al::NerveKeeper* a1)
{
    CounterMii* host = (CounterMii*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startLayoutAnim(host, "Wait");
        rp::setPaneMiiPicture(host, "PicMii", "ShaMii", &host->mBox->mMii, (s32)(s32)0xFF00FF00);
        rp::setPaneStringStar(host, "TxtStar", host->mStarNum, host->mIsAssistBlockUnused);
    }
}
