#include "Library/Nw/Matrix44f.hpp"
#include "Library/Sead/DirectProjection.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::DirectProjection::setDirectProjectionMatrix(const sead::Matrix44f& mtx, s32 devicePosture)
{
    mDirectProjectionMatrix.copy(mtx);
    switch (devicePosture) {
    case 1:
        mDirectProjectionMatrix.swapXYRows();
        break;
    case 2:
        mDirectProjectionMatrix.swapXYRows();
        mDirectProjectionMatrix.m[4] = -mDirectProjectionMatrix.m[4];
        mDirectProjectionMatrix.m[5] = -mDirectProjectionMatrix.m[5];
        mDirectProjectionMatrix.m[6] = -mDirectProjectionMatrix.m[6];
        mDirectProjectionMatrix.m[7] = -mDirectProjectionMatrix.m[7];
        goto L5B;
    case 3:
        mDirectProjectionMatrix.m[0] = -mDirectProjectionMatrix.m[0];
        mDirectProjectionMatrix.m[1] = -mDirectProjectionMatrix.m[1];
        mDirectProjectionMatrix.m[2] = -mDirectProjectionMatrix.m[2];
        mDirectProjectionMatrix.m[3] = -mDirectProjectionMatrix.m[3];
        mDirectProjectionMatrix.m[4] = -mDirectProjectionMatrix.m[4];
        mDirectProjectionMatrix.m[5] = -mDirectProjectionMatrix.m[5];
        mDirectProjectionMatrix.m[6] = -mDirectProjectionMatrix.m[6];
        mDirectProjectionMatrix.m[7] = -mDirectProjectionMatrix.m[7];
        goto L5B;
    case 4:
        break;
    case 5:
        mDirectProjectionMatrix.m[4] = -mDirectProjectionMatrix.m[4];
        mDirectProjectionMatrix.m[5] = -mDirectProjectionMatrix.m[5];
        mDirectProjectionMatrix.m[6] = -mDirectProjectionMatrix.m[6];
        mDirectProjectionMatrix.m[7] = -mDirectProjectionMatrix.m[7];
        goto L5B;
    case 0: default:
        goto L5B;
    }
    mDirectProjectionMatrix.m[0] = -mDirectProjectionMatrix.m[0];
    mDirectProjectionMatrix.m[1] = -mDirectProjectionMatrix.m[1];
    mDirectProjectionMatrix.m[2] = -mDirectProjectionMatrix.m[2];
    mDirectProjectionMatrix.m[3] = -mDirectProjectionMatrix.m[3];
L5B:;
    mIsDirty = true;
}
