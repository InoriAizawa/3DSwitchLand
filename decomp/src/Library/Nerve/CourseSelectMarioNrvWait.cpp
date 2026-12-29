#include "Library/Nerve/CourseSelectMarioNrvWait.hpp"

#include "Layout/CourseSelectMario.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CourseSelectMarioNrvWait::execute(al::NerveKeeper* a1)
{
    al::isFirstStep((CourseSelectMario*)a1->mHost);
}
