#include "Library/Nerve/ButtonCursorNrvAppear.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonCursor.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonCursorNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void ButtonCursorNrvAppear::execute(al::NerveKeeper* a1)
{
    ButtonCursor* host = (ButtonCursor*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sButtonCursorNrvWait);
}
