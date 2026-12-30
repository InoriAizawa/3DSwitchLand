#include "Library/Sead/DirectProjection.hpp"

#include "Library/Nw/Matrix44f.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Sead/ViewportParts.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

sead::DirectProjection::DirectProjection()
{
    mIsDirty = true;
    mIsDeviceDirty = true;
    mDevicePosture = sDefaultDevicePosture;
    mDeviceZScale = sDefaultDeviceZScale;
    mDeviceZOffset = sDefaultDeviceZOffset;
    nn::math::MTX44Copy(&mDirectProjectionMatrix, &sIdentityMatrix44);
    mIsDirty = true;
}

void sead::DirectProjection::updateMatrix(sead::Matrix44f* out)
{
    out->copy(mDirectProjectionMatrix);
}

s32 sead::DirectProjection::getProjectionType()
{
    return 2;
}
