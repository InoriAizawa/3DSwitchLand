#include "Item/ItemAppear.hpp"
#include "Layout/ButtonCursor.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonCursorNrvEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersCounterMii.hpp"

void ButtonCursor::end()
{
    if (al::isNerve((al::LiveActor*)this, &sButtonCursorNrvEnd) || !mIsAlive) return;
    al::setNerve((al::LiveActor*)this, &sButtonCursorNrvEnd);
}
