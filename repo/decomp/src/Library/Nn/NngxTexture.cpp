#include "Library/Nn/NngxTexture.hpp"

#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxFlushCache.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxShader.hpp"
#include "Library/Nn/NngxTextureCube.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nn/NngxTextureUnit.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/ProgramState.hpp"
#include "Library/Nn/Shader.hpp"
#include "Library/Nn/Texture.hpp"
#include "Library/Nw/GlGetFramebuffer.hpp"
#include "Library/Nw/GlTexParameter.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void nngx::deleteShaderBinary(nngx::ShaderBinary* binary)
{
    nngx::ShaderBinary* previous;
    nngx::ShaderBinary* next = binary->mNext;
    nngx::Shader** p = &sProgramState->mShaders[510];
    if ((s32)p[2] != (s32)binary) {
        binary->mPrevious->mNext = next;
        next = binary->mNext;
        if (!next) goto L15;
        previous = binary->mPrevious;
    } else {
        p[2] = (nngx::Shader*)next;
        if (!next) goto L15;
        previous = NULL;
    }
    next->mPrevious = previous;
L15:;
    u32* code = binary->mCode;
    if (code) {
        void* sNngxDeallocator2 = sNngxDeallocator;
        if (sNngxDeallocator2) ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(0x10000, 0x100, 0, (s32)code);
    }
    u32* operandDescs = binary->mOperandDescs;
    if (operandDescs) {
        void* sNngxDeallocator3 = sNngxDeallocator;
        if (sNngxDeallocator3) ((void (*)(s32, s32, s32, s32))sNngxDeallocator3)(0x10000, 0x100, 0, (s32)operandDescs);
    }
    if (binary->mEntries) {
        for (s32 i = 0; (u32)binary->mEntryNum > (u32)i; i++) {
            s32 entryOffset = i * 0x1D;
            s32 constants = field<s32>(binary->mEntries, entryOffset * 8 + 0x30);
            if (constants != 0) {
                void* sNngxDeallocator4 = sNngxDeallocator;
                if (sNngxDeallocator4) ((void (*)(s32, s32, s32, s32))sNngxDeallocator4)(0x10000, 0x100, 0, constants);
            }
            s32 uniforms = field<s32>(binary->mEntries, entryOffset * 8 + 0x58);
            if (uniforms != 0) {
                void* sNngxDeallocator5 = sNngxDeallocator;
                if (sNngxDeallocator5) ((void (*)(s32, s32, s32, s32))sNngxDeallocator5)(0x10000, 0x100, 0, uniforms);
            }
            s32 symbolNames = field<s32>(binary->mEntries, entryOffset * 8 + 0xE0);
            if (symbolNames != 0) {
                void* sNngxDeallocator6 = sNngxDeallocator;
                if (sNngxDeallocator6) ((void (*)(s32, s32, s32, s32))sNngxDeallocator6)(0x10000, 0x100, 0, symbolNames);
            }
        }
        void* sNngxDeallocator7 = sNngxDeallocator;
        if (!sNngxDeallocator7) return;
        ((void (*)(s32, s32, s32, s32))sNngxDeallocator7)(0x10000, 0x100, 0, (s32)binary->mEntries);
    }
    void* sNngxDeallocator8 = sNngxDeallocator;
    if (sNngxDeallocator8) ((void (*)(s32, s32, s32, s32))sNngxDeallocator8)(0x10000, 0x100, 0, (s32)binary);
}

// Copies a part of the bound frame buffer into a texture; coordinates count from the bottom.
void nngx::copyTexImage(nngx::Texture* texture, nngx::TextureImage* image, s32 levelNum, s32 format, s32 x, s32 y, s32 width, s32 height, s32 memoryFlags)
{
    bool isNative;
    s32 copyArea[3];
    s32 srcWidth;
    s32 dstInterval;
    s32 dstWidth;
    s32 srcInterval;
    s32 srcAddress;
    s32 copySize;
    u32 dstAddress;
    s32 copyArea4;
    nngx::TextureImage* textureImage;
    s32 dstLeft;
    s32 srcLeft;
    s32 dstTop;
    nngx::ContextState* sContextState2 = sContextState;
    if (!sContextState2->mIsDepthStencilCopyEnabled) {
        textureImage = nngx::getColorBuffer();
    } else {
        textureImage = nngx::getDepthBuffer();
    }
    nngx::TextureImage* srcImage = textureImage;
    nngx::convertNativeFormat(format, (s32*)copyArea, &isNative);
    s32 type = 0x1401;
    if (!sContextState2->mIsDepthStencilCopyEnabled) {
        s32 hardwareFormat = srcImage->mHardwareFormat;
        if (hardwareFormat == 0) {
            if (copyArea[0] - 0x6000 == 0x50) type = 0x1403;
        } else if (hardwareFormat == 2) {
            type = 0x8034;
        } else if (hardwareFormat == 3) {
            type = 0x8363;
        } else {
            if (hardwareFormat != 4) return;
            type = 0x8033;
        }
    }
    if ((s32)image->mAddress != 0) {
        if (image->mWidth == width && image->mHeight == height && image->mFormat == copyArea[0] && texture->mMemoryFlags == memoryFlags && image->mLevelNum == levelNum && image->mType == type) goto L4E;
        nngx::freeTextureImage(texture->mMemoryFlags, image);
        if ((s32)image->mAddress != 0) goto L4E;
    }
    nngx::setTextureImageInfo(width, height, copyArea[0], type, levelNum, 0, image);
    if (!nngx::allocateTextureImage(memoryFlags, image)) return;
L4E:;
    if (srcImage->mWidth > x && srcImage->mHeight > y) {
        copyArea[2] = x + width;
        if (x + width > 0) {
            copyArea[1] = y + height;
            if (y + height > 0) {
                s32 clipFlags = 0;
                nngxSplitDrawCmdlist();
                s32 right = copyArea[2];
                s32 width2 = srcImage->mWidth;
                if (x < 0) clipFlags = 1;
                s32 top = copyArea[1];
                s32 height2 = srcImage->mHeight;
                if (right > width2) clipFlags |= 2;
                if (y < 0) clipFlags |= 4;
                if (top > height2) clipFlags |= 8;
                if (clipFlags != 0) {
                    s32 copyWidth = width;
                    if ((clipFlags & 1) == 0) {
                        dstLeft = 0;
                        srcLeft = x;
                    } else {
                        srcLeft = 0;
                        copyWidth += x;
                        dstLeft = -x;
                    }
                    s32 dstLeft2 = dstLeft;
                    if ((clipFlags & 2) != 0) copyWidth = copyWidth - (copyArea[2] - width2);
                    s32 copyHeight = height;
                    if ((clipFlags & 4) != 0) copyHeight += y;
                    if ((clipFlags & 8) == 0) {
                        copyArea4 = copyArea[1];
                        dstTop = height;
                    } else {
                        copyArea4 = height2;
                        dstTop = height2 - y;
                        copyHeight = copyHeight - (copyArea[1] - height2);
                    }
                    s32 bitsPerPixel = image->mBitsPerPixel;
                    s32 rowSize = (u32)(bitsPerPixel * copyWidth) >> 4;
                    srcWidth = rowSize;
                    dstInterval = (u32)((width - copyWidth) * bitsPerPixel) >> 4;
                    dstWidth = rowSize;
                    srcInterval = (u32)((width2 - copyWidth) * bitsPerPixel) >> 4;
                    srcAddress = srcImage->mAddress + ((u32)(((height2 - copyArea4) * width2 + (srcLeft << 3)) * bitsPerPixel) >> 3);
                    dstAddress = image->mAddress + ((u32)(((height - dstTop) * width + (dstLeft2 << 3)) * bitsPerPixel) >> 3);
                    copySize = (u32)(bitsPerPixel * (copyWidth * copyHeight)) >> 3;
                } else {
                    s32 bitsPerPixel2 = image->mBitsPerPixel;
                    s32 srcBitOffset = ((height2 - y - height) * width2 + (x << 3)) * bitsPerPixel2;
                    s32 rowSize2 = bitsPerPixel2 * width >> 4;
                    copyArea4 = bitsPerPixel2 * (width * height);
                    srcWidth = rowSize2;
                    dstInterval = 0;
                    dstWidth = rowSize2;
                    srcInterval = (width2 - width) * bitsPerPixel2 >> 4;
                    srcAddress = srcImage->mAddress + ((s32)(srcBitOffset + ((u32)(srcBitOffset >> 0x1F) >> 0x1D)) >> 3);
                    copySize = (s32)(copyArea4 + ((u32)(copyArea4 >> 0x1F) >> 0x1D)) >> 3;
                    dstAddress = image->mAddress;
                }
                nngx::addBlockImageCopyRequest(dstAddress, srcAddress, copySize, srcInterval, srcWidth, dstInterval, dstWidth);
                if (texture->mIsMipmapGenerated) {
                    u32 levelAddress = image->mAddress;
                    s32 levelWidth = image->mWidth;
                    s32 levelHeight = image->mHeight;
                    switch (image->mHardwareFormat) {
                    case 0:
                        copyArea4 = 0;
                        break;
                    case 1:
                        copyArea4 = 1;
                        break;
                    case 2:
                        copyArea4 = 3;
                        break;
                    case 3:
                        copyArea4 = 2;
                        break;
                    case 4:
                        copyArea4 = 4;
                        break;
                    default:
                        break;
                    }
                    s32 level = 1;
                    if (image->mLevelNum > 1) {
                        do {
                            s32 levelBits = image->mBitsPerPixel * (levelWidth * levelHeight);
                            s32 nextLevelAddress = levelAddress + ((s32)(levelBits + ((u32)(levelBits >> 0x1F) >> 0x1D)) >> 3);
                            nngx::addMipmapRequest(levelAddress, nextLevelAddress, levelWidth, levelHeight, copyArea4);
                            level++;
                            levelAddress = nextLevelAddress;
                            levelWidth >>= 1;
                            levelHeight >>= 1;
                        } while (image->mLevelNum > level);
                    }
                }
            }
        }
    }
    texture->mMemoryFlags = memoryFlags;
}

