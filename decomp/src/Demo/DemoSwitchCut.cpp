#include "Demo/DemoSwitchCut.hpp"

#include "Demo/DemoSceneObj.hpp"
#include "Demo/DemoSwitch.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/DemoSwitchNrvOff.hpp"
#include "Library/Nerve/DemoSwitchNrvOffDelay.hpp"
#include "Library/Nerve/DemoSwitchNrvOn.hpp"
#include "Library/Nerve/DemoSwitchNrvOnDelay.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Types.hpp"

void DemoSwitch::startCut(s32 cut)
{
    const char* actionName = ((DemoSceneObj&)*this).getActionName(cut);
    if (actionName) {
        if (al::isEqualString("On", actionName)) {
            al::setNerve(this, &sDemoSwitchNrvOn);
            return;
        }
        if (al::isEqualString("Off", actionName)) {
            al::setNerve(this, &sDemoSwitchNrvOff);
            return;
        }
        if (al::isEqualString("OnArg0", actionName)) {
            mDelay = mDelay0;
            al::setNerve(this, &sDemoSwitchNrvOnDelay);
            return;
        }
        if (al::isEqualString("OffArg0", actionName)) {
            mDelay = mDelay0;
            al::setNerve(this, &sDemoSwitchNrvOffDelay);
            return;
        }
        if (al::isEqualString("OnArg1", actionName)) {
            mDelay = mDelay1;
            al::setNerve(this, &sDemoSwitchNrvOnDelay);
            return;
        }
        if (al::isEqualString("OffArg1", actionName)) {
            mDelay = mDelay1;
            al::setNerve(this, &sDemoSwitchNrvOffDelay);
        }
    }
}

void DemoSwitch::init(const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo)
{
    ((DemoSceneObj&)*this).DemoSceneObj::init(info, parentInfo);
    init(info);
}

void DemoSwitch::end()
{
    s32 stateAfterDemo = mStateAfterDemo;
    if (stateAfterDemo == 0) {
        al::offStageSwitchA(&((al::IUseStageSwitch&)*this));
        return;
    }
    if (stateAfterDemo != 1) return;
    al::onStageSwitchA(&((al::IUseStageSwitch&)*this));
}
