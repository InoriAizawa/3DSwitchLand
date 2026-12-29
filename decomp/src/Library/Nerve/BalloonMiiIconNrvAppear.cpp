#include "Library/Nerve/BalloonMiiIconNrvAppear.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/BalloonMiiIcon.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/BalloonMiiIconNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Types.hpp"

void BalloonMiiIconNrvAppear::execute(al::NerveKeeper* a1)
{
    BalloonMiiIcon* host = (BalloonMiiIcon*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    rp::setPaneMiiPicture(host, "PicMii", "ShaMii", host->mMiiData, (s32)(s32)0xFF00FF00);
    s32 starNum = host->mStarNum;
    if (starNum > 0) rp::setPaneStringStar(host, "TxtStar", starNum, host->mIsEmitEffect);
    al::setNerve((al::LiveActor*)host, &sBalloonMiiIconNrvWait);
}