// Converts the picture into the block order of the graphics chip, copies it to where the texture lies and lets the chip make the smaller mipmap levels.
void nngx::setTexImage(nngx::Texture* texture, nngx::TextureImage* image, s32 levelNum, s32 width, s32 height, s32 format, s32 type, void* data, s32 size, bool isNative, s32 memoryFlags)
{
    s32 roundedWidth;
    s32 blockY;
    s32 v79;
    s32 v80;
    s32 lineNum;
    s32 levelSize;
    s32 v19;
    void* sNngxAllocator2;
    s32 allocated;
    s32 swapped;
    s32 pixelNum;
    s32 pixelIndex;
    s32 pixelRest;
    s32 pixelNumLa8;
    s32 pixelIndexLa8;
    s32 pixelNum16;
    s32 pixelIndex16;
    s32 pixelNum8;
    s32 pixelNum4;
    s32 line;
    bool isAllocated;
    s32 v74;
    void* sNngxDeallocator2;
    s32 v92;
    s32 levelWidth = width;
    s32 v2 = format;
    if ((s32)image->mAddress != 0) {
        if (image->mWidth == levelWidth && image->mHeight == height && image->mFormat == v2 && texture->mMemoryFlags == memoryFlags && image->mLevelNum == levelNum && image->mType == type) goto L38;
        nngx::freeTextureImage(texture->mMemoryFlags, image);
        if ((s32)image->mAddress != 0) goto L38;
    }
    nngx::setTextureImageInfo(levelWidth, height, v2, type, levelNum, size, image);
    isAllocated = nngx::allocateTextureImage(memoryFlags, image);
    if (!isAllocated) return;
L38:;
    if (data) {
        s32 convertLevelNum = levelNum;
        s32 copySize = image->mSize;
        if (texture->mIsMipmapGenerated) {
            s32 firstLevelBits = image->mBitsPerPixel * (levelWidth * height);
            copySize = (s32)(firstLevelBits + ((u32)(firstLevelBits >> 0x1F) >> 0x1D)) >> 3;
            convertLevelNum = 1;
        }
        image->mSource = data;
        if (memoryFlags + (s32)(s32)0xFF000000 == 0x10000 || memoryFlags + (s32)(s32)0xFEFF0000 == 0x10000 || memoryFlags + (s32)(s32)0xFEFF0000 == 0x20000) {
            if (!isNative) {
                s32 levelOffset = 0;
                s32 convertLevel = 0;
                s32 levelHeight = height;
                if (convertLevelNum > 0) {
                    do {
                        s32 pixelSize = 4;
                        s32 src = (s32)((u8*)data + levelOffset);
                        u8* dst = &image->mMainMemoryBuffer[levelOffset];
                        s32 hardwareFormat = image->mHardwareFormat;
                        s32 isHalfByte = 0;
                        switch (hardwareFormat) {
                        case 0:
                            break;
                        case 1:
                            pixelSize = 3;
                            break;
                        case 2: case 3: case 4: case 5: case 6:
                            pixelSize = 2;
                            break;
                        case 7: case 8: case 9:
                            pixelSize = 1;
                            break;
                        case 10: case 11:
                            pixelSize = 1;
                            isHalfByte = pixelSize;
                            break;
                        case 12: case 13:
                            goto L97;
                        default:
                            if (hardwareFormat == 0xC || hardwareFormat == 0xD) goto L97;
                            break;
                        }
                        lineNum = levelHeight;
                        v19 = levelHeight;
                        levelSize = levelWidth * levelHeight * pixelSize;
                        if (isHalfByte != 0) levelSize = (s32)(levelSize + ((u32)levelSize >> 0x1F)) >> 1;
                        sNngxAllocator2 = sNngxAllocator;
                        if (!sNngxAllocator2) {
                            allocated = 0;
                        } else {
                            allocated = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, levelSize);
                        }
                        swapped = allocated;
                        switch (hardwareFormat) {
                        case 0:
                            pixelNum = levelWidth * levelHeight;
                            pixelIndex = pixelNum <= 0 ? 0 : levelWidth & levelHeight & 1;
                            if (pixelIndex == 1) field<s32>(swapped, 0x0) = rev(field<s32>(src, 0x0));
                            while (pixelNum > pixelIndex) {
                                s32 v26 = swapped + (pixelIndex << 2);
                                field<s32>(swapped, pixelIndex * 4) = rev(field<s32>(src, pixelIndex * 4));
                                s32 v27 = src + (pixelIndex << 2);
                                pixelIndex += 2;
                                field<s32>(v26, 0x4) = rev(field<s32>(v27, 0x4));
                            }
                            break;
                        case 1:
                            pixelRest = levelWidth * levelHeight;
                            if (pixelRest > 0) {
                                s32 v29 = src + 2;
                                s32 v30 = swapped;
                                s32 v31 = src + 1;
                                do {
                                    u8 v32 = field<u8>(v29, 0x0);
                                    v29 += 3;
                                    u8 v33 = field<u8>(v31, 0x0);
                                    v31 += 3;
                                    s32 v34 = v30;
                                    v2 = field<u8>(src, 0x0);
                                    src += 3;
                                    field<u8>(v34, 0x0) = v32;
                                    field<u8>(v34, 0x1) = v33;
                                    pixelRest--;
                                    v30 += 3;
                                    field<u8>(v34, 0x2) = v2;
                                } while (pixelRest != 0);
                            }
                            break;
                        case 2: case 3: case 4:
                            pixelNum16 = levelWidth * levelHeight;
                            pixelIndex16 = pixelNum16 > 0 ? levelWidth & levelHeight & 1 : 0;
                            if (pixelIndex16 == 1) field<u16>(swapped, 0x0) = field<u16>(src, 0x0);
                            while (pixelNum16 > pixelIndex16) {
                                s32 v37 = src + (pixelIndex16 << 1);
                                s32 v38 = swapped + (pixelIndex16 << 1);
                                pixelIndex16 += 2;
                                field<u16>(v38, 0x0) = field<u16>(v37, 0x0);
                                field<u16>(v38, 0x2) = field<u16>(v37, 0x2);
                            }
                            break;
                        case 5: case 6:
                            pixelNumLa8 = levelWidth * levelHeight;
                            pixelIndexLa8 = pixelNumLa8 > 0 ? levelWidth & levelHeight & 1 : 0;
                            if (pixelIndexLa8 == 1) field<u16>(swapped, 0x0) = rev16(field<u16>(src, 0x0));
                            while (pixelNumLa8 > pixelIndexLa8) {
                                s32 v41 = src + (pixelIndexLa8 << 1);
                                s32 v42 = swapped + (pixelIndexLa8 << 1);
                                pixelIndexLa8 += 2;
                                field<u16>(v42, 0x0) = rev16(field<u16>(v41, 0x0));
                                field<u16>(v42, 0x2) = rev16(field<u16>(v41, 0x2));
                            }
                            break;
                        case 7: case 8: case 9:
                            pixelNum8 = levelWidth * levelHeight;
                            if (pixelNum8 > 0) {
                                s32 v44 = src - 1;
                                s32 v45 = swapped - 1;
                                if ((levelWidth & levelHeight & 1) != 0) {
                                    u8 v46 = field<u8>(v44, 0x1);
                                    v44++;
                                    field<u8>(v45, 0x1) = v46;
                                    v45++;
                                }
                                u8 v47 = field<u8>(v44, 0x1);
                                s32 v48 = pixelNum8 >> 1;
                                if (v48 != 0) {
                                    do {
                                        u8 v49 = field<u8>(v44, 0x2);
                                        v44 += 2;
                                        field<u8>(v45, 0x1) = v47;
                                        v47 = field<u8>(v44, 0x1);
                                        v48--;
                                        field<u8>(v45, 0x2) = v49;
                                        v45 += 2;
                                    } while (v48 != 0);
                                }
                            }
                            break;
                        case 10: case 11:
                            pixelNum4 = levelWidth * levelHeight;
                            if (pixelNum4 > 1) {
                                s32 v51 = pixelNum4 + ((u32)pixelNum4 >> 0x1F);
                                s32 v52 = src - 1;
                                s32 v53 = swapped - 1;
                                if (v51 << 0x1E < 0) {
                                    u8 v54 = field<u8>(v52, 0x1);
                                    v52++;
                                    field<u8>(v53, 0x1) = v54;
                                    v53++;
                                }
                                u8 v55 = field<u8>(v52, 0x1);
                                s32 v56 = v51 >> 2;
                                if (v56 != 0) {
                                    do {
                                        u8 v57 = field<u8>(v52, 0x2);
                                        v52 += 2;
                                        field<u8>(v53, 0x1) = v55;
                                        v55 = field<u8>(v52, 0x1);
                                        v56--;
                                        field<u8>(v53, 0x2) = v57;
                                        v53 += 2;
                                    } while (v56 != 0);
                                }
                            }
                            break;
                        default:
                            break;
                        }
                        line = 0;
                        if (lineNum != 0) {
                            s32 dstPixelNum = levelWidth * v19;
                            s32 srcPixelNum = levelWidth * levelHeight;
                            do {
                                v2 = line;
                                s32 srcY = (u32)(line * levelHeight) / (u32)lineNum;
                                if (1 != 0) v2 = lineNum - line - 1;
                                s32 x_ = 0;
                                if (levelWidth != 0) {
                                    s32 blockLineOffset = ((u32)v2 >> 3) * levelWidth;
                                    do {
                                        s32 v63 = x_;
                                        s32 dstPixelIndex = (((u32)v63 >> 3) + ((u32)blockLineOffset >> 3)) * 64;
                                        s32 srcX = (u32)(x_ * levelWidth) / (u32)levelWidth;
                                        s32 bit = 0;
                                        s32 bitMask = 1;
                                        do {
                                            bit++;
                                            dstPixelIndex = ((v63 & bitMask) + ((v2 & bitMask) << 1)) * bitMask + dstPixelIndex;
                                            bitMask = lsl(1, bit);
                                        } while (bitMask < 8);
                                        s32 srcPixelIndex = srcY * levelWidth + srcX;
                                        if ((u32)dstPixelNum > (u32)dstPixelIndex && (u32)srcPixelNum > (u32)srcPixelIndex) {
                                            if (isHalfByte == 0) {
                                                u8* dstPixel = &dst[dstPixelIndex * pixelSize];
                                                s32 srcPixel = srcPixelIndex * pixelSize + swapped;
                                                if (pixelSize > 0) {
                                                    s32 v69 = srcPixel - 1;
                                                    u8* p3 = &dstPixel[-1];
                                                    if ((pixelSize & 1) != 0) {
                                                        u8 v70 = field<u8>(v69, 0x1);
                                                        v69++;
                                                        p3[1] = v70;
                                                        p3 = &p3[1];
                                                    }
                                                    s32 v71 = pixelSize >> 1;
                                                    if (v71 != 0) {
                                                        do {
                                                            v71--;
                                                            p3[1] = field<u8>(v69, 0x1);
                                                            u8 v72 = field<u8>(v69, 0x2);
                                                            v69 += 2;
                                                            p3[2] = v72;
                                                            p3 = &p3[2];
                                                        } while (v71 != 0);
                                                    }
                                                }
                                            } else {
                                                u8* dstByte = &dst[((u32)(dstPixelIndex * pixelSize) >> 1)];
                                                u8 oldByte = *dstByte;
                                                u8 srcByte = field<u8>(swapped, ((u32)(srcPixelIndex * pixelSize) >> 1));
                                                if ((x_ & 1) == 0) {
                                                    *dstByte = srcByte & 0xF | oldByte & 0xF0;
                                                } else {
                                                    *dstByte = srcByte & 0xF0 | oldByte & 0xF;
                                                }
                                            }
                                        }
                                        x_++;
                                    } while ((u32)x_ < (u32)levelWidth);
                                }
                                v74 = line + 1;
                                line++;
                            } while ((u32)v74 < (u32)lineNum);
                        }
                        sNngxDeallocator2 = sNngxDeallocator;
                        if (!sNngxDeallocator2) goto L20C;
                        ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(0x10000, 0x100, 0, swapped);
                        goto L20C;
                    L97:;
                        v2 = 0;
                        roundedWidth = levelWidth + ((u32)(levelWidth >> 0x1F) >> 0x1E);
                        blockY = v2;
                        v79 = v2;
                        v80 = levelHeight + ((u32)(levelHeight >> 0x1F) >> 0x1E);
                        if (v80 >> 2 != 0) {
                            do {
                                s32 v81 = blockY + v79;
                                if (roundedWidth >> 2 != 0) {
                                    s32 blockX = 0;
                                    s32 srcRowStart = blockY * (roundedWidth >> 2);
                                    s32 v83 = blockX;
                                    s32 v84 = blockX;
                                    s32 v85 = roundedWidth >> 2;
                                    do {
                                        s32 dstBlockIndex = ((v2 ^ blockX) & 1) + ((v81 & 1) << 1) + (((u32)(v2 + blockX) >> 1) + (((u32)v81 >> 1) * (roundedWidth >> 2) >> 1)) * 4;
                                        if ((u32)((roundedWidth >> 2) * (v80 >> 2)) > (u32)dstBlockIndex && (u32)(blockY * (roundedWidth >> 2) + blockX) < (u32)((roundedWidth >> 2) * (v80 >> 2))) {
                                            if (hardwareFormat != 0xC) {
                                                s32 srcBlockWord = v84 + (srcRowStart << 2);
                                                u8* dstBlock = &dst[dstBlockIndex * 16];
                                                s32 srcBlock = src + (srcBlockWord << 2);
                                                field<s32>(dstBlock, 0x0) = field<s32>(src, srcBlockWord * 4);
                                                field<s32>(dstBlock, 0x4) = field<s32>(srcBlock, 0x4);
                                                field<s32>(dstBlock, 0x8) = field<s32>(srcBlock, 0x8);
                                                field<s32>(dstBlock, 0xC) = field<s32>(srcBlock, 0xC);
                                            } else {
                                                s32 srcBlockWordEtc1 = v83 + (srcRowStart << 1);
                                                u8* dstBlockEtc1 = &dst[dstBlockIndex * 8];
                                                field<s32>(dstBlockEtc1, 0x0) = field<s32>(src, srcBlockWordEtc1 * 4);
                                                field<s32>(dstBlockEtc1, 0x4) = field<s32>(src, srcBlockWordEtc1 * 4 + 0x4);
                                            }
                                        }
                                        v85--;
                                        v83 += 2;
                                        v84 += 4;
                                        blockX++;
                                    } while (v85 != 0);
                                }
                                blockY++;
                            } while ((u32)blockY < (u32)(v80 >> 2));
                        }
                    L20C:;
                        s32 levelPixelNum = levelWidth * levelHeight;
                        levelWidth >>= 1;
                        s32 levelBits = image->mBitsPerPixel * levelPixelNum;
                        levelOffset = levelOffset + ((s32)(levelBits + ((u32)(levelBits >> 0x1F) >> 0x1D)) >> 3);
                        levelHeight >>= 1;
                        v92 = convertLevel + 1;
                        convertLevel++;
                    } while (v92 < convertLevelNum);
                }
            } else {
                memcpy(image->mMainMemoryBuffer, data, copySize);
            }
        } else if (memoryFlags + (s32)(s32)0xFEFF0000 == 0x1000000) {
            image->mAddress = (s32)data;
        }
        if (memoryFlags + (s32)(s32)0xFF000000 == 0x20000 || memoryFlags + (s32)(s32)0xFEFE0000 == 0x10000) {
            nngx::addDmaRequest(image->mAddress, (s32)image->mMainMemoryBuffer, copySize);
        } else if (memoryFlags + (s32)(s32)0xFEFE0000 == 0x1000000 || memoryFlags + (s32)(s32)0xFDFE0000 == 0x10000) {
            nngx::addDmaRequest(image->mAddress, (s32)image->mSource, copySize);
        }
        if (memoryFlags + (s32)(s32)0xFF000000 == 0x10000 || memoryFlags + (s32)(s32)0xFEFF0000 == 0x1000000) nngx::flushCache((void*)image->mAddress, copySize);
        if (texture->mIsMipmapGenerated) {
            s32 mipmapWidth = image->mWidth;
            s32 mipmapHeight = image->mHeight;
            u32 mipmapAddress = image->mAddress;
            switch (image->mHardwareFormat) {
            case 0:
                v2 = 0;
                break;
            case 1:
                v2 = 1;
                break;
            case 2:
                v2 = 3;
                break;
            case 3:
                v2 = 2;
                break;
            case 4:
                v2 = 4;
                break;
            default:
                break;
            }
            s32 mipmapLevel = 1;
            if (image->mLevelNum > 1) {
                do {
                    s32 mipmapBits = image->mBitsPerPixel * (mipmapWidth * mipmapHeight);
                    s32 nextMipmapAddress = mipmapAddress + ((s32)(mipmapBits + ((u32)(mipmapBits >> 0x1F) >> 0x1D)) >> 3);
                    nngx::addMipmapRequest(mipmapAddress, nextMipmapAddress, mipmapWidth, mipmapHeight, v2);
                    mipmapLevel++;
                    mipmapAddress = nextMipmapAddress;
                    mipmapWidth >>= 1;
                    mipmapHeight >>= 1;
                } while (image->mLevelNum > mipmapLevel);
            }
        }
    }
    texture->mMemoryFlags = memoryFlags;
}

