#include "Library/Nerve/ProductStateMysteryBoxNrvLoadEnd.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateMysteryBoxNrvPlay.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/ViewportFrameBufferPos.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateMysteryBox.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void ProductStateMysteryBoxNrvLoadEnd::execute(al::NerveKeeper* a1)
{
    ProductStateMysteryBox* host = (ProductStateMysteryBox*)a1->mHost;
    rp::drawMiiTextures(this, a1, 0, 0);
    host->mProductSequence->mWipeHolder->startOpenAll();
    rp::endDrawCapturedScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateMysteryBoxNrvPlay);
}
