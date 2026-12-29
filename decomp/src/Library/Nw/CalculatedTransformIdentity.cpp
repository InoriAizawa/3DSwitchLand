#include "Library/Nw/CalculatedTransformIdentity.hpp"

#include "Library/Layout/CameraAxes.hpp"
#include "Library/Nn/JpegExif.hpp"
#include "Library/Nn/JpegWriteMcu.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::gfx::CalculatedTransform* nw::gfx::CalculatedTransform::getIdentity()
{
    if ((sIdentityTransformGuard & 1) == 0 && __cxa_guard_acquire(&sIdentityTransformGuard)) {
        if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
            sIdentityMtx34.m[0][0] = 1.0f;
            sIdentityMtx34.m[0][1] = 0.0f;
            sIdentityMtx34.m[0][2] = 0.0f;
            sIdentityMtx34.m[0][3] = 0.0f;
            sIdentityMtx34.m[1][0] = 0.0f;
            sIdentityMtx34.m[1][1] = 1.0f;
            sIdentityMtx34.m[1][2] = 0.0f;
            sIdentityMtx34.m[1][3] = 0.0f;
            sIdentityMtx34.m[2][0] = 0.0f;
            sIdentityMtx34.m[2][1] = 0.0f;
            sIdentityMtx34.m[2][2] = 1.0f;
            sIdentityMtx34.m[2][3] = 0.0f;
        }
        nn::math::MTX34Copy(&sIdentityTransform.mMtx, &sIdentityMtx34);
        sIdentityTransform.mScale.x = 1.0f;
        sIdentityTransform.mScale.y = 1.0f;
        sIdentityTransform.mScale.z = 1.0f;
        sIdentityTransform.mFlags = 0x7E1;
    }
    return &sIdentityTransform;
}

bool nn::jpeg::JpegDecoder::getUserData(nn::jpeg::TagData* tagData, nn::jpeg::JpegDecoder* decoder, s32 index)
{
    if ((u32)index < 4 && decoder->mHasExif) {
        s32 v = index + (index + 0xB) * 2 + 0xB;
        s32 userDataEntry = (s32)((u8*)decoder + v * 4 + 0x2004);
        if (field<u8>(userDataEntry, 0xB) != 0) {
            tagData->mData = (void*)field<s32>(userDataEntry, 0x4);
            s32 userDataSize = field<s32>(decoder, v * 4 + 0x2004);
            tagData->mSize = userDataSize;
            if (userDataSize != 0) return true;
        }
    }
    return false;
}
