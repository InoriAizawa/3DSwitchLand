#include "Library/Nn/NngxTextureUnit.hpp"

#include "Library/Crt/MathF.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

s32 sqrtBits(s32 value)
{
    s32 resultCheck = 0x7F800000 - (bits(__builtin_sqrtf(flt(value))) & 0x7FFFFFFF);
    if ((s32)((u32)resultCheck >> 0x1F) != 0) {
        s32 inputCheck = 0x7F800000 - (value & 0x7FFFFFFF);
        if ((s32)((u32)inputCheck >> 0x1F) == 0) setErrno(1);
    }
    return bits(__builtin_sqrtf(flt(value)));
}

s32 nngx::updateTextureUnit2D(nngx::Texture2D* texture, s32 unit)
{
    s32* registers;
    s32 registerNum;
    s32 firstRegister;
    s32 unitRegister;
    s32 typeParam0;
    s32* registers0;
    s32* wrapSRegisters0;
    s32 wrapSParam0;
    s32* wrapTRegisters0;
    s32 wrapTParam0;
    s32 minLod;
    s32 v12;
    s32 minLod2;
    s32 v14;
    s32 lodBiasBits1;
    s32 wrapS1;
    s32 wrapT1;
    s32* wrapTRegisters1;
    s32 wrapTParam1;
    s32 magFilter2;
    s32 minFilter2;
    s32 minLod3;
    s32 v25;
    s32 minLod4;
    s32 v27;
    s32 wrapS2;
    s32 wrapT2;
    s32 lodBiasBits2;
    s32* wrapTRegisters2;
    s32 wrapTParam2;
    s32 magFilter3;
    s32 minFilter3;
    s32 minLod5;
    s32 v41;
    s32 minLod6;
    s32 v43;
    nngx::ContextState* state = sContextState;
    s32 unitState = (s32)((u8*)state + unit + 0x58);
    u8 isEnabled = field<u8>(unitState, 0xAC);
    s32 error = (s32)texture->mImage.mAddress == 0 ? 0x502 : 0;
    if (isEnabled == 0 || error != 0) {
        if (unit == 0) {
            unitRegister = state->mTextureUnitRegister & ~1;
        } else {
            if (unit != 1) {
                if (unit != 2) return 0x501;
                state->mTextureUnitRegister &= ~4;
                goto L1E;
            }
            unitRegister = state->mTextureUnitRegister & ~2;
        }
        state->mTextureUnitRegister = unitRegister;
    L1E:;
        s32 result = field<u8>(unitState, 0xAC);
        if (result != 0) result = error;
        return result;
    }
    s32 borderColor = toUInt(texture->mBorderColor[0] * 255.0f) | toUInt(texture->mBorderColor[1] * 255.0f) << 8 | toUInt(texture->mBorderColor[2] * 255.0f) << 16 | toUInt(texture->mBorderColor[3] * 255.0f) << 0x18;
    if (unit == 0) {
        state->mTexture0Param &= ~0x100000;
        state->mTexture0BorderColor = borderColor;
        s32 size0 = state->mTexture0Size & (s32)0xF800FFFF | 0x7FFFFFF & texture->mImage.mWidth << 16;
        state->mTexture0Size = size0;
        state->mTexture0Size = (u32)size0 >> 0xB << 0xB | texture->mImage.mHeight & 0x7FF;
        f32 lodBias = texture->mLodBias;
        if (lodBias != 0.0f && 0xFF != (s32)((u32)(bits(lodBias) << 1) >> 0x18)) {
            f32 fixedLodBias0 = (lodBias + 16.0f) * 256.0f;
            if (fixedLodBias0 < 0.0f) {
                fixedLodBias0 = 0.0f;
            } else if (fixedLodBias0 >= 8192.0f) {
                fixedLodBias0 = 8191.0f;
            }
            if (fixedLodBias0 < 4096.0f) {
                state->mTexture0Lod = toUInt(fixedLodBias0 + 4096.0f) & 0x1FFF | (u32)state->mTexture0Lod >> 0xD << 0xD;
            } else {
                state->mTexture0Lod = toUInt(fixedLodBias0 - 4096.0f) & 0x1FFF | (u32)state->mTexture0Lod >> 0xD << 0xD;
            }
        } else {
            state->mTexture0Lod = (u32)state->mTexture0Lod >> 0xD << 0xD;
        }
        state->mTexture0Format = state->mTexture0Format & ~0xF | texture->mImage.mHardwareFormat & 0xF;
        s32 format = texture->mImage.mFormat;
        if (format == 0x6040) {
            state->mTexture0Param = state->mTexture0Param & ~0x71000000 | 0x20100006;
            state->mTexture0Lod = (u32)(state->mTexture0Lod & ~0xF0F0000) >> 0xD << 0xD;
            state->mTexture0Param = state->mTexture0Param & ~0x7730 | 0x1100;
        } else {
            if (format > 0x6040) {
                if (format - 0x6040 == 16) {
                    state->mTexture0Param &= ~0x70000036;
                    state->mTexture0Lod = (u32)(state->mTexture0Lod & ~0xF0F0000) >> 0xD << 0xD;
                    state->mTexture0BorderColor = 0;
                    state->mTexture0Param &= ~0x7700;
                    goto L1D6;
                }
                if (format - 0x6040 != 0x6C0 && format - 0x6740 != 0x1A && format - 0x675A != 1) return 0x502;
            } else if ((u32)(format - 0x1906) > 4) {
                return 0x502;
            }
            if (state->mTextureSamplerTypes[0] != 0x6E00) {
                typeParam0 = state->mTexture0Param & ~0x70000000;
                registers0 = &state->mTextureUnitRegister;
            } else {
                registers0 = &state->mTextureUnitRegister;
                typeParam0 = state->mTexture0Param & ~0x70000000 | 0x30000000;
            }
            registers0[3] = typeParam0;
            s32 wrapS0 = texture->mWrapS - 0x2901;
            if (wrapS0 == 0) {
                wrapSRegisters0 = &state->mTextureUnitRegister;
                wrapSParam0 = state->mTexture0Param & ~0x7000 | 0x2000;
            } else if (wrapS0 - 0x5800 == 0x2C) {
                wrapSRegisters0 = &state->mTextureUnitRegister;
                wrapSParam0 = state->mTexture0Param & ~0x7000 | 0x1000;
            } else if (wrapS0 - 0x582C == 2) {
                wrapSParam0 = state->mTexture0Param & ~0x7000;
                wrapSRegisters0 = &state->mTextureUnitRegister;
            } else {
                if (wrapS0 - 0x5A2C != 0x43) goto LF3;
                wrapSRegisters0 = &state->mTextureUnitRegister;
                wrapSParam0 = state->mTexture0Param & ~0x7000 | 0x3000;
            }
            wrapSRegisters0[3] = wrapSParam0;
        LF3:;
            s32 wrapT0 = texture->mWrapT - 0x2901;
            if (wrapT0 == 0) {
                wrapTRegisters0 = &state->mTextureUnitRegister;
                wrapTParam0 = state->mTexture0Param & ~0x700 | 0x200;
            } else if (wrapT0 - 0x5800 == 0x2C) {
                wrapTRegisters0 = &state->mTextureUnitRegister;
                wrapTParam0 = state->mTexture0Param & ~0x700 | 0x100;
            } else if (wrapT0 - 0x582C == 2) {
                wrapTParam0 = state->mTexture0Param & ~0x700;
                wrapTRegisters0 = &state->mTextureUnitRegister;
            } else {
                if (wrapT0 - 0x5A2C != 0x43) goto L104;
                wrapTRegisters0 = &state->mTextureUnitRegister;
                wrapTParam0 = state->mTexture0Param & ~0x700 | 0x300;
            }
            wrapTRegisters0[3] = wrapTParam0;
        L104:;
            s32 magFilter = texture->mMagFilter;
            if (magFilter == 0x2600) {
                state->mTexture0Param &= ~2;
            } else if (magFilter - 0x2600 == 1) {
                state->mTexture0Param |= 2;
            }
            s32 minFilter = texture->mMinFilter;
            if (minFilter == 0x2701) {
                state->mTexture0Param |= 4;
                s32 v11 = state->mTexture0Lod & ~0xF0000 | 0xF0000 & texture->mImage.mLevelNum - 1 << 16;
                state->mTexture0Lod = v11;
                minLod = texture->mMinLod;
                v12 = v11 & ~0xF000000;
                if (minLod >= 0) goto L137;
            } else {
                if (minFilter > 0x2701) {
                    if (minFilter - 0x2701 == 1) {
                        state->mTexture0Param &= ~4;
                        s32 v13 = state->mTexture0Lod & ~0xF0000 | 0xF0000 & texture->mImage.mLevelNum - 1 << 16;
                        state->mTexture0Lod = v13;
                        minLod2 = texture->mMinLod;
                        v14 = v13 & ~0xF000000;
                        if (minLod2 >= 0) goto L18A;
                    } else {
                        if (minFilter - 0x2701 != 2) goto L19B;
                        state->mTexture0Param |= 4;
                        s32 v15 = state->mTexture0Lod & ~0xF0000 | 0xF0000 & texture->mImage.mLevelNum - 1 << 16;
                        state->mTexture0Lod = v15;
                        minLod2 = texture->mMinLod;
                        v14 = v15 & ~0xF000000;
                        if (minLod2 >= 0) goto L18A;
                    }
                    minLod2 = 0;
                L18A:;
                    state->mTexture0Lod = v14 | 0xF000000 & minLod2 << 0x18;
                    state->mTexture0Param |= 0x1000000;
                    goto L19B;
                }
                if (minFilter == 0x2600) {
                    state->mTexture0Param &= ~4;
                    state->mTexture0Lod &= ~0xF0F0000;
                    state->mTexture0Param &= ~0x1000000;
                    goto L19B;
                }
                if (minFilter - 0x2600 == 1) {
                    state->mTexture0Param |= 4;
                    state->mTexture0Lod &= ~0xF0F0000;
                    state->mTexture0Param &= ~0x1000000;
                    goto L19B;
                }
                if (minFilter - 0x2601 != 0xFF) goto L19B;
                state->mTexture0Param &= ~4;
                s32 v16 = state->mTexture0Lod & ~0xF0000 | 0xF0000 & texture->mImage.mLevelNum - 1 << 16;
                state->mTexture0Lod = v16;
                minLod = texture->mMinLod;
                v12 = v16 & ~0xF000000;
                if (minLod >= 0) goto L137;
            }
            minLod = 0;
        L137:;
            state->mTexture0Lod = v12 | 0xF000000 & minLod << 0x18;
            state->mTexture0Param &= ~0x1000000;
        L19B:;
            state->mTexture0Param = state->mTexture0Param & ~0x30 | (texture->mImage.mFormat - 0x6700 != 0x5A ? 0 : 2) << 4;
        }
    L1D6:;
        u32 address0 = nngx::getPhysicalAddress(texture->mImage.mAddress);
        state->mTexture0Addresses[0] = state->mTexture0Addresses[0] & (s32)0xC0000000 | address0 >> 3;
        state->mTextureUnitRegister |= 1;
        nngx::writeRegisters(0x81, 0xA, &state->mTexture0BorderColor);
        u32* sCommandPointer2 = sCommandPointer;
        if (sCommandPointer2 >= sCommandBufferEnd) return 0;
        *sCommandPointer2 = state->mTexture0Format;
        sCommandPointer2[1] = 0xF008E;
        sCommandPointer = &sCommandPointer2[2];
        return 0;
    }
    if (unit == 1) {
        f32 lodBias2 = texture->mLodBias;
        if (lodBias2 == 0.0f || 0xFF == (s32)((u32)(bits(lodBias2) << 1) >> 0x18)) {
            lodBiasBits1 = 0;
        } else {
            f32 fixedLodBias1 = (lodBias2 + 16.0f) * 256.0f;
            if (fixedLodBias1 < 0.0f) {
                fixedLodBias1 = 0.0f;
            } else if (fixedLodBias1 >= 8192.0f) {
                fixedLodBias1 = 8191.0f;
            }
            lodBiasBits1 = fixedLodBias1 >= 4096.0f ? toUInt(fixedLodBias1 - 4096.0f) : toUInt(fixedLodBias1 + 4096.0f);
        }
        state->mTexture1Lod = (u32)state->mTexture1Lod >> 0xD << 0xD | lodBiasBits1 & 0x1FFF;
        s32 param1 = state->mTexture1Param & ~0xC0;
        state->mTexture1Param = param1;
        s32 format2 = texture->mImage.mFormat;
        if (format2 != 0x190A) {
            if (format2 > 0x190A) {
                if (format2 - 0x600A == 0x46) {
                    state->mTexture1Param = param1 & ~6;
                    state->mTexture1Lod = (u32)(state->mTexture1Lod & ~0xF0F0000) >> 0xD << 0xD;
                    state->mTexture1BorderColor = 0;
                    state->mTexture1Param &= ~0x7700;
                    goto L2EF;
                }
                if (format2 - 0x6050 != 0x6B0 && format2 - 0x6750 != 0xA && format2 - 0x675A != 1) return 0x502;
            } else if (format2 - 0x1900 != 6 && format2 - 0x1906 != 1 && format2 - 0x1906 != 2 && format2 - 0x1906 != 3) {
                return 0x502;
            }
        }
        wrapS1 = texture->mWrapS - 0x2901;
        if (wrapS1 == 0) {
            state->mTexture1Param = param1 & ~0x7000 | 0x2000;
        } else if (wrapS1 - 0x5800 == 0x2C) {
            state->mTexture1Param = param1 & ~0x7000 | 0x1000;
        } else if (wrapS1 - 0x582C == 2) {
            state->mTexture1Param = param1 & ~0x7000;
        } else if (wrapS1 - 0x5A2C == 0x43) {
            state->mTexture1Param = param1 & ~0x7000 | 0x3000;
        }
        wrapT1 = texture->mWrapT - 0x2901;
        if (wrapT1 == 0) {
            wrapTRegisters1 = &state->mTextureUnitRegister;
            wrapTParam1 = state->mTexture1Param & ~0x700 | 0x200;
        } else if (wrapT1 - 0x5800 == 0x2C) {
            wrapTRegisters1 = &state->mTextureUnitRegister;
            wrapTParam1 = state->mTexture1Param & ~0x700 | 0x100;
        } else if (wrapT1 - 0x582C == 2) {
            wrapTParam1 = state->mTexture1Param & ~0x700;
            wrapTRegisters1 = &state->mTextureUnitRegister;
        } else {
            if (wrapT1 - 0x5A2C != 0x43) goto L24C;
            wrapTRegisters1 = &state->mTextureUnitRegister;
            wrapTParam1 = state->mTexture1Param & ~0x700 | 0x300;
        }
        wrapTRegisters1[19] = wrapTParam1;
    L24C:;
        magFilter2 = texture->mMagFilter;
        if (magFilter2 == 0x2600) {
            state->mTexture1Param &= ~2;
        } else if (magFilter2 - 0x2600 == 1) {
            state->mTexture1Param |= 2;
        }
        minFilter2 = texture->mMinFilter;
        if (minFilter2 == 0x2701) {
            state->mTexture1Param |= 4;
            s32 v24 = state->mTexture1Lod & ~0xF0000 | 0xF0000 & texture->mImage.mLevelNum - 1 << 16;
            state->mTexture1Lod = v24;
            minLod3 = texture->mMinLod;
            v25 = v24 & ~0xF000000;
            if (minLod3 >= 0) goto L271;
        } else {
            if (minFilter2 > 0x2701) {
                if (minFilter2 - 0x2701 == 1) {
                    state->mTexture1Param &= ~4;
                    s32 v26 = state->mTexture1Lod & ~0xF0000 | 0xF0000 & texture->mImage.mLevelNum - 1 << 16;
                    state->mTexture1Lod = v26;
                    minLod4 = texture->mMinLod;
                    v27 = v26 & ~0xF000000;
                    if (minLod4 >= 0) goto L2BE;
                } else {
                    if (minFilter2 - 0x2701 != 2) goto L2CF;
                    state->mTexture1Param |= 4;
                    s32 v28 = state->mTexture1Lod & ~0xF0000 | 0xF0000 & texture->mImage.mLevelNum - 1 << 16;
                    state->mTexture1Lod = v28;
                    minLod4 = texture->mMinLod;
                    v27 = v28 & ~0xF000000;
                    if (minLod4 >= 0) goto L2BE;
                }
                minLod4 = 0;
            L2BE:;
                state->mTexture1Lod = v27 | 0xF000000 & minLod4 << 0x18;
                state->mTexture1Param |= 0x1000000;
                goto L2CF;
            }
            if (minFilter2 == 0x2600) {
                state->mTexture1Param &= ~4;
                state->mTexture1Lod &= ~0xF0F0000;
                state->mTexture1Param &= ~0x1000000;
                goto L2CF;
            }
            if (minFilter2 - 0x2600 == 1) {
                state->mTexture1Param |= 4;
                state->mTexture1Lod &= ~0xF0F0000;
                state->mTexture1Param &= ~0x1000000;
                goto L2CF;
            }
            if (minFilter2 - 0x2601 != 0xFF) goto L2CF;
            state->mTexture1Param &= ~4;
            s32 v29 = state->mTexture1Lod & ~0xF0000 | 0xF0000 & texture->mImage.mLevelNum - 1 << 16;
            state->mTexture1Lod = v29;
            minLod3 = texture->mMinLod;
            v25 = v29 & ~0xF000000;
            if (minLod3 >= 0) goto L271;
        }
        minLod3 = 0;
    L271:;
        state->mTexture1Lod = v25 | 0xF000000 & minLod3 << 0x18;
        state->mTexture1Param &= ~0x1000000;
    L2CF:;
        state->mTexture1BorderColor = borderColor;
    L2EF:;
        state->mTexture1Param = state->mTexture1Param & ~0x30 | (texture->mImage.mFormat - 0x6700 != 0x5A ? 0 : 2) << 4;
        s32 size1 = state->mTexture1Size & (s32)0xF800FFFF | 0x7FFFFFF & texture->mImage.mWidth << 16;
        state->mTexture1Size = size1;
        state->mTexture1Size = texture->mImage.mHeight & 0x7FF | (u32)size1 >> 0xB << 0xB;
        u32 address1 = nngx::getPhysicalAddress(texture->mImage.mAddress);
        registers = &state->mTexture1BorderColor;
        state->mTexture1Address = state->mTexture1Address & (s32)0xC0000000 | address1 >> 3;
        state->mTextureUnitRegister |= 2;
        state->mTexture1Format = texture->mImage.mHardwareFormat & 0xF | state->mTexture1Format & ~0xF;
        registerNum = 6;
        firstRegister = 0x91;
    } else {
        if (unit != 2) return 0;
        f32 lodBias3 = texture->mLodBias;
        if (lodBias3 == 0.0f || 0xFF == (s32)((u32)(bits(lodBias3) << 1) >> 0x18)) {
            lodBiasBits2 = 0;
        } else {
            f32 fixedLodBias2 = (lodBias3 + 16.0f) * 256.0f;
            if (fixedLodBias2 < 0.0f) {
                fixedLodBias2 = 0.0f;
            } else if (fixedLodBias2 >= 8192.0f) {
                fixedLodBias2 = 8191.0f;
            }
            lodBiasBits2 = fixedLodBias2 >= 4096.0f ? toUInt(fixedLodBias2 - 4096.0f) : toUInt(fixedLodBias2 + 4096.0f);
        }
        state->mTexture2Lod = (u32)state->mTexture2Lod >> 0xD << 0xD | lodBiasBits2 & 0x1FFF;
        s32 param2 = state->mTexture2Param & ~0xC0;
        state->mTexture2Param = param2;
        s32 format3 = texture->mImage.mFormat;
        if (format3 != 0x190A) {
            if (format3 > 0x190A) {
                if (format3 - 0x600A == 0x46) {
                    state->mTexture2Param = param2 & ~6;
                    state->mTexture2Lod = (u32)(state->mTexture2Lod & ~0xF0F0000) >> 0xD << 0xD;
                    state->mTexture2BorderColor = 0;
                    state->mTexture2Param &= ~0x7700;
                    goto L3E6;
                }
                if (format3 - 0x6050 != 0x6B0 && format3 - 0x6750 != 0xA && format3 - 0x675A != 1) return 0x502;
            } else if (format3 - 0x1900 != 6 && format3 - 0x1906 != 1 && format3 - 0x1906 != 2 && format3 - 0x1906 != 3) {
                return 0x502;
            }
        }
        wrapS2 = texture->mWrapS - 0x2901;
        if (wrapS2 == 0) {
            state->mTexture2Param = param2 & ~0x7000 | 0x2000;
        } else if (wrapS2 - 0x5800 == 0x2C) {
            state->mTexture2Param = param2 & ~0x7000 | 0x1000;
        } else if (wrapS2 - 0x582C == 2) {
            state->mTexture2Param = param2 & ~0x7000;
        } else if (wrapS2 - 0x5A2C == 0x43) {
            state->mTexture2Param = param2 & ~0x7000 | 0x3000;
        }
        wrapT2 = texture->mWrapT - 0x2901;
        if (wrapT2 == 0) {
            wrapTRegisters2 = &state->mTextureUnitRegister;
            wrapTParam2 = state->mTexture2Param & ~0x700 | 0x200;
        } else if (wrapT2 - 0x5800 == 0x2C) {
            wrapTRegisters2 = &state->mTextureUnitRegister;
            wrapTParam2 = state->mTexture2Param & ~0x700 | 0x100;
        } else if (wrapT2 - 0x582C == 2) {
            wrapTParam2 = state->mTexture2Param & ~0x700;
            wrapTRegisters2 = &state->mTextureUnitRegister;
        } else {
            if (wrapT2 - 0x5A2C != 0x43) goto L343;
            wrapTRegisters2 = &state->mTextureUnitRegister;
            wrapTParam2 = state->mTexture2Param & ~0x700 | 0x300;
        }
        wrapTRegisters2[27] = wrapTParam2;
    L343:;
        magFilter3 = texture->mMagFilter;
        if (magFilter3 == 0x2600) {
            state->mTexture2Param &= ~2;
        } else if (magFilter3 - 0x2600 == 1) {
            state->mTexture2Param |= 2;
        }
        minFilter3 = texture->mMinFilter;
        if (minFilter3 == 0x2701) {
            state->mTexture2Param |= 4;
            s32 v40 = state->mTexture2Lod & ~0xF0000 | 0xF0000 & texture->mImage.mLevelNum - 1 << 16;
            state->mTexture2Lod = v40;
            minLod5 = texture->mMinLod;
            v41 = v40 & ~0xF000000;
            if (minLod5 >= 0) goto L368;
        } else {
            if (minFilter3 > 0x2701) {
                if (minFilter3 - 0x2701 == 1) {
                    state->mTexture2Param &= ~4;
                    s32 v42 = state->mTexture2Lod & ~0xF0000 | 0xF0000 & texture->mImage.mLevelNum - 1 << 16;
                    state->mTexture2Lod = v42;
                    minLod6 = texture->mMinLod;
                    v43 = v42 & ~0xF000000;
                    if (minLod6 >= 0) goto L3B5;
                } else {
                    if (minFilter3 - 0x2701 != 2) goto L3C6;
                    state->mTexture2Param |= 4;
                    s32 v44 = state->mTexture2Lod & ~0xF0000 | 0xF0000 & texture->mImage.mLevelNum - 1 << 16;
                    state->mTexture2Lod = v44;
                    minLod6 = texture->mMinLod;
                    v43 = v44 & ~0xF000000;
                    if (minLod6 >= 0) goto L3B5;
                }
                minLod6 = 0;
            L3B5:;
                state->mTexture2Lod = v43 | 0xF000000 & minLod6 << 0x18;
                state->mTexture2Param |= 0x1000000;
                goto L3C6;
            }
            if (minFilter3 == 0x2600) {
                state->mTexture2Param &= ~4;
                state->mTexture2Lod &= ~0xF0F0000;
                state->mTexture2Param &= ~0x1000000;
                goto L3C6;
            }
            if (minFilter3 - 0x2600 == 1) {
                state->mTexture2Param |= 4;
                state->mTexture2Lod &= ~0xF0F0000;
                state->mTexture2Param &= ~0x1000000;
                goto L3C6;
            }
            if (minFilter3 - 0x2601 != 0xFF) goto L3C6;
            state->mTexture2Param &= ~4;
            s32 v45 = state->mTexture2Lod & ~0xF0000 | 0xF0000 & texture->mImage.mLevelNum - 1 << 16;
            state->mTexture2Lod = v45;
            minLod5 = texture->mMinLod;
            v41 = v45 & ~0xF000000;
            if (minLod5 >= 0) goto L368;
        }
        minLod5 = 0;
    L368:;
        state->mTexture2Lod = v41 | 0xF000000 & minLod5 << 0x18;
        state->mTexture2Param &= ~0x1000000;
    L3C6:;
        state->mTexture2BorderColor = borderColor;
    L3E6:;
        state->mTexture2Param = state->mTexture2Param & ~0x30 | (texture->mImage.mFormat - 0x6700 != 0x5A ? 0 : 2) << 4;
        s32 size2 = state->mTexture2Size & (s32)0xF800FFFF | 0x7FFFFFF & texture->mImage.mWidth << 16;
        state->mTexture2Size = size2;
        state->mTexture2Size = texture->mImage.mHeight & 0x7FF | (u32)size2 >> 0xB << 0xB;
        u32 address2 = nngx::getPhysicalAddress(texture->mImage.mAddress);
        registers = &state->mTexture2BorderColor;
        state->mTexture2Address = state->mTexture2Address & (s32)0xC0000000 | address2 >> 3;
        state->mTextureUnitRegister |= 4;
        state->mTexture2Format = texture->mImage.mHardwareFormat & 0xF | state->mTexture2Format & ~0xF;
        registerNum = 6;
        firstRegister = 0x99;
    }
    nngx::writeRegisters(firstRegister, registerNum, registers);
    return 0;
}

