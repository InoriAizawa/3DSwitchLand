#include "Layout/InkOnScreen.hpp"

#include "Input/MicLevelInputParts.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"

void InkOnScreen::init(const al::ActorInitInfo& info)
{
    al::initNerveAction(this, "Hidden", &sInkOnScreenNerveActionCollector, 0);
    al::initChildActorWithArchiveNameNoPlacementInfo(this, info, "PackunInkBullet", "GameInkScreen");
    al::initActorSeKeeper(this, sead::SafeString("InkOnScreen"), 4);
    rp::startMicLevelInput();
    makeActorDead();
}

void InkOnScreen::appear()
{
    al::LiveActor::appear();
    unk64 = 0;
    al::startNerveAction(this, "Appear");
}

InkOnScreen::InkOnScreen(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    unk64 = 0;
    unk60 = 0x96;
}
