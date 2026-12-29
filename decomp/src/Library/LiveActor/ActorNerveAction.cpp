#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveAction.hpp"
#include "Library/Nerve/NerveKeeperSetNerve.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Types.hpp"

void al::LiveActor::startNerveAction()
{
    al::NerveAction* action;
    al::NerveKeeper* nerveKeeper = getNerveKeeper();
    al::NerveActionCtrl* actionCtrl = nerveKeeper->mActionCtrl;
    s32 currentNerve = getNerveKeeper()->getCurrentNerve();
    s32 actionNum = actionCtrl->mActionNum;
    s32 nerveValue = currentNerve;
    s32 i = 0;
    if (actionNum > 0) {
        al::NerveAction** actions = actionCtrl->mActions;
        for (;;) {
            action = actions[i];
            if ((u32)(s32)action == (u32)nerveValue) break;
            i++;
            if (actionNum <= i) return;
        }
        const char* actionName_ = action->getActionName();
        al::ActorActionKeeper* actorActionKeeper = mActorActionKeeper;
        if (actorActionKeeper) actorActionKeeper->startAction(actionName_);
        alNerveFunction::setNerveAction(this, actionName_);
    }
}
