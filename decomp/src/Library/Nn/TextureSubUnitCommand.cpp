#include "Library/Nn/TextureSubUnit.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

u32* nn::gr::TextureSubUnit::makeUnit2Command(u32* command, bool addsDummy)
{
    u32* p2;
    if (addsDummy) command = mTexture->makeEnableCommand(command, true);
    *command = field<s32>(this, 0x16) & 0xFFFFFF | mUnit.mBorderAlpha << 0x18;
    command[1] = 0xF0099;
    command[2] = ror(field<s32>(this, 0x4), 16);
    command[3] = 0xF009A;
    u32* p = &command[3];
    u8 minFilter = mUnit.mMinFilter;
    u8 format = mUnit.mFormat;
    u8 wrapS = mUnit.mWrapS;
    s32 v2 = (minFilter == 3 || minFilter == 4 || minFilter == 5 ? 1 : 0) << 2 | mUnit.mMagFilter << 1 | (format != 0xC ? 0 : 2) << 4;
    u8 wrapT = mUnit.mWrapT;
    s32 v3 = minFilter;
    s32 v4 = 2;
    if (v3 != v4) {
        v3 = minFilter;
        v4 = 5;
    }
    p[1] = v2 | wrapT << 8 | wrapS << 0xC | (v3 == v4 ? 1 : 0) << 0x18 | mIsEnabled << 0x1C;
    p[2] = 0xF009B;
    u8 minFilter2 = mUnit.mMinFilter;
    s32 v5 = 0;
    if (minFilter2 == 3 || minFilter2 == 0) {
        p[3] = v5;
        p[4] = 0xF009C;
        p2 = &p[5];
    } else {
        f32 lodBias = mUnit.mLodBias;
        if (lodBias != 0.0f && 0xFF != (s32)((u32)(bits(lodBias) << 1) >> 0x18)) {
            f32 x = (lodBias + 16.0f) * 256.0f;
            if (x < 0.0f) {
                x = 0.0f;
            } else if (x >= 8192.0f) {
                x = 8191.0f;
            }
            v5 = x >= 4096.0f ? toUInt(x - 4096.0f) : toUInt(x + 4096.0f);
        }
        p[3] = v5 | mUnit.mMaxLevel << 16 | mUnit.mMinLevel << 0x18;
        p[4] = 0xF009C;
        p2 = &p[5];
    }
    *p2 = mUnit.mAddress >> 3;
    p2[1] = 0xF009D;
    p2[2] = mUnit.mFormat;
    p2[3] = 0xF009E;
    return &p2[4];
}