void nngx::convertNativeFormat(s32 format, s32* baseFormat, bool* isNative)
{
    s32 convertedFormat;
    *isNative = true;
    switch ((u16)format - 0x6752) {
    case 0:
        convertedFormat = 0x1908;
        break;
    case 2:
        convertedFormat = 0x1907;
        break;
    case 4:
        convertedFormat = 0x1906;
        break;
    case 5:
        convertedFormat = 0x1909;
        break;
    case 6:
        convertedFormat = 0x190A;
        break;
    case 7:
        convertedFormat = 0x6700;
        break;
    case 8:
        convertedFormat = 0x675A;
        break;
    case 9:
        convertedFormat = 0x675B;
        break;
    case 10:
        convertedFormat = 0x6040;
        break;
    case 11:
        convertedFormat = 0x6050;
        break;
    case 1: case 3: default:
        *baseFormat = format;
        *isNative = false;
        return;
    }
    *baseFormat = convertedFormat;
}

void nngx::addDmaRequest(u32 dstAddress, u32 srcAddress, s32 size)
{
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    nngx::CommandRequest* commandRequest = &sBoundCommandList2->mRequests[sBoundCommandList2->mRequestNum];
    commandRequest->mType = cCommandRequestType_Dma;
    commandRequest->mArgs[0] = srcAddress;
    commandRequest->mArgs[1] = dstAddress;
    commandRequest->mArgs[2] = size;
    nn::gxlow::disableInterrupts();
    sBoundCommandList2->mRequestNum++;
    if (sRunningCommandList == sBoundCommandList2 && sIsCommandListRunning && !sIsCommandListBusy) {
        sIsCommandListBusy = true;
        nngx::runNextRequest();
    }
    nn::gxlow::enableInterrupts();
}

