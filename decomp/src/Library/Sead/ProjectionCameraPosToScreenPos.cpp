#include "Library/Sead/ProjectionCameraPosToScreenPos.hpp"

#include "Library/Sead/Projection.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void sead::Projection::doCameraPosToScreenPos(sead::Vector3f* out, const sead::Vector3f& cameraPos)
{
    if (mIsDirty) {
        updateMatrix(&mMatrix);
        mIsDirty = false;
        mIsDeviceDirty = true;
    }
    if (mIsDeviceDirty) {
        updateDeviceMatrix(&mDeviceMatrix, mMatrix, mDevicePosture);
        mIsDeviceDirty = false;
    }
    f32 x9 = cameraPos.x;
    f32 y = cameraPos.y;
    f32 z = cameraPos.z;
    f32 x10 = 1.0f / (mMatrix.m[13] * y + mMatrix.m[14] * z + (mMatrix.m[15] + mMatrix.m[12] * x9));
    out->x = (mMatrix.m[3] + mMatrix.m[0] * x9 + (mMatrix.m[1] * y + mMatrix.m[2] * z)) * x10;
    out->y = (mMatrix.m[7] + mMatrix.m[4] * x9 + (mMatrix.m[5] * y + mMatrix.m[6] * z)) * x10;
    out->z = (mMatrix.m[11] + mMatrix.m[8] * x9 + (mMatrix.m[9] * y + mMatrix.m[10] * z)) * x10;
}
