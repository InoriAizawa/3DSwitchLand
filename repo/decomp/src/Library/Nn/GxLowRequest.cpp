#include "Library/Nn/GxLowRequest.hpp"

#include "Library/Crt/StringCompare.hpp"
#include "Library/Nn/ExceptionGlobals.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/RenderState.hpp"
#include "Library/Resource/ByamlHashIter.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003E0D28[];
extern u8 data_003E0D30[];
extern u8 data_003E0E38[];
extern u8 data_003E0E40[];

bool al::ByamlHashIter::getDataByKey(al::ByamlData* data, s32 key)
{
    s32 middle;
    u32* data2 = mData;
    if (data2) {
        s32 upper = *data2 >> 8;
        if (upper > 0) {
            s32 lower = 0;
            for (;;) {
                middle = (s32)(lower + upper + ((u32)(lower + upper) >> 0x1F)) >> 1;
                s32 difference = key - (data2[middle * 2 + 1] & 0xFFFFFF);
                if (difference > 0) {
                    lower = middle + 1;
                } else {
                    if (difference >= 0) break;
                    upper = middle;
                    if (difference == 0) break;
                }
                if (upper <= lower) return false;
            }
            u32* pair = &data2[middle * 2 + 1];
            if (&data2[middle * 2 + 1]) {
                data->mType = *pair >> 0x18;
                data->mValue = pair[1];
                return true;
            }
        }
    }
    return false;
}

bool al::ByamlHashIter::getDataByIndex(al::ByamlData* data, s32 index)
{
    u32* data2 = mData;
    if (!data2 || (s32)(*data2 >> 8) <= 0) return false;
    data->mType = data2[index * 2 + 1] >> 0x18;
    data->mValue = data2[index * 2 + 2];
    return true;
}

bool al::ByamlArrayIter::getDataByIndex(al::ByamlData* data, s32 index)
{
    if (index >= 0) {
        u32* header = mData;
        if (index < (s32)(*header >> 8)) {
            data->mType = field<u8>(header, index + 0x4);
            u32* data3 = mData;
            data->mValue = field<s32>(data3, ((s32)(*data3 >> 8) + 3 & ~3) + index * 4 + 0x4);
            return true;
        }
    }
    return false;
}

u32* nn::gr::WBuffer::makeCommand(u32* command, bool updatesAccess)
{
    u32* p;
    f32 depthMax;
    f32 offset = 0.0f;
    if (mWScale != offset) {
        *command = 0;
        command[1] = 0xF006D;
        s32 scaleBits = bits(-mWScale);
        s32 v2 = scaleBits & 0x7FFFFFFF;
        if (v2 != 0) v2 = (s32)((u32)(scaleBits << 1) >> 0x18) - 64;
        command[2] = v2 < 0 ? (s32)((u32)scaleBits >> 0x1F << 0x17) : (s32)((u32)(scaleBits << 9) >> 16 | v2 << 16 | (u32)scaleBits >> 0x1F << 0x17);
        command[3] = 0xF004D;
        if (mIsPolygonOffsetEnabled) {
            u8 depthBits = mDepthBits;
            f32 polygonOffsetUnits = mPolygonOffsetUnits;
            if (depthBits == 0x18) {
                polygonOffsetUnits *= 128.0f;
                depthMax = 16777215.0f;
            } else {
                depthMax = (f32)(lsl(1, depthBits) - 1);
            }
            offset = polygonOffsetUnits / depthMax;
        }
        command[4] = toUInt(offset);
        command[5] = 0xF004E;
        p = &command[5];
    } else {
        *command = 1;
        command[1] = 0xF006D;
        s32 rangeBits = bits(mDepthRangeNear - mDepthRangeFar);
        s32 v4 = rangeBits & 0x7FFFFFFF;
        if (v4 != 0) v4 = (s32)((u32)(rangeBits << 1) >> 0x18) - 64;
        command[2] = v4 < 0 ? (s32)((u32)rangeBits >> 0x1F << 0x17) : (s32)((u32)(rangeBits << 9) >> 16 | v4 << 16 | (u32)rangeBits >> 0x1F << 0x17);
        command[3] = 0xF004D;
        f32 depthRangeNear = mDepthRangeNear;
        if (mIsPolygonOffsetEnabled) depthRangeNear = depthRangeNear - (depthRangeNear - mDepthRangeFar) * mPolygonOffsetUnits / (f32)(lsl(1, mDepthBits) - 1);
        s32 nearBits = bits(depthRangeNear);
        s32 v6 = nearBits & 0x7FFFFFFF;
        if (v6 != 0) v6 = (s32)((u32)(nearBits << 1) >> 0x18) - 64;
        command[4] = v6 < 0 ? (s32)((u32)nearBits >> 0x1F << 0x17) : (s32)((u32)(nearBits << 9) >> 16 | v6 << 16 | (u32)nearBits >> 0x1F << 0x17);
        p = &command[5];
        command[5] = 0xF004E;
    }
    u32* p2 = &p[1];
    if (!updatesAccess) return p2;
    return mRenderState->mFrameBufferAccess.makeCommand(p2, true);
}

