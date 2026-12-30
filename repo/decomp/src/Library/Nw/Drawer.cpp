#include "Library/Nw/CmdCache.hpp"

#include "Library/Crt/Memory.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowFlushDataCache.hpp"
#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Library/Nw/Color8.hpp"
#include "Library/Nw/Drawer.hpp"
#include "Library/Nw/Material.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/TexMap.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003AED20[];
extern u8 data_003AED28[];
extern s32 data_003AED34;
extern u8 data_003AEE28[];
extern u8 data_003AEEB8[];
extern u8 data_003AEF20[];
extern u8 data_003AEF38[];
extern s32 data_003AF078;
extern s32 data_003AF07C;
extern s32 data_003AF080;
extern s32 data_003AF084;
extern s32 data_003AF088;
extern s32 data_003AF08C;
extern s32 data_003AF090;
extern s32 data_003AF094;
extern s32 data_003AF098;
extern s32 data_003AF09C;
extern s32 data_003AF0A0;
extern s32 data_003AF0A4;
extern s32 data_003AF0A8;
extern s32 data_003AF0AC;
extern s32 data_003AF0B0;
extern s32 data_003AF0B4;
extern s32 data_003AF0B8;
extern s32 data_003AF0BC;
extern s32 data_003AF0C0;
extern s32 data_003AF0C4;
extern u8 data_003AF0C8[];
extern s32 data_003AF0E0;
extern s32 data_003AF0E4;
extern s32 data_003AF0E8;
extern s32 data_003AF0EC;
extern s32 data_003AF0F0;
extern s32 data_003AF0F4;
extern u8 data_003AF0F8[];
extern s32 data_003AF100;
extern s32 data_003AF104;
extern s32 data_003AF108;
extern s32 data_003AF10C;
extern u8 data_003AF110[];
extern s32 data_003AF1A4;
extern s32 data_003AF1A8;
extern s32 data_003AF1AC;
extern s32 data_003AF1B0;
extern s32 data_003AF1B4;
extern s32 data_003AF1B8;
extern s32 data_003AF1BC;
extern u8 data_003AF2F8[];
extern u8 data_003D8830[];
extern u8 data_003D922C[];
extern u8 data_003F03E0;
extern u8 data_003F07E0[];
extern s32 data_003F07E8;
extern s32 data_003F0808;
extern s32 data_003F0828;
extern u8 data_00429AF0[];

void nw::font::internal::CmdCache::append(void* data, u32 size, s32 a3)
{
    memcpy((u8*)mBuffer + mSize, data, size);
    mSize += size;
}

void nw::lyt::Drawer::setTextures(nw::lyt::Material* material, bool isReset)
{
    if (!material) {
        data_003F07E8 = 0;
        data_003F0808 = 0;
        data_003F0828 = 0;
        if (isReset) resetTextureUnits();
        return;
    }
    bool isFirstQuad = mQuadCount == 0;
    bool isTextureChanged = false;
    s32 unitMask = 0;
    s32 texMapNum = material->mMemoryCount & 3;
    for (s32 i = 0; i < texMapNum; i++) {
        unitMask |= 1 << i;
        nw::lyt::TexMap* texMap = &material->mTexMaps[i];
        s32 unitCommands = (i << 5) + (s32)data_003F07E0;
        u32 image = texMap->mPhysicalAddress >> 3;
        if (field<u32>(unitCommands, 0x8) == image && field<u32>(unitCommands, 0x18) == texMap->mTextureParam) continue;
        field<u32>(unitCommands, 0x0) = texMap->mTextureSize;
        field<u32>(unitCommands, 0x8) = image;
        field<u32>(unitCommands, 0x10) = texMap->mHardwareFormat;
        field<u32>(unitCommands, 0x18) = texMap->mTextureParam;
        isTextureChanged = true;
    }
    if (isFirstQuad || isTextureChanged) {
        if (mQuadCount != 0) flush();
        copy<4>(sCommandPointer, (void*)data_003AF2F8);
        sCommandPointer = &sCommandPointer[4];
    }
    s32 unitConfig = unitMask | 0x11000;
    if (isFirstQuad) {
        sCommandPointer[0] = unitMask << 8;
        sCommandPointer[1] = 0x2006F;
        sCommandPointer[2] = unitConfig;
        sCommandPointer[3] = 0xB0080;
        sCommandPointer = &sCommandPointer[4];
    }
    if (isFirstQuad || isTextureChanged) {
        sCommandPointer[0] = unitConfig;
        sCommandPointer[1] = 0x40080;
        sCommandPointer = &sCommandPointer[2];
    }
    if (isTextureChanged) {
        memcpy(sCommandPointer, (void*)data_003F07E0, texMapNum << 5);
        sCommandPointer = &sCommandPointer[texMapNum * 8];
    }
}