void nngx::freeBufferStorage(nngx::Buffer* buffer)
{
    u8* address;
    s32 id;
    s32 area;
    s32 aim;
    nngx::BufferStorage* storage = buffer->mStorage;
    s32 memoryFlags = storage->mMemoryFlags;
    void* sNngxDeallocator2 = sNngxDeallocator;
    if (memoryFlags != 0x2010000) {
        if (memoryFlags > 0x2010000) {
            if (memoryFlags + (s32)(s32)0xFDFF0000 != 0x10000 && memoryFlags + (s32)(s32)0xFDFF0000 != 0x20000) goto L34;
            address = (u8*)storage->mAddress;
            if (!address || !sNngxDeallocator2) goto L34;
            id = buffer->mId;
            area = storage->mArea;
            aim = 0x102;
        } else {
            if (memoryFlags + (s32)(s32)0xFF000000 == 0x10000) {
                address = storage->mMainMemoryBuffer;
                if (!address || !sNngxDeallocator2) goto L34;
            } else {
                if (memoryFlags + (s32)(s32)0xFEFF0000 != 0x10000 && memoryFlags + (s32)(s32)0xFEFF0000 != 0x20000) goto L34;
                u32 address2 = storage->mAddress;
                if ((s32)address2 != 0 && sNngxDeallocator2) ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(storage->mArea, 0x102, buffer->mId, address2);
                address = storage->mMainMemoryBuffer;
                if (!address) goto L34;
                sNngxDeallocator2 = sNngxDeallocator;
                if (!sNngxDeallocator2) goto L34;
            }
            id = buffer->mId;
            aim = 0x102;
            area = 0x10000;
        }
        ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(area, aim, id, (s32)address);
    }
L34:;
    storage->mAddress = 0;
    storage->mMainMemoryBuffer = NULL;
}

