#include "Library/Nerve/CourseSelectPlayerNrvRun.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvRunEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectPlayerRunDirection.hpp"
#include "Types.hpp"

void CourseSelectPlayerNrvRun::execute(al::NerveKeeper* a1)
{
    CourseSelectPlayer* host = (CourseSelectPlayer*)a1->mHost;
    f32 distance = host->updateRun();
    f32 runEndDistance = host->mIsRunOn ? 104.0f : 80.0f;
    if (!(distance <= runEndDistance)) return;
    al::setNerve((al::LiveActor*)host, &sCourseSelectPlayerNrvRunEnd);
}
