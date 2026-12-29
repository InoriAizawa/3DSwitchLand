#include "Library/Nerve/KinokoOneUpNrvMove.hpp"

#include "Item/KinokoOneUp.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"

void KinokoOneUpNrvMove::execute(al::NerveKeeper* a1)
{
    KinokoOneUp* host = (KinokoOneUp*)a1->mHost;
    al::updateNerveState(host);
    if (al::isValidAudioKeeper(&((al::IUseAudioKeeper&)*host))) al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvItemRunning", 2);
}
