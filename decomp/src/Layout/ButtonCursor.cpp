#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonCursor.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/ButtonCursorNrvAppear.hpp"
#include "Library/Nerve/ButtonCursorNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

ButtonCursor::ButtonCursor(const al::LayoutInitInfo& info, bool isTop)
    : al::LayoutActor("\203\173\203\136\203\223\203\112\201\133\203\134\203\213" /* ボタンカーソル */)
{
    mCenter = *&sead::Vector2f::zero;
    mSize = *&sead::Vector2f::zero;
    initNerve(&sButtonCursorNrvWait, 0);
    al::initLayoutActor(this, info, "Cursor", isTop ? "Top" : NULL);
}
