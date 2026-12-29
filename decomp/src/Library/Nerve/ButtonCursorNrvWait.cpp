#include "Library/Nerve/ButtonCursorNrvWait.hpp"

#include "Layout/ButtonCursor.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void ButtonCursorNrvWait::execute(al::NerveKeeper* a1)
{
    ButtonCursor* host = (ButtonCursor*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
}
