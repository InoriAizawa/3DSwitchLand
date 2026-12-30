#include "Library/Nerve/CourseSelectWorldButtonNrvEnd.hpp"

#include "Layout/CourseSelectWorldButton.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CourseSelectWorldButtonNrvEnd::execute(al::NerveKeeper* a1)
{
    CourseSelectWorldButton* host = (CourseSelectWorldButton*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::startPaneGroupAnim(host, "InOut", "End", 0);
}
