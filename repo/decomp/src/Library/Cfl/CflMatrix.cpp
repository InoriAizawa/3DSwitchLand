#include "Library/Cfl/CflMatrix.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/S_003D7C0C.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nw/RomFileStream.hpp"
#include "Library/Rail/RailRiderIsReachedStart.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_003EF160;

s32 cfl::getResourceSize()
{
    s32 path[128];
    s32 b40[3];
    nn::fs::FileInputStream fileInputStream;
    s32 v10;
    s32 v11;
    s32 size = 0;
    if (cfl::mountResource() == cCflResult_Success) {
        s32 cachedSize = data_003EF160;
        if (cachedSize != 0) {
            size = cachedSize;
        } else {
            fileInputStream.mFile.mFile = 0;
            fileInputStream.mFile.mPositionLow = 0;
            fileInputStream.mFile.mPositionHigh = 0;
            fileInputStream.mFile.mSizeLow = 0;
            fileInputStream.mFile.mSizeHigh = 0;
            S_003D7C0C* s_003D7C0C = data_003D7C0C;
            field<s32>(&fileInputStream, 0x0) = (s32)s_003D7C0C;
            field<s32>(&fileInputStream, field<s32>(s_003D7C0C, -0x30)) = data_003D7C18;
            s32 pathLength = mbstowcs(NULL, "$CFLRES:/CFL_Res.dat", 0) + 1;
            if ((u32)pathLength > 0x106) pathLength = 0x106;
            mbstowcs((const char16*)path, "$CFLRES:/CFL_Res.dat", pathLength);
            fileInputStream.mFile.mSizeLow = 0;
            fileInputStream.mFile.mSizeHigh = 0;
            fileInputStream.mFile.mPositionLow = 0;
            fileInputStream.mFile.mPositionHigh = 0;
            s32 v8 = fileInputStream.mFile.tryOpen((const char16*)path, 1);
            if ((v8 >> 0x1F) + 1 == 0) {
                v10 = (u32)v8 >> 0x1E & 1;
                v11 = (u32)v8 >> 0x1F;
                if (v11 != 0) nn::applet::handleFailedResult(v8);
            } else {
                s32 v14 = fileInputStream.mFile.tryGetSize((s64*)b40);
                s32 v16 = (u32)v14 >> 0x1E & 1;
                if ((s32)((u32)v14 >> 0x1F) != 0) nn::applet::handleFailedResult(v14);
                size = field<s32>(b40, 0x0);
                v10 = (v16 != 0);
                v11 = fileInputStream.mFile.mFile & ~1;
                if (v11 != 0) {
                    nn::fs::closeFile((void*)(fileInputStream.mFile.mFile & ~1));
                    fileInputStream.mFile.mFile = 0;
                }
                data_003EF160 = size;
            }
            if ((fileInputStream.mFile.mFile & ~1) != 0) {
                nn::fs::closeFile((void*)(fileInputStream.mFile.mFile & ~1));
                fileInputStream.mFile.mFile = 0;
            }
        }
    }
    return size;
}

// The axis is a letter: 'x', 'y' or 'z'. The angle is in radians.
void cfl::makeRotationMatrix(sead::Matrix34f* out, s32 axis, f32 angle)
{
    f32 cosAngle = cosF(angle);
    f32 sinAngle = sinF(angle);
    if (axis != 0x78) {
        if (axis != 0x79) {
            if (axis == 0x7A) {
                out->m[0][0] = cosAngle;
                out->m[0][1] = -sinAngle;
                out->m[0][2] = 0.0f;
                out->m[0][3] = 0.0f;
                out->m[1][0] = sinAngle;
                out->m[1][1] = cosAngle;
                out->m[1][2] = 0.0f;
                out->m[1][3] = 0.0f;
                out->m[2][0] = 0.0f;
                out->m[2][1] = 0.0f;
                out->m[2][2] = 1.0f;
                goto L39;
            }
        } else {
            out->m[0][0] = cosAngle;
            out->m[0][1] = 0.0f;
            out->m[0][2] = sinAngle;
            out->m[0][3] = 0.0f;
            out->m[1][0] = 0.0f;
            out->m[1][1] = 1.0f;
            out->m[1][2] = 0.0f;
            out->m[1][3] = 0.0f;
            out->m[2][0] = -sinAngle;
            out->m[2][1] = 0.0f;
            out->m[2][2] = cosAngle;
            out->m[2][3] = 0.0f;
        }
        return;
    }
    out->m[0][0] = 1.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = cosAngle;
    out->m[1][2] = -sinAngle;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = sinAngle;
    out->m[2][2] = cosAngle;
L39:;
    out->m[2][3] = 0.0f;
}
