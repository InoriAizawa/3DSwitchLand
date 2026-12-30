#include "Library/Nerve/GoAndReturnPartsNrvGoEnd.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/GoAndReturnParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

const char* GoAndReturnPartsNrvGoEnd::getActionName()
{
    return "GoEnd";
}

void GoAndReturnPartsNrvGoEnd::execute(al::NerveKeeper* nerveKeeper)
{
    GoAndReturnParts* host = (GoAndReturnParts*)nerveKeeper->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartActionIfExist(host, "GoEnd");
        s32 waitTime = al::getCurrentKeyArg2(host->mKeyPoseKeeper);
        if (waitTime >= 0) host->mWaitTime = waitTime;
        if (al::isExistAction(host, "GoEnd")) host->mWaitTime = toInt(al::getActionFrameMax(host, "GoEnd"));
    }
    if (!al::isGreaterEqualStep(host, host->mWaitTime)) return;
    al::startNerveAction(host, "Return");
}
