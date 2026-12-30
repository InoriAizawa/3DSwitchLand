#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/ButtonCursor.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/PaneLocalTrans.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonCursorNrvAppear.hpp"
#include "Library/Nerve/ButtonCursorNrvPush.hpp"
#include "Library/Nerve/ButtonCursorNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void ButtonCursor::setRect(const sead::Vector2f& center, const sead::Vector2f& size)
{
    sead::Vector2f upperLeft;
    sead::Vector2f lowerLeft;
    sead::Vector2f upperRight;
    sead::Vector2f lowerRight;
    f32 x;
    f32 y = center.y;
    mCenter.x = center.x;
    mCenter.y = y;
    mSize = size;
    x = mCenter.y + mSize.y * 0.5f;
    upperLeft.x = mCenter.x - mSize.x * 0.5f;
    upperLeft.y = x;
    f32 x2 = mCenter.y - mSize.y * 0.5f;
    lowerLeft.x = mCenter.x - mSize.x * 0.5f;
    lowerLeft.y = x2;
    f32 x3 = mCenter.y + mSize.y * 0.5f;
    upperRight.x = mCenter.x + mSize.x * 0.5f;
    upperRight.y = x3;
    f32 x4 = mCenter.y - mSize.y * 0.5f;
    lowerRight.x = mCenter.x + mSize.x * 0.5f;
    lowerRight.y = x4;
    al::setPaneLocalTrans(this, sead::SafeString("CursorUL"), upperLeft);
    al::setPaneLocalTrans(this, sead::SafeString("CursorDL"), lowerLeft);
    al::setPaneLocalTrans(this, sead::SafeString("CursorUR"), upperRight);
    al::setPaneLocalTrans(this, sead::SafeString("CursorDR"), lowerRight);
}

void ButtonCursor::startPush()
{
    if (!al::isNerve((al::LiveActor*)this, &sButtonCursorNrvWait) || !mIsAlive) return;
    al::setNerve((al::LiveActor*)this, &sButtonCursorNrvPush);
}