u32* nn::gr::ShadowMap::makeCommand(u32* command, bool updatesAccess, bool addsDummy)
{
    if (mIsEnabled) {
        *command = 0xE40103;
        command[1] = 0x10100;
        u32* p = &command[2];
        s32 fixedBias = 0;
        if (addsDummy) {
            *p = fixedBias;
            p[1] = 0x200080;
            p[2] = fixedBias;
            p[3] = fixedBias;
            p = &p[4];
        }
        f32 depthBias = mDepthBias;
        if (!(depthBias <= 0.0f) && 0xFF != (s32)((u32)(bits(depthBias) << 1) >> 0x18)) {
            f32 biasValue = depthBias * 16777216.0f;
            fixedBias = biasValue < 16777216.0f ? toUInt(biasValue) : 0xFFFFFF;
        }
        bool isPerspective = mIsPerspective;
        s32 isOrthographic = 1 - isPerspective;
        s32 v3 = fixedBias & 0xFFFFFE;
        if (1 < isPerspective) isOrthographic = 0;
        *p = isOrthographic | v3 << 1;
        p[1] = 0xF008B;
        f32 penumbraScale = mPenumbraScale;
        u32* p2 = &p[2];
        s32 penumbraBits = bits(penumbraScale + mPenumbraBias);
        s32 v5 = penumbraBits & 0x7FFFFFFF;
        if (v5 != 0) v5 = (s32)((u32)(penumbraBits << 1) >> 0x18) - 0x70;
        s32 v6 = v5 < 0 ? (s32)((u32)penumbraBits >> 0x1F << 0xF) : (u16)((u32)(penumbraBits & ~0x1F800000) >> 0xD | v5 << 0xA | (u32)penumbraBits >> 0x1F << 0xF);
        s32 v7 = bits(-penumbraScale) & 0x7FFFFFFF;
        if (v7 != 0) v7 = (s32)((u32)(bits(-penumbraScale) << 1) >> 0x18) - 0x70;
        *p2 = v6 | (v7 < 0 ? (s32)((u32)bits(-penumbraScale) >> 0x1F << 0xF) : (u16)((u32)(bits(-penumbraScale) & ~0x1F800000) >> 0xD | v7 << 0xA | (u32)bits(-penumbraScale) >> 0x1F << 0xF)) << 16;
        p2[1] = 0xF0130;
        command = &p2[2];
    }
    if (!updatesAccess) return command;
    return mRenderState->mFrameBufferAccess.makeCommand(command, true);
}

// Where the thread keeps the pointer to its C++ exception globals.
ExceptionGlobals** getExceptionGlobalsAddress()
{
    return (ExceptionGlobals**)(tls() + 0x5C);
}

void nn::gxlow::requestDma(u32 destination, u32 source, u32 size, bool isCacheFlushed)
{
    nn::gxlow::CTR::requestDma(destination, source, size, isCacheFlushed, true);
}

void nn::gxlow::requestDisplayTransfer(u32 source, s32 sourceWidth, s32 sourceHeight, u32 destination, s32 destinationWidth, s32 destinationHeight, u32 flags)
{
    nn::gxlow::CTR::requestDisplayTransfer(source, sourceWidth, sourceHeight, destination, destinationWidth, destinationHeight, flags);
}

void nn::gxlow::requestMemoryFill(u32 start0, u32 end0, u32 value0, u32 control0, u32 start1, u32 end1, u32 value1, u32 control1)
{
    nn::gxlow::CTR::requestMemoryFill(start0, end0, value0, control0, start1, end1, value1, control1);
}

void nn::gxlow::requestTextureCopy(u32 source, u32 destination, u32 size, s32 sourceWidth, s32 sourceGap, s32 destinationWidth, s32 destinationGap, u32 flags)
{
    nn::gxlow::CTR::requestTextureCopy(source, destination, size, sourceWidth, sourceGap, destinationWidth, destinationGap, flags);
}

s32 _get_lc_ctype(s32 unused, const char* locale)
{
    if (locale && *locale != 0 && strcmp((const char*)data_003E0D28, locale) != 0) return 0;
    return (s32)data_003E0D30;
}

s32 _get_lc_numeric(s32 unused, const char* locale)
{
    if (locale && *locale != 0 && strcmp((const char*)data_003E0E38, locale) != 0) return 0;
    return (s32)data_003E0E40;
}