u32 nw::ut::Color8::toU32()
{
    s32 color = field<s32>(this, 0x0);
    return color << 0x18 | (u32)(color << 16) >> 0x18 << 16 | (u32)(color << 8) >> 0x18 << 8 | (u32)color >> 0x18;
}

// Sends the quads collected so far; none of the arguments is used.
void nw::lyt::Drawer::flush()
{
    s32 quadVecNum = mQuadCount << 2;
    unk90 = unk94;
    s32 quadCommandSize = (quadVecNum << 2) + 16;
    unk94 = (quadVecNum << 0x14) + (s32)(s32)0xFFF00000 | 0xF02C1;
    memcpy(sCommandPointer, &unk88, quadCommandSize);
    sCommandPointer = (u32*)((u8*)sCommandPointer + (quadCommandSize & ~3));
    if (mMtxColorCount != 0) flushMtx();
    u8 rectTexCoordCount = mRectTexCoordCount;
    if (rectTexCoordCount != 0) {
        unk450 = field<s32>(this, 0x454);
        field<s32>(this, 0x454) = rectTexCoordCount * 0x400000 + (s32)(s32)0xFFF00000 | 0xF02C1;
        s32 texCoordCommandSize = rectTexCoordCount * 16 + 16;
        memcpy(sCommandPointer, &unk448, texCoordCommandSize);
        sCommandPointer = (u32*)((u8*)sCommandPointer + (texCoordCommandSize & ~3));
        mRectTexCoordCount = 0;
    }
    u8 quadCount = mQuadCount;
    s32 indexNum = quadCount * 6;
    u32 indexOffset = calcIndexOffset(indexNum);
    u32* sCommandPointer2 = sCommandPointer;
    s32 indexOffsetCommand = indexOffset | (s32)0x80000000;
    *sCommandPointer2 = mTexCoordNum;
    sCommandPointer2[1] = 0xF02B1;
    sCommandPointer = &sCommandPointer2[3];
    sCommandPointer2[2] = indexOffsetCommand;
    u32* sCommandPointer3 = sCommandPointer;
    sCommandPointer = &sCommandPointer3[1];
    *sCommandPointer3 = 0xF0227;
    u32* sCommandPointer4 = sCommandPointer;
    sCommandPointer = &sCommandPointer4[1];
    *sCommandPointer4 = indexNum;
    u32* sCommandPointer5 = sCommandPointer;
    sCommandPointer = &sCommandPointer5[1];
    *sCommandPointer5 = 0xF0228;
    u32* drawCommand = nw::lyt::getDrawQuadCommand();
    memcpy(sCommandPointer, drawCommand, 64);
    sCommandPointer = (u32*)((u8*)sCommandPointer + (64 & ~3));
    mQuadCount = 0;
}

void nw::font::internal::CmdCache::addToCommandList()
{
    bool isCopied = mIsCopied;
    nngxAddCmdlist(mBuffer, mSize, !isCopied ? isCopied : 1);
}

void memClear(void* dest, u32 size)
{
    _memset(dest, size, 0);
}

void nw::font::internal::CmdCache::init(void* buffer, u32 size, bool isCopied)
{
    s32 alignedBuffer = (s32)((u8*)buffer + 0x3) & ~3;
    mBuffer = (u32*)alignedBuffer;
    mCapacity = (s32)((u8*)buffer + size - alignedBuffer) & ~7;
    mIsCopied = isCopied;
    mSize = 0;
}

