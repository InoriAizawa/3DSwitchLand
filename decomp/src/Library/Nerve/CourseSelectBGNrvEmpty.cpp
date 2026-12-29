#include "Library/Nerve/CourseSelectBGNrvEmpty.hpp"

#include "Layout/CourseSelectBG.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CourseSelectBGNrvEmpty::execute(al::NerveKeeper* a1)
{
    al::isFirstStep((CourseSelectBG*)a1->mHost);
}
