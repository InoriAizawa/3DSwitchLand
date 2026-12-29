#include "Library/Collision/SphereMoveTriangleFilter.hpp"

#include "Library/Collision/TriangleFilterBase.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::SphereMoveTriangleFilter::isInvalidTriangle(const al::Triangle& triangle)
{
    s32 hitPrismNum;
    al::TriangleFilterBase* filter = mFilter;
    if (!filter || vcall<s32>(filter, 0x0, (s32)&triangle) == 0) {
        s32 i = 0;
        if (mHitPrismNum != 0) {
            do {
                s32 maxHitPrismNum = mMaxHitPrismNum;
                s32 v2 = mFirstHitPrismIndex + i;
                if (maxHitPrismNum <= v2) v2 -= maxHitPrismNum;
                if (mHitPrisms[v2] == triangle.mPrism) return true;
                hitPrismNum = mHitPrismNum;
                i++;
            } while (&mHitPrisms != &mHitPrisms || i != hitPrismNum);
        }
        return false;
    }
    return true;
}
