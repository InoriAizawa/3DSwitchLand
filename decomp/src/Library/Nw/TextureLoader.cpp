#include "Library/Nw/TextureLoader.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nw/BinaryFileFormat.hpp"
#include "Library/Nw/GlTexture.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/TextureFormatInfo.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern nw::lyt::TextureFormatInfo sTextureFormatInfos[14];
extern bool sIsUseTextureObject;

void nw::lyt::loadTexture(nw::lyt::TextureInfo* out, void* data, u32 size, s32 loadFlag)
{
    void* work2;
    s32 work[8];
    s32 flags = loadFlag;
    nw::lyt::parseTextureImage((nw::lyt::TextureImageResource*)&work[5], data, size);
    if (work[5] != 0) {
        s32 imageInfo = work[6];
        u8 format = field<u8>(work[6], 0xC);
        work[4] = work[5];
        u16 width = field<u16>(imageInfo, 0x8);
        work[3] = field<s32>(work[7], 0x0);
        nw::lyt::TextureFormatInfo* textureFormatInfo = &sTextureFormatInfos[format];
        s32 minSize = field<s32>(textureFormatInfo, 0xC);
        s32 bufferWidth = (u16)minSize;
        for (;;) {
            s32 v8 = bufferWidth;
            s32 v9 = 0;
            if (v8 != v9) {
                v8 = bufferWidth;
                v9 = width;
            }
            if ((u32)v8 >= (u32)v9) break;
            bufferWidth = 0xFFFF & bufferWidth << 1;
        }
        s32 imageInfo2 = work[6];
        s32 bufferHeight = (u16)minSize;
        u16 height = field<u16>(imageInfo2, 0xA);
        for (;;) {
            s32 v12 = bufferHeight;
            s32 v13 = 0;
            if (v12 != v13) {
                v12 = bufferHeight;
                v13 = height;
            }
            if ((u32)v12 >= (u32)v13) break;
            bufferHeight = 0xFFFF & bufferHeight << 1;
        }
        s32 v14 = flags;
        if (v14 == 0) {
            s32 location = field<u8>(imageInfo2, 0xD) & 3;
            if (location == 0) {
                flags = 0x2010000;
            } else if (location == 1) {
                flags = 0x2020000;
            } else {
                if (location != 2) goto L4F;
                flags = 0x2030000;
            }
        }
        work[2] = 0;
        work[1] = 0;
        if (!sIsUseTextureObject) {
            s32 area = (u32)flags >> 16 << 16;
            if (area + (s32)(s32)0xFE000000 == 0x10000) {
                flushDataCache((void*)work[4], work[3]);
                work[1] = nngxGetPhysicalAddr((void*)work[4]);
            } else if (area + (s32)(s32)0xFDFF0000 == 0x10000 || area + (s32)(s32)0xFDFF0000 == 0x20000) {
                work2 = NULL;
                nngxGetAllocator(&work2, NULL);
                s32 allocatorFunc = (s32)work2;
                if (allocatorFunc == 0) {
                    out->mTexture = 0;
                    out->mAddress = NULL;
                    out->mWidth = 0;
                    out->mHeight = 0;
                    out->mBufferWidth = 0;
                    out->mBufferHeight = 0;
                    return;
                }
                void* vramAddress = (void*)((s32 (*)(s32, s32, s32, s32))allocatorFunc)(area & 0x30000, 0x101, work[2], work[3]);
                if (vramAddress) {
                    nngxAddVramDmaCommand((void*)work[4], vramAddress, work[3]);
                    work[1] = nngxGetPhysicalAddr(vramAddress);
                    work[2] = (s32)vramAddress | (u32)(area & 0x30000) >> 16;
                }
            }
        } else {
            glGenTextures(1, &work[2]);
            glBindTexture(0xDE1, work[2]);
            void* imageData = (void*)work[4];
            if (!textureFormatInfo->mIsCompressed) {
                s32 glFormat = textureFormatInfo->mGlFormat;
                glTexImage2D(flags | 0xDE1, 0, glFormat, bufferWidth, bufferHeight, 0, glFormat, textureFormatInfo->mGlType, imageData);
            } else {
                glCompressedTexImage2D(flags | 0xDE1, 0, textureFormatInfo->mGlFormat, bufferWidth, bufferHeight, 0, work[3], imageData);
            }
            glTexParameterf(0xDE1, 0x8501, 0.0f);
            glTexParameteri(0xDE1, 0x813A, -0x3E8);
            work[0] = 0;
            glGetTexParameteriv(0xDE1, 0x6790, (s32*)work);
            work[1] = nngxGetPhysicalAddr((void*)work[0]);
        }
        s32 texture = work[2];
        out->mHeight = 0;
        out->mBufferWidth = 0;
        out->mBufferHeight = 0;
        out->mTexture = texture;
        s32 packedSize = (u16)((s32)out >> 16 << 16 | width) | height << 16;
        out->mAddress = (void*)work[1];
        out->mWidth = packedSize;
        s32 packedBufferSize = (u16)((s32)out >> 16 << 16 | bufferWidth) | bufferHeight << 16;
        out->mHeight = (u32)packedSize >> 16;
        out->mBufferWidth = packedBufferSize;
        out->mBufferHeight = (u32)packedBufferSize >> 16;
        out->mFormat = format;
        return;
    }
L4F:;
    out->mTexture = 0;
    out->mAddress = NULL;
    out->mWidth = 0;
    out->mHeight = 0;
    out->mBufferWidth = 0;
    out->mBufferHeight = 0;
}

// Finds the blocks of a layout texture (CLIM), whose header stands at the end of the file.
bool nw::lyt::parseTextureImage(nw::lyt::TextureImageResource* out, void* data, u32 size)
{
    u16 blockNum;
    if (data && ((s32)data & 0x7F) == 0 && (s32)(size & 3) == 0 && size > 0x28) {
        s32 imageSize = field<s32>(data, size - 0x4);
        if ((u32)imageSize < size) {
            nw::ut::BinaryFileHeader* header = (nw::ut::BinaryFileHeader*)((u8*)data + (imageSize + 3 & ~3));
            if (nw::ut::isValidBinaryFile(header, 0x4D494C43, 0x2020000, 1)) {
                nw::ut::BinaryBlockHeader* imageBlock = NULL;
                nw::ut::BinaryBlockHeader* block = imageBlock;
                s32 blockIndex = (s32)imageBlock;
                if (header->mBlockNum > 0) {
                    do {
                        nw::ut::BinaryBlockHeader* nextBlock = nw::ut::getNextBinaryBlock(header, block);
                        block = nextBlock;
                        blockIndex++;
                        blockNum = header->mBlockNum;
                        if ((s32)(nextBlock->mKind + (s32)(s32)0x989E9297) == 0) imageBlock = block;
                    } while (blockNum > blockIndex);
                    if (imageBlock) {
                        out->mImage = data;
                        out->mImageBlock = imageBlock;
                        out->mImageSize = (u32*)((u8*)data + size - 0x4);
                        return true;
                    }
                }
            }
        }
    }
    out->mImage = NULL;
    out->mImageBlock = NULL;
    out->mImageSize = NULL;
    return false;
}
