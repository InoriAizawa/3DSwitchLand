#include "Library/Sead/ViewportParts.hpp"

#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Types.hpp"

sead::Viewport::Viewport()
{
    f32 x;
    f32 y;
    f32 x2;
    f32 y2;
    f32 x3;
    mMinX = 3.40282347e38f;
    mMinY = 3.40282347e38f;
    mMaxX = -3.40282347e38f;
    mMaxY = -3.40282347e38f;
    u8 devicePosture = sDefaultDevicePosture;
    mDevicePosture = devicePosture;
    sead::FrameBufferCtr* frameBuffer = sBoundFrameBuffer;
    switch (devicePosture) {
    case 0: case 3: case 4: case 5:
        x = frameBuffer->mVirtualSize.x;
        y = frameBuffer->mVirtualSize.y;
        x2 = y;
        if (0.0f < x) {
            mMinX = 0.0f;
        } else {
            mMinX = x;
            x = 0.0f;
        }
        mMaxX = x;
        if (0.0f < x2) goto L23;
        break;
    case 1: case 2:
        y2 = frameBuffer->mVirtualSize.y;
        y = frameBuffer->mVirtualSize.x;
        x3 = y;
        if (0.0f < y2) {
            mMinX = 0.0f;
        } else {
            mMinX = y2;
            y2 = 0.0f;
        }
        mMaxX = y2;
        if (0.0f < x3) goto L23;
        break;
    default:
        return;
    }
    mMinY = y;
    mMaxY = 0.0f;
    return;
L23:;
    mMinY = 0.0f;
    mMaxY = y;
}

sead::Viewport::Viewport(f32 x, f32 y, f32 width, f32 height)
{
    if (x < x + width) {
        mMinX = x;
        mMaxX = x + width;
    } else {
        mMinX = x + width;
        mMaxX = x;
    }
    if (y < y + height) {
        mMinY = y;
        mMaxY = y + height;
    } else {
        mMinY = y + height;
        mMaxY = y;
    }
    mDevicePosture = sDefaultDevicePosture;
}