void nw::font::internal::CmdCache::align(u32 alignment)
{
    u32 size = mSize;
    s32 alignedSize = (s32)(size + alignment) - 1 & ~((s32)alignment - 1);
    __aeabi_memclr((u8*)mBuffer + size, alignedSize - size);
    mSize = alignedSize;
}

nw::font::internal::CmdCache::CmdCache()
{
    mBuffer = NULL;
    mSize = 0;
    mCapacity = 0;
    mIsCopied = false;
}

nw::lyt::Drawer::Drawer()
{
    clear(); // what the parent's constructor does
    field<s32>(this, 0x0) = (s32)data_003D8830; // its own table again: clear has set the parent's
    unk688 = 0;
    unk68C = 0;
    mTexCoordNum = 0;
    mIsDefaultBlend = true;
    mIsAlphaTest = false;
    mTevMode = 6;
}

void nw::lyt::Drawer::flushMtx()
{
    s32 vecNum = mMtxColorCount << 2;
    unk240 = bits(unk244.unk0);
    s32 commandSize = (vecNum << 2) + 16;
    unk244.unk0 = flt((vecNum << 0x14) + (s32)(s32)0xFFF00000 | 0xF02C1);
    memcpy(sCommandPointer, &unk238, commandSize);
    sCommandPointer = (u32*)((u8*)sCommandPointer + (commandSize & ~3));
    mMtxColorCount = 0;
}

