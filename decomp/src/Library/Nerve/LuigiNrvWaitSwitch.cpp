#include "Library/Nerve/LuigiNrvWaitSwitch.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/LuigiNrvHelp.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Npc/Luigi.hpp"
#include "Types.hpp"

void LuigiNrvWaitSwitch::execute(al::NerveKeeper* a1)
{
    Luigi* host = (Luigi*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host)) && al::isOnStageSwitchB(&((al::IUseStageSwitch&)*host))) {
        al::setNerve(host, &sLuigiNrvHelp);
        return;
    }
    if (al::isNear(host, rp::getPlayerPos(), 5500.0f)) {
        if (host->mHelpSeStep == 0) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSvLuigiHelpMeNear");
        s32 v7 = host->mHelpSeStep + 1;
        host->mHelpSeStep = v7;
        if (v7 >= 0x96) host->mHelpSeStep = 0;
    }
}