void nngx::addTextureNode(nngx::TextureNode* node, s32 id)
{
    s32 bucket = (s32)((u8*)sTextureState + (id & 0x1FF) * 4);
    s32 previousNode = field<s32>(bucket, 0x10);
    if (previousNode != 0) {
        if ((u32)field<s32>(previousNode, 0x8) <= (u32)id) {
            s32 nextNode = field<s32>(previousNode, 0xC);
            if (nextNode != 0) {
                while ((u32)field<s32>(nextNode, 0x8) <= (u32)id) {
                    previousNode = nextNode;
                    nextNode = field<s32>(nextNode, 0xC);
                    if (nextNode == 0) goto L1E;
                }
                field<s32>(previousNode, 0xC) = (s32)node;
                node->mNext = (nngx::TextureNode*)nextNode;
                if (nextNode != 0) return;
            }
        L1E:;
            field<s32>(previousNode, 0xC) = (s32)node;
            return;
        }
        node->mNext = (nngx::TextureNode*)previousNode;
        field<s32>(bucket, 0x10) = (s32)node;
    } else {
        field<s32>(bucket, 0x10) = (s32)node;
    }
}

void nngx::copyMemory(void* source, void* destination, s32 size)
{
    if (size == 0) return;
    memcpy(destination, source, size);
}

