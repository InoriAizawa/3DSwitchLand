#include "Library/Nerve/ButtonCursorNrvEnd.hpp"

#include "Layout/ButtonCursor.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void ButtonCursorNrvEnd::execute(al::NerveKeeper* a1)
{
    ButtonCursor* host = (ButtonCursor*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "End");
    if (!al::isLayoutAnimEnd(host)) return;
    host->kill();
}
