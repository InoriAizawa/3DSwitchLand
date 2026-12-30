#include "Library/Nerve/InkOnScreenNrvWait.hpp"

#include "Layout/InkOnScreen.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Save/CoinNum.hpp"
#include "Types.hpp"

const char* InkOnScreenNrvWait::getActionName()
{
    return "Wait";
}

void InkOnScreenNrvWait::execute(al::NerveKeeper* a1)
{
    InkOnScreen* host = (InkOnScreen*)a1->mHost;
    if (!(rp::getMicLevel() > 0.0f)) {
        host->unk64 = 0;
    } else {
        s32 v2 = host->unk64 + 1;
        host->unk64 = v2;
        if (v2 == 3) {
            if (al::isLessEqualStep(host, 0x5C)) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyInkBlow");
            al::startNerveAction(host, "Blow");
            return;
        }
    }
    if (!al::isGreaterStep(host, host->unk60)) return;
    al::startNerveAction(host, "End");
}
