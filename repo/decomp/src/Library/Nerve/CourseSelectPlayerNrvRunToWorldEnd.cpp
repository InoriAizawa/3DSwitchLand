#include "Library/Nerve/CourseSelectPlayerNrvRunToWorldEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectPlayer.hpp"

void CourseSelectPlayerNrvRunToWorldEnd::execute(al::NerveKeeper* a1)
{
    CourseSelectPlayer* host = (CourseSelectPlayer*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    al::tryStartAction(host->mActor, host->mWaitActionName);
}