void nw::lyt::Drawer::buildCommands(void* vertexBuffer, void* commandBuffer, void* shader, s32 shaderSize, bool isInitVertexBuffer)
{
    s32 outputCommands[14];
    s32 outputMasks[4];
    s32 outputMap[7];
    s32 b5c[6];
    s32 codeBlockNum;
    s32 swizzleBlockNum;
    s32 outputNum2;
    s32 hasQuatOrView;
    s32 program = (s32)((u8*)shader + field<s32>(shader, 0x4) * 4 + 0x8);
    s32 executable = (s32)((u8*)shader + field<s32>(shader, 0x8));
    mVertexBuffer = vertexBuffer;
    if (isInitVertexBuffer) {
        field<s32>(b5c, 0x14) = 0x9C0;
        if (data_003F03E0 == 0) {
            for (s32 i = 0; i < 0x1A; i++) {
                s32 cornerPointer = (s32)data_003AEF20;
                s32 j = 6;
                const char16* p = &sPhotoPrivateDirectoryPathSdmc[i * 48 + 41];
                const char16* p2 = &p[2];
                const char16* p3 = &p[4];
                const char16* p4 = &p[6];
                do {
                    s32 corner = field<s32>(cornerPointer, 0x0);
                    cornerPointer += 4;
                    (f32&)*((char16*)p) = (f32)i;
                    p = &p[8];
                    (f32&)*((char16*)p2) = (f32)corner;
                    p2 = &p2[8];
                    (f32&)*((char16*)p3) = (corner & 1) == 0 ? 0.0f : 1.0f;
                    j--;
                    p3 = &p3[8];
                    (f32&)*((char16*)p4) = (u32)(corner + 1) < 3 ? 0.0f : -1.0f;
                    p4 = &p4[8];
                } while (j != 0);
            }
            data_003F03E0 = 1;
        }
        memcpy(vertexBuffer, (void*)data_00429AF0, field<s32>(b5c, 0x14));
        flushDataCache(vertexBuffer, 0x9C0);
    }
    mCommandBuffer = (u32*)commandBuffer;
    s32 codeNum = field<s32>(program, 0xC);
    s32 codeCommandNum = ((u32)codeNum >> 7) * 0x84;
    if ((codeNum & 0x7F) != 0) codeCommandNum = codeCommandNum + ((codeNum & 0x7F) + 4 & ~1);
    s32 swizzleNum = field<s32>(program, 0x14);
    s32 swizzleCommandNum = ((u32)swizzleNum >> 7) * 0x84;
    if ((swizzleNum & 0x7F) != 0) swizzleCommandNum = swizzleCommandNum + ((swizzleNum & 0x7F) + 4 & ~1);
    s32 beginCommandSize = (codeCommandNum + swizzleCommandNum) * 4 + 0x320;
    mBeginCommands.init(commandBuffer, beginCommandSize, true);
    mEndCommands.init((u8*)mCommandBuffer + beginCommandSize, 0xD8, true);
    mBeginCommands.append((void*)data_003AEF38, 0x140, 1);
    s32 codes = program + field<s32>(program, 0x8);
    s32 restCodeNum = field<s32>(program, 0xC);
    for (s32 codePos = 0; (u32)restCodeNum > (u32)codePos; codePos += codeBlockNum) {
        codeBlockNum = restCodeNum - codePos;
        s32 v31 = data_003AF078;
        s32 v32 = data_003AF07C;
        s32 v33 = data_003AF080;
        s32 v34 = data_003AF084;
        if ((u32)codeBlockNum >= 128) codeBlockNum = 128;
        field<s32>(b5c, 0x8) = v31;
        field<s32>(b5c, 0xC) = v32;
        field<s32>(b5c, 0x10) = v33;
        field<s32>(b5c, 0x14) = v34;
        field<s32>(b5c, 0x8) = codePos;
        field<s32>(b5c, 0x10) = field<s32>(codes, codePos * 4);
        field<s32>(b5c, 0x14) = (codeBlockNum << 0x14) + (s32)(s32)0xFFF00000 | 0xF02CC;
        mBeginCommands.append((void*)((s32)b5c + 8), 16, v34);
        mBeginCommands.append((void*)(codes + (codePos << 2) + 4), (codeBlockNum << 2) - 4, 0);
        mBeginCommands.align(8);
        restCodeNum = field<s32>(program, 0xC);
    }
    mBeginCommands.append((void*)data_003AED20, 8, 0);
    s32 swizzles = program + field<s32>(program, 0x10);
    s32 restSwizzleNum = field<s32>(program, 0x14);
    for (s32 swizzlePos = 0; (u32)restSwizzleNum > (u32)swizzlePos; swizzlePos += swizzleBlockNum) {
        swizzleBlockNum = restSwizzleNum - swizzlePos;
        if ((u32)swizzleBlockNum >= 128) swizzleBlockNum = 128;
        s32 v47 = data_003AF08C;
        s32 v48 = data_003AF090;
        s32 v49 = data_003AF094;
        field<s32>(b5c, 0x8) = data_003AF088;
        field<s32>(b5c, 0xC) = v47;
        field<s32>(b5c, 0x10) = v48;
        field<s32>(b5c, 0x14) = v49;
        field<s32>(b5c, 0x8) = swizzlePos;
        field<s32>(b5c, 0x10) = field<s32>(swizzles, swizzlePos * 8);
        field<s32>(b5c, 0x14) = (swizzleBlockNum << 0x14) + (s32)(s32)0xFFF00000 | 0xF02D6;
        mBeginCommands.append((void*)((s32)b5c + 8), 16, v48);
        for (s32 k = 1; (u32)k < (u32)swizzleBlockNum; k++) {
            mBeginCommands.append((void*)(swizzles + (swizzlePos + k) * 8), 4, 0);
        }
        mBeginCommands.align(8);
        restSwizzleNum = field<s32>(program, 0x14);
    }
    s32 constants = executable + field<s32>(executable, 0x18);
    for (s32 m = 0; (u32)field<s32>(executable, 0x1C) > (u32)m; m++) {
        s32 v60 = data_003AF09C;
        s32 v61 = data_003AF0A0;
        s32 v57 = data_003AF0A4;
        s32 v58 = data_003AF0A8;
        s32 v59 = data_003AF0AC;
        s32 constant = constants + m * 0x14;
        field<s32>(b5c, 0x0) = data_003AF098;
        field<s32>(b5c, 0x4) = v60;
        field<s32>(b5c, 0x8) = v61;
        field<s32>(b5c, 0xC) = v57;
        field<s32>(b5c, 0x10) = v58;
        field<s32>(b5c, 0x14) = v59;
        field<s32>(b5c, 0x0) = (u8)field<u16>(constant, 0x2);
        field<s32>(b5c, 0x8) = (u32)(field<s32>(constant, 0xC) << 8) >> 0x18 | field<s32>(constant, 0x10) << 8;
        field<s32>(b5c, 0xC) = field<s32>(constant, 0xC) << 16 | (u32)(field<s32>(constant, 0x8) << 8) >> 16;
        field<s32>(b5c, 0x10) = field<s32>(constant, 0x4) & 0xFFFFFF | field<s32>(constant, 0x8) << 0x18;
        mBeginCommands.append(b5c, 0x18, v61);
    }
    s32 vertexAddress = nngxGetPhysicalAddr(mVertexBuffer);
    s32 v71 = data_003AF1A8;
    s32 v72 = data_003AF1AC;
    s32 v67 = data_003AF1B0;
    s32 v68 = data_003AF1B4;
    s32 v69 = data_003AF1B8;
    s32 v70 = data_003AF1BC;
    s32 vertexOffset = vertexAddress - (vertexAddress & ~0xF) & 0xFFFFFFF;
    field<s32>(outputMap, 0x0) = data_003AF1A4;
    field<s32>(outputMap, 0x4) = v71;
    field<s32>(outputMap, 0x8) = v72;
    field<s32>(outputMap, 0xC) = v67;
    field<s32>(outputMap, 0x10) = v68;
    field<s32>(outputMap, 0x14) = v69;
    field<s32>(outputMap, 0x18) = v70;
    s32 vertexBase = (u32)(vertexAddress & ~0xF) >> 4 << 1;
    field<s32>(outputMap, 0x0) = vertexBase;
    field<s32>(outputMap, 0x10) = vertexOffset;
    field<s32>(outputMap, 0xC) = 0;
    mBeginCommands.append(outputMap, 0x1C, v72);
    mBeginCommands.append((void*)data_003AF110, 0x94, 0);
    s32 v81 = data_003AF0B4;
    s32 v82 = data_003AF0B8;
    s32 v83 = data_003AF0BC;
    s32 v79 = data_003AF0C0;
    s32 v80 = data_003AF0C4;
    field<s32>(b5c, 0x0) = data_003AF0B0;
    field<s32>(b5c, 0x4) = v81;
    field<s32>(b5c, 0x8) = v82;
    field<s32>(b5c, 0xC) = v83;
    field<s32>(b5c, 0x10) = v79;
    field<s32>(b5c, 0x14) = v80;
    field<s32>(b5c, 0x10) = field<s32>(executable, 0x8) | 0x7FFF0000;
    mBeginCommands.append(b5c, 0x18, v82);
    s32 n = 0;
    field<s32>(outputMasks, 0x0) = n;
    field<s32>(outputMasks, 0x4) = n;
    s32 usedRegisters = (s32)outputMasks + 8;
    do {
        field<u8>(usedRegisters, n) = 0;
        field<s32>(outputMap, n * 4) = 0x1F1F1F1F;
        n++;
    } while ((u32)n < 7);
    s32 outputIndex = 0;
    s32 outputs = executable + field<s32>(executable, 0x28);
    s32 outputNum = field<s32>(executable, 0x2C);
    if ((u32)outputNum > 7) outputNum = 7;
    if ((u32)outputNum > (u32)outputIndex) {
        do {
            s32 output = outputs + (outputIndex << 3);
            if (field<u16>(output, 0x0) != 9) {
                field<u8>(usedRegisters, field<u16>(output, 0x2)) = 1;
                u16 registerNo = field<u16>(output, 0x2);
                field<u8>(outputMasks, field<u16>(output, 0x0)) = field<u16>(output, 0x4);
                s32 registerMap = (s32)outputMap + (registerNo << 2);
                s32 semantic = data_003AED28[field<u16>(output, 0x0)];
                s32 v94 = field<u16>(output, 0x4) & 1;
                if (v94 != 0) field<u8>(registerMap, 0x0) = semantic;
                u16 v95 = field<u16>(output, 0x4);
                if (v94 != 0) semantic = (u8)(semantic + 1);
                if ((v95 & 2) != 0) field<u8>(registerMap, 0x1) = semantic;
                u16 v96 = field<u16>(output, 0x4);
                if ((v95 & 2) != 0) semantic = (u8)(semantic + 1);
                if ((v96 & 4) != 0) field<u8>(registerMap, 0x2) = semantic;
                u16 v97 = field<u16>(output, 0x4);
                if ((v96 & 4) != 0) semantic = (u8)(semantic + 1);
                if ((v97 & 8) != 0) field<u8>(registerMap, 0x3) = semantic;
            }
            outputNum2 = field<s32>(executable, 0x2C);
            outputIndex++;
            if ((u32)outputNum2 > 7) outputNum2 = 7;
        } while ((u32)outputNum2 > (u32)outputIndex);
    }
    s8 v99 = field<s8>(outputMasks, 0x9);
    s32 outputCountA = field<u8>(outputMasks, 0x8) != 0 ? 1 : 0;
    s32 outputCountB = 0;
    for (s32 pairNum = 3; pairNum != 0; pairNum--) {
        s8 v103 = field<s8>(usedRegisters, 0x2);
        usedRegisters += 2;
        if (v99 != 0) outputCountA++;
        v99 = field<s8>(usedRegisters, 0x1);
        if (v103 != 0) outputCountB++;
    }
    copy<6>(outputCommands, (void*)data_003AF0C8);
    s32 v107 = data_003AF0E4;
    s32 v108 = data_003AF0E8;
    s32 v104 = data_003AF0EC;
    s32 v105 = data_003AF0F0;
    s32 v106 = data_003AF0F4;
    field<s32>(outputCommands, 0x18) = data_003AF0E0;
    field<s32>(outputCommands, 0x1C) = v107;
    field<s32>(outputCommands, 0x20) = v108;
    field<s32>(outputCommands, 0x24) = v104;
    field<s32>(outputCommands, 0x28) = v105;
    field<s32>(outputCommands, 0x2C) = v106;
    copy<2>((void*)((s32)outputCommands + 0x30), (void*)data_003AF0F8);
    field<s32>(outputCommands, 0x0) = field<u16>(executable, 0x12);
    s32 lastOutput = outputCountA + outputCountB - 1;
    field<s32>(outputCommands, 0x8) = lastOutput;
    field<s32>(outputCommands, 0x20) = lastOutput;
    field<s32>(outputCommands, 0x30) = outputCountA + outputCountB;
    field<s32>(outputCommands, 0x28) = lastOutput;
    mBeginCommands.append(outputCommands, 0x38, v108);
    field<s32>(outputCommands, 0x34) = data_003AED34;
    field<s32>(outputCommands, 0x30) = field<s32>(outputMap, 0x0);
    mBeginCommands.append((void*)((s32)outputCommands + 0x30), 8, 0);
    mBeginCommands.append((void*)((s32)outputMap + 4), 0x18, 0);
    u8 positionMask = field<u8>(outputMasks, 0x0);
    s32 positionComponentNum = 0;
    s32 hasColor = field<u8>(outputMasks, 0x2);
    if ((positionMask & 1) != 0) positionComponentNum = 1;
    if ((positionMask & 2) != 0) positionComponentNum++;
    if ((positionMask & 4) != 0) positionComponentNum++;
    if ((positionMask & 8) != 0) positionComponentNum++;
    u8 v119 = field<u8>(outputMasks, 0x7);
    s32 hasPositionZ = positionComponentNum < 3 ? 0 : 1;
    if (v119 == 0) {
        hasQuatOrView = field<u8>(outputMasks, 0x1);
        if (hasQuatOrView == 0) goto L19A;
    }
    hasQuatOrView = 1;
L19A:;
    if (hasColor != 0) hasColor = 1;
    s32 v122 = hasPositionZ | hasColor << 1;
    s32 hasTexCoord0 = field<u8>(outputMasks, 0x3);
    if (hasTexCoord0 != 0) hasTexCoord0 = 1;
    s32 v124 = v122 | hasTexCoord0 << 8;
    s32 hasTexCoord1 = field<u8>(outputMasks, 0x5);
    if (hasTexCoord1 != 0) hasTexCoord1 = 1;
    s32 v126 = v124 | hasTexCoord1 << 9;
    s32 hasTexCoord2 = field<u8>(outputMasks, 0x6);
    if (hasTexCoord2 != 0) hasTexCoord2 = 1;
    s32 v128 = v126 | hasTexCoord2 << 0xA;
    s32 hasTexCoord0W = field<u8>(outputMasks, 0x4);
    s32 v130 = hasTexCoord0W;
    if (v130 != 0) hasTexCoord0W = 1;
    s32 outputClock = v128 | hasTexCoord0W << 16 | hasQuatOrView << 0x18;
    s32 hasTexCoord = outputClock & 0x10700;
    if (hasTexCoord != 0) hasTexCoord = 1;
    s32 v134 = data_003AF104;
    s32 v135 = data_003AF108;
    s32 v133 = data_003AF10C;
    field<s32>(outputCommands, 0x28) = data_003AF100;
    field<s32>(outputCommands, 0x2C) = v134;
    field<s32>(outputCommands, 0x30) = v135;
    field<s32>(outputCommands, 0x34) = v133;
    field<s32>(outputCommands, 0x30) = outputClock;
    field<s32>(outputCommands, 0x28) = hasTexCoord;
    mBeginCommands.append((void*)((s32)outputCommands + 0x28), 16, v134);
    mBeginCommands.append((void*)data_003AEE28, 0x90, 0);
    mVertexBufferPhysicalAddress = vertexAddress & ~0xF;
    s32 v142 = data_003AF1A8;
    s32 v143 = data_003AF1AC;
    s32 v144 = data_003AF1B0;
    s32 v145 = data_003AF1B4;
    s32 v140 = data_003AF1B8;
    s32 v141 = data_003AF1BC;
    field<s32>(outputMap, 0x0) = data_003AF1A4;
    field<s32>(outputMap, 0x4) = v142;
    field<s32>(outputMap, 0x8) = v143;
    field<s32>(outputMap, 0xC) = v144;
    field<s32>(outputMap, 0x10) = v145;
    field<s32>(outputMap, 0x14) = v140;
    field<s32>(outputMap, 0x18) = v141;
    field<s32>(outputMap, 0xC) = 0;
    field<s32>(outputMap, 0x0) = vertexBase;
    field<s32>(outputMap, 0x10) = vertexOffset;
    mEndCommands.append(outputMap, 0x1C, v143);
    mEndCommands.append((void*)data_003AF110, 0x94, 0);
    mEndCommands.append((void*)data_003AEEB8, 0x28, 0);
    field<s32>(this, 0x28) = (s32)(s32)0x80000000;
    field<s32>(this, 0x2C) = 0xF02C0;
    field<f32>(this, 0x74) = 0.0f;
    field<f32>(this, 0x78) = 0.0f;
    field<f32>(this, 0x7C) = 0.0f;
    field<f32>(this, 0x80) = 0.0f;
    field<s32>(this, 0x88) = (s32)(s32)0x80000006;
    field<s32>(this, 0x8C) = 0xF02C0;
    field<s32>(this, 0x238) = (s32)(s32)0x80000020;
    field<s32>(this, 0x23C) = 0xF02C0;
    field<s32>(this, 0x448) = (s32)(s32)0x80000040;
    field<s32>(this, 0x44C) = 0xF02C0;
}

