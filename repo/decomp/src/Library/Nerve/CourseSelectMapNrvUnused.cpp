#include "Library/Nerve/CourseSelectMapNrvUnused.hpp"

#include "Layout/CourseSelectMap.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CourseSelectMapNrvUnused::execute(al::NerveKeeper* a1)
{
    al::isFirstStep((CourseSelectMap*)a1->mHost);
}
