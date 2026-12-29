#include "Sequence/ProductStateTitleNrvEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Save/GameDataFlag.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sequence/ProductStateTitle.hpp"
#include "System/Application.hpp"

void ProductStateTitleNrvEnd::execute(al::NerveKeeper* a1)
{
    ProductStateTitle* host = (ProductStateTitle*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        bool isOpeningPlayed = isGameDataFlagOn("\203\111\201\133\203\166\203\152\203\223\203\117\216\300\215\163" /* オープニング実行 */);
        WipeHolder* wipeHolder = host->mProductSequence->mWipeHolder;
        if (!isOpeningPlayed) {
            wipeHolder->tryCloseFadeBlack(0x1E);
        } else {
            wipeHolder->tryCloseFadeWhite(0x1E);
        }
        host->mProductSequence->mSecondResourceThread->start();
    }
    if (!host->mProductSequence->mSecondResourceThread->mIsDone) return;
    host->kill();
}
