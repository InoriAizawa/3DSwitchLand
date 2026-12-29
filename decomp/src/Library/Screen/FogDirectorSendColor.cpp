#include "Library/Screen/FogDirectorSendColor.hpp"

#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Fog/FogDirector.hpp"
#include "Library/Nw/Fog.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::FogDirector::sendColor()
{
    nw::gfx::Fog* fog = mFog;
    if (!fog) return;
    if (mIsSuspended) return;
    if (mIsInvalid) return;
    nw::gfx::ResTransformNode* resource = fog->mResource;
    f32 red = mCurrentParam.mColor.r;
    f32 green = mCurrentParam.mColor.g;
    f32 blue = mCurrentParam.mColor.b;
    f32 alpha = mCurrentParam.mColor.a;
    f32 x = 0.0f;
    if (red > 1.0f) {
        red = 1.0f;
    } else if (red < x) {
        red = x;
    }
    f32 x2 = green;
    s32 redByte = (u8)toUInt(0.5f + red * 255.0f);
    if (x2 > 1.0f) {
        x2 = 1.0f;
    } else if (x2 < x) {
        x2 = x;
    }
    f32 x3 = blue;
    s32 greenByte = (u8)toUInt(0.5f + x2 * 255.0f);
    if (x3 > 1.0f) {
        x3 = 1.0f;
    } else if (x3 < x) {
        x3 = x;
    }
    s32 blueByte = (u8)toUInt(0.5f + x3 * 255.0f);
    if (alpha > 1.0f) {
        x = 1.0f;
    } else if (!(alpha < x)) {
        x = alpha;
    }
    s32 alphaByte = toUInt(0.5f + x * 255.0f);
    s32 zFlip = resource->mFlags & 2;
    if (zFlip != 0) zFlip = 0x10000;
    u32* sCommandPointer2 = sCommandPointer;
    *sCommandPointer2 = zFlip;
    sCommandPointer2[3] = 0xF00E1;
    sCommandPointer2[1] = 0x400E0;
    sCommandPointer2[2] = (((greenByte << 8 & 0xFF00 | ((u8)redByte | 0 & ~0xFF) & ~0xFF00) & ~0xFF0000 | blueByte << 16 & 0xFF0000) & 0xFFFFFF | alphaByte << 0x18) & 0xFFFFFF;
    sCommandPointer = &sCommandPointer2[4];
}