void nw::lyt::Drawer::resetTextureUnits()
{
    u32* sCommandPointer2 = sCommandPointer;
    *sCommandPointer2 = 0;
    sCommandPointer2[1] = 0x2006F;
    sCommandPointer = &sCommandPointer2[2];
    copy<4>(&sCommandPointer2[2], (void*)data_003AED38);
    u32* sCommandPointer3 = sCommandPointer;
    sCommandPointer3[4] = 0x1000;
    sCommandPointer3[5] = 0xB0080;
    sCommandPointer = &sCommandPointer3[6];
}

void nw::lyt::Drawer::beginDraw(nw::lyt::DrawInfo* drawInfo)
{
    beginDraw((u32)0);
    nn::math::MTX44Copy((sead::Matrix44f*)((u8*)this + 0x34), &drawInfo->mProjectionMtx);
    field<s32>(this, 0x30) = field<s32>(this, 0x34);
    field<s32>(this, 0x34) = 0x13F02C1;
    memcpy(sCommandPointer, (u8*)this + 0x28, 0x60);
    sCommandPointer = &sCommandPointer[24];
}

s32 nw::lyt::Drawer::getCommandBufferSize(void* shader)
{
    s32 program = (s32)((u8*)shader + field<s32>(shader, 0x4) * 4);
    s32 codeNum = field<s32>(program, 0x14);
    s32 codeCommandNum = ((u32)codeNum >> 7) * 0x84;
    if ((codeNum & 0x7F) != 0) codeCommandNum = codeCommandNum + ((codeNum & 0x7F) + 4 & ~1);
    s32 swizzleNum = field<s32>(program, 0x1C);
    s32 swizzleCommandNum = ((u32)swizzleNum >> 7) * 0x84;
    if ((swizzleNum & 0x7F) != 0) swizzleCommandNum = swizzleCommandNum + ((swizzleNum & 0x7F) + 4 & ~1);
    return (codeCommandNum + swizzleCommandNum) * 4 + 0x3F8;
}

