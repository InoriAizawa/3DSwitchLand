#include "Library/Rail/RailSection.hpp"

#include "Library/Area/AreaShapeTypes.hpp"
#include "Library/Rail/BezierRailPartCalc.hpp"
#include "Library/Rail/RailSectionCalc.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::RailSection::set(const sead::Vector3f& start, const sead::Vector3f& startHandle, const sead::Vector3f& endHandle, const sead::Vector3f& end)
{
    f32 startDiffX = start.x - startHandle.x;
    if (-0.1f <= startDiffX && startDiffX <= 0.1f) {
        f32 startDiffY = start.y - startHandle.y;
        if (startDiffY >= -0.1f && startDiffY <= 0.1f) {
            f32 startDiffZ = start.z - startHandle.z;
            if (startDiffZ >= -0.1f && startDiffZ <= 0.1f) {
                f32 endDiffX = end.x - endHandle.x;
                if (endDiffX >= -0.1f && endDiffX <= 0.1f) {
                    f32 endDiffY = end.y - endHandle.y;
                    if (endDiffY >= -0.1f && endDiffY <= 0.1f) {
                        f32 endDiffZ = end.z - endHandle.z;
                        if (endDiffZ >= -0.1f && endDiffZ <= 0.1f) {
                            al::LinearRailPart* linearPart = new al::LinearRailPart();
                            mLinearPart = linearPart;
                            (linearPart)->set(start, end);
                            return;
                        }
                    }
                }
            }
        }
    }
    al::BezierRailPart* bezierPart = new al::BezierRailPart();
    mBezierPart = bezierPart;
    (bezierPart)->set(start, startHandle, endHandle, end);
}

al::RailSection::RailSection()
{
    mBezierPart = NULL;
    mLinearPart = NULL;
}

void al::AreaShape::setScale(const sead::Vector3f& scale)
{
    mScale.x = scale.x;
    mScale.y = scale.y;
    mScale.z = scale.z;
}
