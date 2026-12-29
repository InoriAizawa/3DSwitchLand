#include "Library/Nerve/CourseSelectBGNrvBestTime.hpp"

#include "Layout/CourseSelectBG.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CourseSelectBGNrvBestTime::execute(al::NerveKeeper* a1)
{
    ((CourseSelectBG*)a1->mHost)->exeWait();
}
