#include "Library/Nerve/TitleSceneStateStreetPassNrvEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"

void rp::setEulaDisagreed(bool isDisagreed)
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    gameDataHolder->mCommonData->setFlag("EULA\224\361\223\257\210\323" /* EULA非同意 */, isDisagreed);
}

void rp::setStreetPassRestricted(bool isRestricted)
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    gameDataHolder->mCommonData->setFlag("\203\171\203\101\203\214\203\223\203\136\203\213\203\122\203\223\203\147\203\215\201\133\203\213\202\267\202\352\210\341\202\242\220\247\214\300" /* ペアレンタルコントロールすれ違い制限 */, isRestricted);
}

void rp::setStreetPassAllowed(bool isAllowed)
{
    getGameDataHolder()->mCommonData->mIsStreetPassAllowed = isAllowed;
}

void TitleSceneStateStreetPassNrvEnd::execute(al::NerveKeeper* a1)
{
    TitleSceneStateStreetPass* host = (TitleSceneStateStreetPass*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        bool isAllowed = host->mIsStreetPassAllowed;
        host->mIsFirstTime = false;
        host->mIsBackgroundClosed = false;
        if (!isAllowed) {
            rp::setStreetPassAllowed(false);
            rp::setStreetPassRestricted(rp::isStreetPassRestrictedByParentalControl());
            rp::setEulaDisagreed(rp::isEulaAgreed() ^ 1);
            host->mIsConfig = false;
            return;
        }
        rp::setStreetPassAllowed(true);
        rp::setStreetPassRestricted(rp::isStreetPassRestrictedByParentalControl());
        rp::setEulaDisagreed(rp::isEulaAgreed() ^ 1);
        host->mIsConfig = false;
    }
}
