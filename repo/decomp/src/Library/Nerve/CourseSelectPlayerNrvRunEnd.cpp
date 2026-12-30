#include "Library/Nerve/CourseSelectPlayerNrvRunEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectPlayerRunDirection.hpp"
#include "Types.hpp"

void CourseSelectPlayerNrvRunEnd::execute(al::NerveKeeper* a1)
{
    CourseSelectPlayer* host = (CourseSelectPlayer*)a1->mHost;
    bool isFirstStep = al::isFirstStep((al::IUseNerve*)host);
    if (isFirstStep) host->mPrevCourseIndex = host->mCourseIndex;
    f32 distance = host->updateRun();
    f32 waitDistance = host->mIsRunOn ? 52.0f : 40.0f;
    if (!(distance < waitDistance)) return;
    al::setNerve((al::LiveActor*)host, &sCourseSelectPlayerNrvWait);
}
