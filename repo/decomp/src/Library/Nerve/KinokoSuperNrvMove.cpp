#include "Library/Nerve/KinokoSuperNrvMove.hpp"

#include "Item/KinokoSuper.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"

void KinokoSuperNrvMove::execute(al::NerveKeeper* a1)
{
    KinokoSuper* host = (KinokoSuper*)a1->mHost;
    al::updateNerveState(host);
    if (al::isValidAudioKeeper(&((al::IUseAudioKeeper&)*host))) al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvItemRunning", 2);
}