void nw::lyt::Drawer::endDraw(u32 flags, s32 a2, s32 a3)
{
    if (mQuadCount != 0) flush();
    if ((s32)(flags & 1) != 0) return;
    mEndCommands.addToCommandList();
}

void nw::lyt::Drawer::beginDraw(u32 flags)
{
    unk68C = 0;
    mTexCoordNum = 0;
    unk688 = 0;
    mTevMode = 6;
    mIsDefaultBlend = true;
    setTextures(NULL, false);
    if ((s32)(flags & 1) != 0) return;
    u32* sCommandPointer2 = sCommandPointer;
    *sCommandPointer2 = 0;
    sCommandPointer2[1] = 0x2006F;
    sCommandPointer = &sCommandPointer2[2];
    copy<4>(&sCommandPointer2[2], (void*)data_003AED38);
    u32* sCommandPointer3 = sCommandPointer;
    sCommandPointer3[4] = 0x1000;
    sCommandPointer3[5] = 0xB0080;
    sCommandPointer = &sCommandPointer3[6];
    mBeginCommands.addToCommandList();
}

void nw::lyt::Drawer::clear()
{
    field<s32>(this, 0x0) = (s32)data_003D922C;
    new (&mBeginCommands) nw::font::internal::CmdCache();
    new (&mEndCommands) nw::font::internal::CmdCache();
    mQuadCount = 0;
    mMtxColorCount = 0;
    mRectTexCoordCount = 0;
    mColorCount = 0;
    mIndices.mMtxIndex = 0.0f;
    mIndices.mRectIndex = 0.0f;
    mIndices.mTexCoordIndex = 0.0f;
    mIndices.mColorIndex = 0.0f;
    mQuadIndices = (nw::lyt::QuadIndices*)&unk94;
    mMtxColors = &unk244;
    mRectTexCoords = &unk454;
    mVertexColors = (f32*)((u8*)this + 0x284);
    mCommandBuffer = NULL;
    mVertexBuffer = NULL;
    mVertexBufferPhysicalAddress = 0;
    mIsColorSet = false;
}

u32* nw::lyt::getDrawQuadCommand()
{
    return (u32*)data_003AEEE0;
}

u32 nw::lyt::Drawer::calcIndexOffset(s32 indexNum)
{
    u32 vertexBufferPhysicalAddress = mVertexBufferPhysicalAddress;
    s32 indexOffset = (u32)indexNum > 16 ? (indexNum << 1) - 32 : 0;
    return (vertexBufferPhysicalAddress + indexOffset & 0xFFF) < 0xFE0 ? 0 : 32;
}