void nngx::updateFrameBuffer()
{
    s32 status;
    s32 hasStencil;
    s32 width = 0;
    s32 height = width;
    nngx::ContextState* sContextState2 = sContextState;
    nngx::FrameBuffer* boundFrameBuffer = sFrameBufferState->mBoundFrameBuffer;
    nngx::TextureImage* colorImage = boundFrameBuffer->mColorAttachment.mImage;
    if (!colorImage && !boundFrameBuffer->mDepthAttachment.mImage) {
        status = 0x8CD7;
    } else {
        status = 0x8CD6;
        if (colorImage) {
            if ((s32)colorImage->mAddress == 0) goto L2B;
            width = colorImage->mWidth;
            if (width == 0) goto L2B;
            height = colorImage->mHeight;
            if (height == 0) goto L2B;
        }
        nngx::TextureImage* depthImage = boundFrameBuffer->mDepthAttachment.mImage;
        if (depthImage) {
            if ((s32)depthImage->mAddress == 0) goto L2B;
            s32 width2 = depthImage->mWidth;
            if (width2 == 0) goto L2B;
            s32 height2 = depthImage->mHeight;
            if (height2 == 0) goto L2B;
            if (width != 0 && (width2 != width || height2 != height)) {
                status = 0x8CD9;
                goto L2B;
            }
        }
        if (colorImage != depthImage) status = 0x8CD5;
    }
L2B:;
    if (status == 0x8CD5) {
        sContextState2->mFrameBufferStatus = status;
        status = sContextState2->mExcludedStateMask;
        if ((status & 0x100) == 0) {
            nngx::TextureImage* boundColorImage = boundFrameBuffer->mColorAttachment.mImage;
            nngx::TextureImage* textureImage = boundColorImage;
            u32 v = 0;
            nngx::TextureImage* boundDepthImage = boundFrameBuffer->mDepthAttachment.mImage;
            s32 frameBufferWidth = 0;
            if ((u32)(s32)textureImage != (u32)v) {
                textureImage = (nngx::TextureImage*)sContextState2->mColorBufferAddress;
                v = boundColorImage->mAddress;
            }
            s32 frameBufferHeight = frameBufferWidth;
            if ((u32)(s32)textureImage != (u32)v || (boundDepthImage && (s32)sContextState2->mDepthBufferAddress != (s32)boundDepthImage->mAddress) || (sContextState2->mInvalidStateMask & 0x100) != 0) {
                u32* sCommandPointer2 = sCommandPointer;
                if (sCommandPointer2 < sCommandBufferEnd) {
                    *sCommandPointer2 = 1;
                    sCommandPointer2[1] = 0xF0111;
                    sCommandPointer2 = &sCommandPointer2[2];
                    sCommandPointer = sCommandPointer2;
                }
                if (sCommandPointer2 < sCommandBufferEnd) {
                    *sCommandPointer2 = 1;
                    sCommandPointer2[1] = 0xF0110;
                    sCommandPointer = &sCommandPointer2[2];
                }
            }
            if (!boundFrameBuffer->mColorAttachment.mImage) {
                sContextState2->mHasColorBuffer = false;
            } else {
                sContextState2->mHasColorBuffer = true;
                sContextState2->mColorBufferAddress = boundColorImage->mAddress;
                sContextState2->mColorBufferSize = boundColorImage->mSize;
                s32 hardwareFormat = boundColorImage->mHardwareFormat;
                if (hardwareFormat == 0) {
                    sContextState2->mColorBufferFormat = 0;
                    sContextState2->mColorBufferPixelSize = 2;
                } else if (hardwareFormat == 2) {
                    sContextState2->mColorBufferFormat = hardwareFormat;
                    sContextState2->mColorBufferPixelSize = 0;
                } else if (hardwareFormat == 3) {
                    sContextState2->mColorBufferFormat = hardwareFormat;
                    sContextState2->mColorBufferPixelSize = 0;
                } else if (hardwareFormat == 4) {
                    sContextState2->mColorBufferFormat = hardwareFormat;
                    sContextState2->mColorBufferPixelSize = 0;
                }
                u32* sCommandPointer3 = sCommandPointer;
                if (sCommandPointer3 < sCommandBufferEnd) {
                    *sCommandPointer3 = sContextState2->mColorBufferPixelSize | sContextState2->mColorBufferFormat << 16;
                    sCommandPointer3[1] = 0xF0117;
                    sCommandPointer = &sCommandPointer3[2];
                }
                if (sCommandPointer < sCommandBufferEnd) {
                    u32 physicalColorAddress = nngx::getPhysicalAddress(sContextState2->mColorBufferAddress);
                    u32* sCommandPointer4 = sCommandPointer;
                    *sCommandPointer4 = physicalColorAddress >> 3;
                    sCommandPointer4[1] = 0xF011D;
                    sCommandPointer = &sCommandPointer4[2];
                }
                frameBufferWidth = boundColorImage->mWidth;
                frameBufferHeight = boundColorImage->mHeight;
            }
            if (!boundFrameBuffer->mDepthAttachment.mImage) {
                sContextState2->mHasDepthBuffer = false;
                sContextState2->mHasStencilBuffer = false;
            } else {
                s32 oldDepthBufferFormat = sContextState2->mDepthBufferFormat;
                sContextState2->mHasDepthBuffer = true;
                sContextState2->mDepthBufferAddress = boundDepthImage->mAddress;
                s32 bitsPerPixel = boundDepthImage->mBitsPerPixel;
                if (bitsPerPixel == 16) {
                    sContextState2->mDepthBufferFormatRegister = 0;
                    sContextState2->mDepthBufferFormat = 0;
                } else if (bitsPerPixel == 0x18) {
                    sContextState2->mDepthBufferFormatRegister = 2;
                    sContextState2->mDepthBufferFormat = 2;
                } else if (bitsPerPixel == 32) {
                    sContextState2->mDepthBufferFormatRegister = 3;
                    sContextState2->mDepthBufferFormat = 3;
                }
                if (sContextState2->mIsPolygonOffsetFillEnabled) {
                    if (sContextState2->mDepthBufferFormat != 0) {
                        if (oldDepthBufferFormat != 0) goto LBD;
                    } else if (oldDepthBufferFormat == 0) {
                        goto LC1;
                    }
                    sContextState2->mDirtyFlags |= 4;
                }
            LBD:;
                if (sContextState2->mDepthBufferFormat == 3) {
                    hasStencil = 1;
                    goto LC2;
                }
            LC1:;
                hasStencil = 0;
            LC2:;
                sContextState2->mHasStencilBuffer = hasStencil;
                sContextState2->mDepthBufferSize = boundDepthImage->mSize;
                u32* sCommandPointer5 = sCommandPointer;
                if (sCommandPointer5 < sCommandBufferEnd) {
                    *sCommandPointer5 = sContextState2->mDepthBufferFormatRegister;
                    sCommandPointer5[1] = 0xF0116;
                    sCommandPointer5 = &sCommandPointer5[2];
                    sCommandPointer = sCommandPointer5;
                }
                if (sCommandPointer5 < sCommandBufferEnd) {
                    u32 physicalDepthAddress = nngx::getPhysicalAddress(sContextState2->mDepthBufferAddress);
                    u32* sCommandPointer6 = sCommandPointer;
                    *sCommandPointer6 = physicalDepthAddress >> 3;
                    sCommandPointer6[1] = 0xF011C;
                    sCommandPointer = &sCommandPointer6[2];
                }
                frameBufferWidth = boundDepthImage->mWidth;
                frameBufferHeight = boundDepthImage->mHeight;
            }
            if (sContextState2->mFrameBufferWidth != frameBufferWidth || sContextState2->mFrameBufferHeight != frameBufferHeight || (sContextState2->mInvalidStateMask & 0x100) != 0) {
                s32 sizeRegister = frameBufferWidth & 0xFFF | (frameBufferHeight - 1 & ~0xFF000) << 0xC;
                u32* sCommandPointer7 = sCommandPointer;
                if (sCommandPointer7 < sCommandBufferEnd) {
                    *sCommandPointer7 = sizeRegister | 0x1000000;
                    sCommandPointer7[1] = 0xF011E;
                    sCommandPointer7 = &sCommandPointer7[2];
                    sCommandPointer = sCommandPointer7;
                }
                if (sCommandPointer7 < sCommandBufferEnd) {
                    *sCommandPointer7 = sizeRegister | 0x1000000;
                    sCommandPointer7[1] = 0xF006E;
                    sCommandPointer = &sCommandPointer7[2];
                }
                sContextState2->mFrameBufferWidth = frameBufferWidth;
                sContextState2->mFrameBufferHeight = frameBufferHeight;
                if (sContextState2->mIsScissorTestEnabled) sContextState2->mDirtyFlags |= 0x200;
            }
            status = (s32)&sContextState2->mViewportX;
            if (!sContextState2->mIsViewportSet) {
                field<u8>(status, 0x10) = 1;
                glViewport(0, 0, frameBufferWidth, frameBufferHeight);
            }
        }
    } else {
        sContextState2->mFrameBufferStatus = 0;
        sContextState2->mHasColorBuffer = false;
        sContextState2->mHasDepthBuffer = false;
        sContextState2->mHasStencilBuffer = false;
    }
}

