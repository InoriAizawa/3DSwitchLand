#include "Library/Nw/Matrix44f.hpp"
#include "Library/Sead/Projection.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::Projection::updateDeviceMatrix(sead::Matrix44f* out, const sead::Matrix44f& matrix, s32 posture)
{
    out->copy(matrix);
    switch (posture) {
    case 1:
        out->m[0] = -out->m[0];
        out->m[1] = -out->m[1];
        out->m[2] = -out->m[2];
        out->m[3] = -out->m[3];
        out->swapXYRows();
        goto L51;
    case 2:
        out->m[4] = -out->m[4];
        out->m[5] = -out->m[5];
        out->m[6] = -out->m[6];
        out->m[7] = -out->m[7];
        out->swapXYRows();
        goto L51;
    case 3:
        out->m[0] = -out->m[0];
        out->m[1] = -out->m[1];
        out->m[2] = -out->m[2];
        out->m[3] = -out->m[3];
        break;
    case 4:
        out->m[0] = -out->m[0];
        out->m[1] = -out->m[1];
        out->m[2] = -out->m[2];
        out->m[3] = -out->m[3];
        goto L51;
    case 5:
        break;
    case 0: default:
        goto L51;
    }
    out->m[4] = -out->m[4];
    out->m[5] = -out->m[5];
    out->m[6] = -out->m[6];
    out->m[7] = -out->m[7];
L51:;
    out->m[8] *= mDeviceZScale;
    out->m[9] *= mDeviceZScale;
    out->m[10] = (out->m[10] + out->m[14] * mDeviceZOffset) * mDeviceZScale;
    out->m[11] = out->m[11] * mDeviceZScale + out->m[15] * mDeviceZOffset;
}
