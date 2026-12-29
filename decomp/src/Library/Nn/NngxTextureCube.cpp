#include "Library/Nn/NngxTextureCube.hpp"

#include "Library/Crt/MathF.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

s32 nngx::updateTextureUnitCube(nngx::TextureCube* texture, s32 unit)
{
    s32 cubeParam;
    s32 wrapS;
    s32 wrapT;
    s32* p;
    s32 wrapParam;
    s32 magFilter;
    s32 minFilter;
    s32 filterParam;
    s32 clampedMinLod;
    s32 lod;
    s32 face;
    nngx::ContextState* sContextState2 = sContextState;
    s32 error = 0x502;
    if (unit == 0) {
        for (face = 1; face < 6; face++) {
            s32 faceTexture = (s32)((u8*)texture + face * 68);
            s32 faceAddress = field<s32>(faceTexture, 0x34);
            if (faceAddress == 0 || texture->mImages[0].mLevelNum != field<s32>(faceTexture, 0x68)) break;
            s32 faceSize = field<s32>(faceTexture, 0x54);
            if (texture->mImages[0].mSize != faceSize || texture->mImages[0].mWidth != field<s32>(faceTexture, 0x40) || texture->mImages[0].mHeight != field<s32>(faceTexture, 0x44) || texture->mImages[0].mFormat != field<s32>(faceTexture, 0x48)) break;
            u32 address = texture->mImages[0].mAddress;
            if ((faceAddress + faceSize - 1 & (s32)0xFE000000) != (s32)(address & (s32)0xFE000000) || address > (u32)faceAddress) break;
        }
        s32 faceError = face - 6;
        bool isTextureCubeEnabled = sContextState2->mIsTextureCubeEnabled[unit];
        if (face != 6) faceError = error;
        if (isTextureCubeEnabled && faceError == 0) {
            s32 borderColor = toUInt(texture->mBorderColor[0] * 255.0f) | toUInt(texture->mBorderColor[1] * 255.0f) << 8 | toUInt(texture->mBorderColor[2] * 255.0f) << 16 | toUInt(texture->mBorderColor[3] * 255.0f) << 0x18;
            s32 param = sContextState2->mTexture0Param & ~0x1100000;
            sContextState2->mTexture0Param = param;
            sContextState2->mTexture0BorderColor = borderColor;
            s32 sizeParam = sContextState2->mTexture0Size & (s32)0xF800FFFF | 0x7FFFFFF & texture->mImages[0].mWidth << 16;
            sContextState2->mTexture0Size = sizeParam;
            sContextState2->mTexture0Size = sizeParam & (-0x800) | texture->mImages[0].mHeight & 0x7FFFFFF >> 16;
            sContextState2->mTexture0Shadow &= (s32)0xFF000000;
            sContextState2->mTexture0Format = sContextState2->mTexture0Format & ~0xF | texture->mImages[0].mHardwareFormat & 0xF;
            s32 format = texture->mImages[0].mFormat;
            if (format != 0x190A) {
                if (format > 0x190A) {
                    if (format - 0x600A == 0x36) {
                        s32 v9 = (u32)(sContextState2->mTexture0Lod & ~0xF0F0000) >> 0xD << 0xD;
                        sContextState2->mTexture0Param = param & (s32)0x8FFF88CF | 0x40100006;
                        sContextState2->mTexture0Lod = v9;
                        goto L157;
                    }
                    if (format - 0x6740 != 0x1A && format - 0x675A != 1) return error;
                } else if (format - 0x1900 != 6 && format - 0x1906 != 1 && format - 0x1906 != 2 && format - 0x1906 != 3) {
                    return error;
                }
            }
            cubeParam = param & ~0x70000000 | 0x10000000;
            sContextState2->mTexture0Param = cubeParam;
            wrapS = texture->mWrapS - 0x2901;
            if (wrapS == 0) {
                sContextState2->mTexture0Param = cubeParam & ~0x7000 | 0x2000;
            } else if (wrapS - 0x5800 == 0x2C) {
                sContextState2->mTexture0Param = cubeParam & ~0x7000 | 0x1000;
            } else if (wrapS - 0x582C == 2) {
                sContextState2->mTexture0Param = cubeParam & ~0x7000;
            } else if (wrapS - 0x5A2C == 0x43) {
                sContextState2->mTexture0Param = cubeParam & ~0x7000 | 0x3000;
            }
            wrapT = texture->mWrapT - 0x2901;
            if (wrapT == 0) {
                p = &sContextState2->mTextureUnitRegister;
                wrapParam = sContextState2->mTexture0Param & ~0x700 | 0x200;
            } else if (wrapT - 0x5800 == 0x2C) {
                p = &sContextState2->mTextureUnitRegister;
                wrapParam = sContextState2->mTexture0Param & ~0x700 | 0x100;
            } else if (wrapT - 0x582C == 2) {
                wrapParam = sContextState2->mTexture0Param & ~0x700;
                p = &sContextState2->mTextureUnitRegister;
            } else {
                if (wrapT - 0x5A2C != 0x43) goto LA7;
                p = &sContextState2->mTextureUnitRegister;
                wrapParam = sContextState2->mTexture0Param & ~0x700 | 0x300;
            }
            p[3] = wrapParam;
        LA7:;
            magFilter = texture->mMagFilter;
            if (magFilter == 0x2600) {
                sContextState2->mTexture0Param &= ~2;
            } else if (magFilter - 0x2600 == 1) {
                sContextState2->mTexture0Param |= 2;
            }
            minFilter = texture->mMinFilter;
            if (minFilter == 0x2701) {
                s32 v14 = sContextState2->mTexture0Param | 4;
                sContextState2->mTexture0Param = v14;
                s32 v15 = sContextState2->mTexture0Lod & ~0xF0000 | 0xF0000 & texture->mImages[0].mLevelNum - 1 << 16;
                sContextState2->mTexture0Lod = v15;
                s32 minLod = texture->mMinLod;
                if (minLod < 0) minLod = 0;
                sContextState2->mTexture0Param = v14 & ~0x1000000;
                sContextState2->mTexture0Lod = v15 & ~0xF000000 | 0xF000000 & minLod << 0x18;
            } else if (minFilter > 0x2701) {
                if (minFilter - 0x2701 == 1) {
                    filterParam = sContextState2->mTexture0Param & ~4;
                    sContextState2->mTexture0Param = filterParam;
                    s32 v17 = sContextState2->mTexture0Lod & ~0xF0000 | 0xF0000 & texture->mImages[0].mLevelNum - 1 << 16;
                    lod = v17 & ~0xF000000;
                    sContextState2->mTexture0Lod = v17;
                    clampedMinLod = texture->mMinLod;
                    if (clampedMinLod >= 0) goto L11C;
                } else {
                    if (minFilter - 0x2701 != 2) goto L13B;
                    filterParam = sContextState2->mTexture0Param | 4;
                    sContextState2->mTexture0Param = filterParam;
                    s32 v19 = sContextState2->mTexture0Lod & ~0xF0000 | 0xF0000 & texture->mImages[0].mLevelNum - 1 << 16;
                    lod = v19 & ~0xF000000;
                    sContextState2->mTexture0Lod = v19;
                    clampedMinLod = texture->mMinLod;
                    if (clampedMinLod >= 0) goto L11C;
                }
                clampedMinLod = 0;
            L11C:;
                sContextState2->mTexture0Param = filterParam | 0x1000000;
                sContextState2->mTexture0Lod = lod | 0xF000000 & clampedMinLod << 0x18;
            } else if (minFilter == 0x2600) {
                s32 v20 = sContextState2->mTexture0Lod & ~0xF0F0000;
                sContextState2->mTexture0Param &= ~0x1000004;
                sContextState2->mTexture0Lod = v20;
            } else if (minFilter - 0x2600 == 1) {
                s32 v21 = sContextState2->mTexture0Lod & ~0xF0F0000;
                sContextState2->mTexture0Param = sContextState2->mTexture0Param & ~0x1000000 | 4;
                sContextState2->mTexture0Lod = v21;
            } else if (minFilter - 0x2601 == 0xFF) {
                s32 v22 = sContextState2->mTexture0Param & ~4;
                sContextState2->mTexture0Param = v22;
                s32 v23 = sContextState2->mTexture0Lod & ~0xF0000 | 0xF0000 & texture->mImages[0].mLevelNum - 1 << 16;
                sContextState2->mTexture0Lod = v23;
                s32 minLod3 = texture->mMinLod;
                if (minLod3 < 0) minLod3 = 0;
                sContextState2->mTexture0Param = v22 & ~0x1000000;
                sContextState2->mTexture0Lod = v23 & ~0xF000000 | 0xF000000 & minLod3 << 0x18;
            }
        L13B:;
            sContextState2->mTexture0Lod = (u32)sContextState2->mTexture0Lod >> 0xD << 0xD;
            sContextState2->mTexture0Param = sContextState2->mTexture0Param & ~0x30 | (texture->mImages[0].mFormat - 0x6700 != 0x5A ? 0 : 2) << 4;
        L157:;
            u32 address0 = nngx::getPhysicalAddress(texture->mImages[0].mAddress);
            sContextState2->mTexture0Addresses[0] = sContextState2->mTexture0Addresses[0] & (s32)0xC0000000 | address0 >> 3;
            u32 address1 = nngx::getPhysicalAddress(texture->mImages[1].mAddress);
            sContextState2->mTexture0Addresses[1] = sContextState2->mTexture0Addresses[1] & (s32)0xFFC00000 | (s32)0xE03FFFFF & address1 >> 3;
            u32 address2 = nngx::getPhysicalAddress(texture->mImages[2].mAddress);
            sContextState2->mTexture0Addresses[2] = sContextState2->mTexture0Addresses[2] & (s32)0xFFC00000 | (s32)0xE03FFFFF & address2 >> 3;
            u32 address3 = nngx::getPhysicalAddress(texture->mImages[3].mAddress);
            sContextState2->mTexture0Addresses[3] = sContextState2->mTexture0Addresses[3] & (s32)0xFFC00000 | (s32)0xE03FFFFF & address3 >> 3;
            u32 address4 = nngx::getPhysicalAddress(texture->mImages[4].mAddress);
            sContextState2->mTexture0Addresses[4] = sContextState2->mTexture0Addresses[4] & (s32)0xFFC00000 | (s32)0xE03FFFFF & address4 >> 3;
            u32 address5 = nngx::getPhysicalAddress(texture->mImages[5].mAddress);
            sContextState2->mTexture0Addresses[5] = sContextState2->mTexture0Addresses[5] & (s32)0xFFC00000 | (s32)0xE03FFFFF & address5 >> 3;
            sContextState2->mTextureUnitRegister |= 1;
            nngx::writeRegisters(0x81, 0xA, &sContextState2->mTexture0BorderColor);
            u32* sCommandPointer2 = sCommandPointer;
            if (sCommandPointer2 < sCommandBufferEnd) {
                *sCommandPointer2 = sContextState2->mTexture0Format;
                sCommandPointer2[1] = 0xF008E;
                sCommandPointer = &sCommandPointer2[2];
            }
            return 0;
        }
        if (unit != 0) return 0x501;
        sContextState2->mTextureUnitRegister &= ~1;
        error = faceError;
    }
    return error;
}

s32 nngx::convertToFloat24(f32 value)
{
    s32 shortMantissa;
    s32 result = bits(value) & (s32)0x80000000;
    if (result != 0) result = 0x800000;
    s32 biasedExponent = (u32)(bits(value) << 1) >> 0x18;
    s32 exponent = bits(value) & 0x7FFFFFFF;
    s32 mantissa = bits(value) & 0x7FFFFF;
    if (exponent == 0) {
        shortMantissa = (u32)mantissa >> 7;
    } else {
        exponent = biasedExponent - 64;
        shortMantissa = (u32)mantissa >> 7;
        if (biasedExponent - 64 < 0) return result;
        if (exponent > 0x7F) {
            result = 0x7F0000;
            return result;
        }
    }
    result = result | shortMantissa | (exponent & 0x7F) << 16;
    return result;
}