// Asks the game's allocator for the memory that the flags of glBufferData chose: main memory, one of the two video memories, or both.
bool nngx::allocBufferStorage(nngx::Buffer* buffer)
{
    s32 videoArea;
    s32 videoMemory;
    s32 mainCopy;
    s32 memory;
    s32 mainMemory;
    s32 isSuccess = 1;
    nngx::BufferStorage* storage = buffer->mStorage;
    s32 memoryFlags = storage->mMemoryFlags;
    void* allocator = sNngxAllocator;
    if (memoryFlags != 0x2010000) {
        if (memoryFlags > 0x2010000) {
            if (memoryFlags + (s32)(s32)0xFDFF0000 == 0x10000 || memoryFlags + (s32)(s32)0xFDFF0000 == 0x20000) {
                s32 area = memoryFlags + (s32)(s32)0xFE000000 != 0x20000 ? 0x30000 : 0x20000;
                storage->mArea = area;
                if (!allocator) {
                    memory = 0;
                } else {
                    memory = ((s32 (*)(s32, s32, s32, s32))allocator)(area, 0x102, buffer->mId, storage->mSize);
                }
                if (memory == 0) isSuccess = 0;
                storage->mAddress = memory;
            }
        } else if (memoryFlags + (s32)(s32)0xFF000000 == 0x10000) {
            if (!allocator) {
                mainMemory = 0;
            } else {
                mainMemory = ((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x102, buffer->mId, storage->mSize);
            }
            storage->mMainMemoryBuffer = (u8*)mainMemory;
            if (mainMemory == 0) isSuccess = 0;
            storage->mAddress = mainMemory;
        } else {
            if (memoryFlags + (s32)(s32)0xFEFF0000 == 0x10000) {
                videoArea = 0x20000;
            } else {
                if (memoryFlags + (s32)(s32)0xFEFF0000 != 0x20000) return isSuccess;
                videoArea = 0x30000;
            }
            storage->mArea = videoArea;
            if (!allocator) {
                videoMemory = 0;
            } else {
                videoMemory = ((s32 (*)(s32, s32, s32, s32))allocator)(videoArea, 0x102, buffer->mId, storage->mSize);
            }
            storage->mAddress = videoMemory;
            void* mainAllocator = sNngxAllocator;
            if (!mainAllocator) {
                mainCopy = 0;
            } else {
                mainCopy = ((s32 (*)(s32, s32, s32, s32))mainAllocator)(0x10000, 0x102, buffer->mId, storage->mSize);
            }
            storage->mMainMemoryBuffer = (u8*)mainCopy;
            u32 address = storage->mAddress;
            if ((s32)address == 0 || mainCopy == 0) {
                isSuccess = 0;
                if ((s32)address != 0) {
                    void* deallocator = sNngxDeallocator;
                    if (deallocator) ((void (*)(s32, s32, s32, s32))deallocator)(storage->mArea, 0x102, buffer->mId, address);
                }
                u8* mainMemoryBuffer = storage->mMainMemoryBuffer;
                if (mainMemoryBuffer) {
                    void* mainDeallocator = sNngxDeallocator;
                    if (mainDeallocator) ((void (*)(s32, s32, s32, s32))mainDeallocator)(0x10000, 0x102, buffer->mId, (s32)mainMemoryBuffer);
                }
            }
        }
    }
    return isSuccess;
}

void glVertexAttrib4fv(s32 index, f32* values)
{
    nngx::ContextState* state = sContextState;
    s32 attributeBase = (s32)((u8*)state + index * 16);
    field<f32>(attributeBase, 0x298) = *values;
    s32 registerBase = (s32)((u8*)state + index * 12);
    field<f32>(attributeBase, 0x29C) = values[1];
    field<f32>(attributeBase, 0x2A0) = values[2];
    field<f32>(attributeBase, 0x2A4) = values[3];
    s32 xBits = bits(*values);
    s32 yBits = bits(values[1]);
    s32 xExponent = xBits & 0x7FFFFFFF;
    if (xExponent != 0) xExponent = (s32)((u32)(xBits << 1) >> 0x18) - 64;
    s32 xFloat24 = xExponent >= 0 ? (s32)((u32)(xBits << 9) >> 16 | xExponent << 16 | (u32)xBits >> 0x1F << 0x17) : (s32)((u32)xBits >> 0x1F << 0x17);
    s32 zBits = bits(values[2]);
    s32 yExponent = yBits & 0x7FFFFFFF;
    if (yExponent != 0) yExponent = (s32)((u32)(yBits << 1) >> 0x18) - 64;
    s32 yFloat24 = yExponent >= 0 ? (s32)((u32)(yBits << 9) >> 16 | yExponent << 16 | (u32)yBits >> 0x1F << 0x17) : (s32)((u32)yBits >> 0x1F << 0x17);
    s32 wBits = bits(values[3]);
    s32 zExponent = zBits & 0x7FFFFFFF;
    if (zExponent != 0) zExponent = (s32)((u32)(zBits << 1) >> 0x18) - 64;
    s32 zFloat24 = zExponent >= 0 ? (s32)((u32)(zBits << 9) >> 16 | zExponent << 16 | (u32)zBits >> 0x1F << 0x17) : (s32)((u32)zBits >> 0x1F << 0x17);
    s32 wExponent = wBits & 0x7FFFFFFF;
    if (wExponent != 0) wExponent = (s32)((u32)(wBits << 1) >> 0x18) - 64;
    field<s32>(registerBase, 0x358) = (u32)zFloat24 >> 16 | (wExponent < 0 ? (s32)((u32)wBits >> 0x1F << 0x17) : (s32)((u32)(wBits << 9) >> 16 | wExponent << 16 | (u32)wBits >> 0x1F << 0x17)) << 8;
    field<s32>(registerBase, 0x35C) = (u32)(yFloat24 << 8) >> 16 | zFloat24 << 16;
    field<s32>(registerBase, 0x360) = xFloat24 | yFloat24 << 0x18;
    state->mDirtyFlags |= 128;
}

// The thread's parameter is one word, a pointer.
void nn::snd::copyThreadParameter(void** parameter, void** copy)
{
    if (copy) *copy = *parameter;
}