void nngx::updateTextureUnits(s32* dirtyFlags)
{
    s32 v2;
    nngx::TextureState* sTextureState3;
    nngx::TextureNode* boundTexturesCube;
    nngx::TextureState* sTextureState2;
    s32 i;
    s32 textureUnitRegister;
    u32* sCommandPointer2;
L0_0:;
    s32 v = 0;
    nngx::ContextState* sContextState2 = sContextState;
    if ((sContextState2->mExcludedStateMask & 128) != 0) goto L51;
L8:;
    i = 0;
    if ((dirtyFlags[(i + 0xA >> 5)] & lsl(1, i + 0xA & 0x1F)) == 0) goto L36;
L12:;
    v2 = (s32)((u8*)sContextState2 + i * 4 + 0x58);
    if (!sContextState2->mIsTextureCubeEnabled[i]) goto L2A;
    goto L17;
L2A:;
    sTextureState2 = sTextureState;
    if (field<s32>(v2, 0x4) == 0) goto L32;
L2E:;
    sTextureState2 = (nngx::TextureState*)sTextureState2->mBoundTextures2D[i];
    if (!sTextureState2) goto L35;
L32:;
    nngx::updateTextureUnit2D(sTextureState2->mDefaultTexture2D, i);
    goto L35;
L17:;
    sTextureState3 = sTextureState;
    if (field<s32>(v2, 0x10) != 0) goto L21;
    goto L1B;
L21:;
    boundTexturesCube = sTextureState3->mBoundTexturesCube[i];
    if (boundTexturesCube) goto L24_1;
    goto L35;
L24_1:;
    nngx::updateTextureUnitCube((nngx::TextureCube*)boundTexturesCube->mObject, i);
    goto L35;
L1B:;
    nngx::updateTextureUnitCube(sTextureState3->mDefaultTextureCube, i);
L35:;
    v = 1;
L36:;
    i++;
    if (i < 3) goto LC_360;
    goto L39;
LC_360:;
    if ((dirtyFlags[(i + 0xA >> 5)] & lsl(1, i + 0xA & 0x1F)) == 0) goto L36;
    goto L12;
L39:;
    if (v != 0) goto L3A_1;
    goto L51;
L3A_1:;
    textureUnitRegister = sContextState2->mTextureUnitRegister;
    if ((textureUnitRegister & 7) == 0) goto L51;
L3D:;
    sCommandPointer2 = sCommandPointer;
    if (sCommandPointer2 >= sCommandBufferEnd) goto L48;
L43:;
    *sCommandPointer2 = textureUnitRegister;
    sCommandPointer2[1] = 0x10080;
    sCommandPointer2 = &sCommandPointer2[2];
    sCommandPointer = sCommandPointer2;
L48:;
    if (sCommandPointer2 >= sCommandBufferEnd) goto L51;
L4B:;
    *sCommandPointer2 = 0x10000;
    sCommandPointer2[1] = 0x50080;
    sCommandPointer = &sCommandPointer2[2];
L51:;
}

