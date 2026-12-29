#include "Library/Sead/ViewportProject.hpp"

#include "Library/Sead/Viewport.hpp"
#include "Math/Vector.hpp"

void sead::Viewport::project(sead::Vector2f* out, const sead::Vector2f& normalizedPos)
{
    out->x = (mMaxX - mMinX) * 0.5f * normalizedPos.x;
    out->y = (mMaxY - mMinY) * 0.5f * normalizedPos.y;
}
