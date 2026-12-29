#include "Library/Rail/RailSectionCalc.hpp"

#include "Layout/GuideMiiPresent.hpp"
#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nw/Layout.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Rail/BezierRailPartCalc.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

F2 GuideMiiPresent::getRootPaneTrans2D()
{
    F3 q1;
    q1 = getRootPaneTrans();
    f32 rootPaneTrans3 = q1.v[0];
    f32 rootPaneTrans4 = q1.v[1];
    return pack(rootPaneTrans3, rootPaneTrans4);
}

F3 GuideMiiPresent::getRootPaneTrans()
{
    nw::lyt::Pane* rootPane = mLayoutKeeper->mLayout->mRootPane;
    if (*data_003F3620 != 0) {
        const char* p = sEmptyString.cstr();
        rootPane = rootPane->findPaneByName(p, true);
    }
    return pack(rootPane->mTranslate.x, rootPane->mTranslate.y, rootPane->mTranslate.z);
}

void al::RailSection::calcEnd(sead::Vector3f* pos)
{
    al::BezierRailPart* bezierPart = mBezierPart;
    if (!bezierPart) {
        mLinearPart->calcEnd(pos);
        return;
    }
    bezierPart->calcEnd(pos);
}

void al::LinearRailPart::calcEnd(sead::Vector3f* pos)
{
    pos->setAdd(mStart, mStartToEnd);
}

void al::RailSection::calcStart(sead::Vector3f* pos)
{
    al::BezierRailPart* bezierPart = mBezierPart;
    if (!bezierPart) {
        mLinearPart->getStart(pos);
        return;
    }
    bezierPart->getStart(pos);
}

void al::LinearRailPart::getStart(sead::Vector3f* pos)
{
    pos->x = mStart.x;
    pos->y = mStart.y;
    pos->z = mStart.z;
}

void al::LinearRailPart::getStartToEnd(sead::Vector3f* dir)
{
    dir->x = mStartToEnd.x;
    dir->y = mStartToEnd.y;
    dir->z = mStartToEnd.z;
}

f32 al::RailSection::calcRate(f32 distance)
{
    al::BezierRailPart* bezierPart = mBezierPart;
    if (bezierPart) return bezierPart->calcRate(distance);
    f32 x = distance;
    f32 length = mLinearPart->mLength;
    if (x < 0.0f) {
        x = 0.0f;
    } else if (x > length) {
        x = length;
    }
    return x / length;
}

// The result is the square of the distance.
f32 al::RailSection::calcNearestLength(f32* outLength, const sead::Vector3f& pos, f32 length, f32 interval)
{
    sead::Vector3f startToPos;
    sead::Vector3f nearestPos;
    al::BezierRailPart* bezierPart = mBezierPart;
    if (bezierPart) return bezierPart->calcNearestLength(outLength, pos, length, interval);
    al::LinearRailPart* linearRailPart = mLinearPart;
    startToPos.setSub(pos, linearRailPart->mStart);
    f32 partLength = linearRailPart->mLength;
    f32 rate = (startToPos.x * linearRailPart->mStartToEnd.x + startToPos.y * linearRailPart->mStartToEnd.y + startToPos.z * linearRailPart->mStartToEnd.z) / (partLength * partLength);
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    nearestPos.setMulAdd(rate, linearRailPart->mStartToEnd, linearRailPart->mStart);
    f32 diffX = nearestPos.x - pos.x;
    f32 diffY = nearestPos.y - pos.y;
    f32 diffZ = nearestPos.z - pos.z;
    *outLength = length * rate;
    return diffX * diffX + diffY * diffY + diffZ * diffZ;
}

void al::RailSection::calcPos(sead::Vector3f* pos, f32 rate)
{
    al::BezierRailPart* bezierPart = mBezierPart;
    if (bezierPart) {
        bezierPart->calcPos(pos, rate);
        return;
    }
    al::LinearRailPart* linearRailPart = mLinearPart;
    pos->setMulAdd(rate, linearRailPart->mStartToEnd, linearRailPart->mStart);
}
