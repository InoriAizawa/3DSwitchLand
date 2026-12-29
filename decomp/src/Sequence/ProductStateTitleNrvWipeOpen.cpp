#include "Sequence/ProductStateTitleNrvWipeOpen.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/DualWipe.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sequence/ProductStateTitle.hpp"
#include "Sequence/ProductStateTitleNrvRemoveAllConfirmFirst.hpp"
#include "Sequence/ProductStateTitleNrvTitle.hpp"
#include "Sequence/ProductStateTitleNrvWipeOpenFirst.hpp"
#include "System/StaticInitializersCounterMii.hpp"

void ProductStateTitleNrvWipeOpen::execute(al::NerveKeeper* a1)
{
    ProductStateTitle* host = (ProductStateTitle*)a1->mHost;
    if (al::isNerve((al::LiveActor*)host, &sProductStateTitleNrvWipeOpenFirst) && al::isPadHoldA(0) && al::isPadHoldB(0) && al::isPadHoldY(0) && al::isPadHoldY(0)) host->mIsRemoveAllFile = true;
    if (!host->mProductSequence->mWipeHolder->isActiveFadeBlack()) {
        if (!host->mIsRemoveAllFile) {
            al::setNerve((al::LiveActor*)host, &sProductStateTitleNrvTitle);
            return;
        }
        al::setNerve((al::LiveActor*)host, &sProductStateTitleNrvRemoveAllConfirmFirst);
        host->mIsRemoveAllFile = false;
    }
}