void nngx::updateOtherStates()
{
    s32 inverseSizes[2];
    s32 knownInverse;
    s32 i;
    nngx::ContextState* sContextState2 = sContextState;
    s32 halfWidthBits = bits((f32)sContextState2->mViewportWidth * 0.5f);
    s32 v2 = halfWidthBits & 0x7FFFFFFF;
    if (v2 != 0) v2 = (s32)((u32)(halfWidthBits << 1) >> 0x18) - 64;
    s32 halfWidthExponent = v2;
    if (halfWidthExponent >= 0) v2 = (u32)(halfWidthBits << 9) >> 16 | v2 << 16;
    u32* sCommandBufferEnd2 = sCommandBufferEnd;
    s32 halfWidthFloat24 = halfWidthExponent < 0 ? (s32)((u32)halfWidthBits >> 0x1F << 0x17) : (s32)(v2 | (u32)halfWidthBits >> 0x1F << 0x17);
    u32* sCommandPointer2 = sCommandPointer;
    if (sCommandPointer2 < sCommandBufferEnd2) {
        *sCommandPointer2 = halfWidthFloat24;
        sCommandPointer2[1] = 0xF0041;
        sCommandPointer = &sCommandPointer2[2];
    }
    s32 halfHeightBits = bits((f32)sContextState2->mViewportHeight * 0.5f);
    s32 v6 = halfHeightBits & 0x7FFFFFFF;
    if (v6 != 0) v6 = (s32)((u32)(halfHeightBits << 1) >> 0x18) - 64;
    s32 halfHeightExponent = v6;
    if (halfHeightExponent >= 0) v6 = (u32)(halfHeightBits << 9) >> 16 | v6 << 16;
    u32* sCommandBufferEnd3 = sCommandBufferEnd;
    s32 halfHeightFloat24 = halfHeightExponent < 0 ? (s32)((u32)halfHeightBits >> 0x1F << 0x17) : (s32)(v6 | (u32)halfHeightBits >> 0x1F << 0x17);
    u32* sCommandPointer3 = sCommandPointer;
    if (sCommandPointer3 < sCommandBufferEnd3) {
        *sCommandPointer3 = halfHeightFloat24;
        sCommandPointer3[1] = 0xF0043;
        sCommandPointer = &sCommandPointer3[2];
    }
    s32 viewportWidth = sContextState2->mViewportWidth;
    if (viewportWidth != 0) {
        s32 viewportHeight = sContextState2->mViewportHeight;
        if (viewportHeight != 0) {
            inverseSizes[0] = viewportWidth;
            inverseSizes[1] = viewportHeight;
            for (i = 0; i < 2; i++) {
                s32 viewportSize = inverseSizes[i];
                if (viewportSize == 0x280) {
                    inverseSizes[i] = 0x36999999;
                } else {
                    if (viewportSize > 0x280) {
                        if (viewportSize == 0x320) {
                            knownInverse = 0x3647AE14;
                        } else if (viewportSize == 0x400) {
                            knownInverse = 0x36000000;
                        } else if (viewportSize == 0x4B0) {
                            knownInverse = 0x35B4E81B;
                        } else {
                            if (viewportSize != 0x500) goto L6F;
                            knownInverse = 0x35999999;
                        }
                        inverseSizes[i] = knownInverse;
                        goto L81;
                    }
                    if (viewportSize == 0x190) {
                        inverseSizes[i] = 0x3747AE14;
                        goto L81;
                    }
                    if (viewportSize > 0x190) {
                        if (viewportSize == 0x1E0) {
                            inverseSizes[i] = 0x37111111;
                            goto L81;
                        }
                        if (viewportSize == 0x258) {
                            inverseSizes[i] = 0x36B4E81B;
                            goto L81;
                        }
                    } else {
                        if (viewportSize == 0xF0) {
                            inverseSizes[i] = 0x38111111;
                            goto L81;
                        }
                        if (viewportSize == 0x140) {
                            inverseSizes[i] = 0x37999999;
                            goto L81;
                        }
                    }
                L6F:;
                    s32 inverseBits = bits(2.0f / (f32)(u32)viewportSize);
                    s32 inverseExponent = inverseBits & 0x7FFFFFFF;
                    if (inverseExponent != 0) inverseExponent = (s32)((u32)(inverseBits << 1) >> 0x18) - 64;
                    s32 v12 = inverseExponent < 0 ? (s32)((u32)inverseBits >> 0x1F << 0x1E) : (s32)(inverseBits & 0x7FFFFF | inverseExponent << 0x17 | (u32)inverseBits >> 0x1F << 0x1E);
                    inverseSizes[i] = v12;
                    inverseSizes[i] = v12 << 1;
                }
            L81:;
                u32* sCommandPointer4 = sCommandPointer;
                if (sCommandPointer4 < sCommandBufferEnd) {
                    *sCommandPointer4 = inverseSizes[i];
                    sCommandPointer4[1] = (i << 1) + 0x42 | 0xF0000;
                    sCommandPointer = &sCommandPointer4[2];
                }
            }
        }
    }
    u32* sCommandPointer5 = sCommandPointer;
    if (sCommandPointer5 < sCommandBufferEnd) {
        *sCommandPointer5 = sContextState2->mViewportX | sContextState2->mViewportY << 16;
        sCommandPointer5[1] = 0xF0068;
        sCommandPointer5 = &sCommandPointer5[2];
        sCommandPointer = sCommandPointer5;
    }
    if (sCommandPointer5 < sCommandBufferEnd) {
        *sCommandPointer5 = sDepthTestRegister;
        sCommandPointer5[1] = 0x30107;
        sCommandPointer5 = &sCommandPointer5[2];
        sCommandPointer = sCommandPointer5;
    }
    if (sCommandPointer5 < sCommandBufferEnd) {
        *sCommandPointer5 = sGasDepthFuncRegister;
        sCommandPointer5[1] = 0x80126;
        sCommandPointer = &sCommandPointer5[2];
    }
    s32 v13 = 0;
    u32* sCommandPointer6 = sCommandPointer;
    if (!sContextState2->mIsEarlyDepthTestEnabled) {
        if (sCommandPointer6 < sCommandBufferEnd) {
            *sCommandPointer6 = v13;
            sCommandPointer6[1] = 0x10062;
            sCommandPointer6 = &sCommandPointer6[2];
            sCommandPointer = sCommandPointer6;
        }
        if (sCommandPointer6 < sCommandBufferEnd) {
            *sCommandPointer6 = v13;
            sCommandPointer6[1] = 0x10118;
            sCommandPointer6 = &sCommandPointer6[2];
            sCommandPointer = sCommandPointer6;
        }
    } else {
        if (sCommandPointer6 < sCommandBufferEnd) {
            *sCommandPointer6 = 1;
            sCommandPointer6[1] = 0x10062;
            sCommandPointer6 = &sCommandPointer6[2];
            sCommandPointer = sCommandPointer6;
        }
        if (sCommandPointer6 < sCommandBufferEnd) {
            *sCommandPointer6 = 1;
            sCommandPointer6[1] = 0x10118;
            sCommandPointer6 = &sCommandPointer6[2];
            sCommandPointer = sCommandPointer6;
        }
    }
    if (sCommandPointer6 < sCommandBufferEnd) {
        *sCommandPointer6 = sEarlyDepthFuncRegister;
        sCommandPointer6[1] = 0x10061;
        sCommandPointer6 = &sCommandPointer6[2];
        sCommandPointer = sCommandPointer6;
    }
    if (sCommandPointer6 < sCommandBufferEnd) {
        *sCommandPointer6 = sEarlyDepthClearRegister;
        sCommandPointer6[1] = 0x7006A;
        sCommandPointer6 = &sCommandPointer6[2];
        sCommandPointer = sCommandPointer6;
    }
    if (sCommandPointer6 < sCommandBufferEnd) {
        *sCommandPointer6 = sLogicOpRegister;
        sCommandPointer6[1] = 0xF0102;
        sCommandPointer = &sCommandPointer6[2];
    }
    u32* sCommandBufferEnd4 = sCommandBufferEnd;
    u32* sCommandPointer7 = sCommandPointer;
    if (!sContextState2->mIsColorLogicOpEnabled) {
        if (sCommandPointer7 < sCommandBufferEnd4) {
            *sCommandPointer7 = sContextState2->mIsBlendEnabled ? sBlendFuncRegister : 0x1010000;
            sCommandPointer7[1] = 0xF0101;
            sCommandPointer7 = &sCommandPointer7[2];
            sCommandPointer = sCommandPointer7;
        }
        if (sCommandPointer7 < sCommandBufferEnd) {
            *sCommandPointer7 = 0x100;
            sCommandPointer7[1] = 0x20100;
            sCommandPointer = &sCommandPointer7[2];
        }
    } else if (sCommandPointer7 < sCommandBufferEnd4) {
        *sCommandPointer7 = v13;
        sCommandPointer7[1] = 0x20100;
        sCommandPointer = &sCommandPointer7[2];
    }
    u32* sCommandPointer8 = sCommandPointer;
    if (!sContextState2->mIsCullFaceEnabled) {
        if (sCommandPointer8 >= sCommandBufferEnd) goto L13A;
    } else {
        if (sCommandPointer8 >= sCommandBufferEnd) goto L13A;
        s32 frontFace = sContextState2->mFrontFace;
        s32 isCullFront = sContextState2->mCullFaceMode - 0x400 != 4 ? 0 : 1;
        s32 isFrontFaceCcw = frontFace - 0x900 != 1 ? 0 : 1;
        v13 = isCullFront == isFrontFaceCcw ? 1 : 2;
    }
    *sCommandPointer8 = v13;
    sCommandPointer8[1] = 0xF0040;
    sCommandPointer8 = &sCommandPointer8[2];
    sCommandPointer = sCommandPointer8;
L13A:;
    if (sCommandPointer8 < sCommandBufferEnd) {
        bool isBlock32Mode = sContextState2->mIsBlock32Mode;
        if (isBlock32Mode) isBlock32Mode = true;
        *sCommandPointer8 = isBlock32Mode;
        sCommandPointer8[1] = 0x1011B;
        sCommandPointer8 = &sCommandPointer8[2];
        sCommandPointer = sCommandPointer8;
    }
    if (sCommandPointer8 < sCommandBufferEnd) {
        *sCommandPointer8 = sStencilTestRegister;
        sCommandPointer8[1] = 0xF0105;
        sCommandPointer8 = &sCommandPointer8[2];
        sCommandPointer = sCommandPointer8;
    }
    if (sCommandPointer8 < sCommandBufferEnd) {
        *sCommandPointer8 = sStencilOpRegister;
        sCommandPointer8[1] = 0xF0106;
        sCommandPointer8 = &sCommandPointer8[2];
        sCommandPointer = sCommandPointer8;
    }
    if (sCommandPointer8 < sCommandBufferEnd) {
        *sCommandPointer8 = sBlendColorRegister;
        sCommandPointer8[1] = 0xF0103;
        sCommandPointer = &sCommandPointer8[2];
    }
    sContextState2->mDirtyFlags |= 0x100;
}
