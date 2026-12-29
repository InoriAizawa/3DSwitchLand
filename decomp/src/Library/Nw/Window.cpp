#include "Library/Nw/Window.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AlphaCompare.hpp"
#include "Library/Nw/AutoStopwatch.hpp"
#include "Library/Nw/BlendMode.hpp"
#include "Library/Nw/Color8.hpp"
#include "Library/Nw/Drawer.hpp"
#include "Library/Nw/DrawerTypes.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/LayoutTexMap.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/Material.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/ResExtUserDataList.hpp"
#include "Library/Nw/ResMaterial.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/S_003AF2F0.hpp"
#include "Library/Nw/TevStage.hpp"
#include "Library/Nw/TexCoordGen.hpp"
#include "Library/Nw/TexMap.hpp"
#include "Library/Nw/TexSrt.hpp"
#include "Library/Nw/TextureFlipInfo.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern s32 data_003AF2E8;
extern s32 data_003AF2EC;
extern S_003AF2F0* data_003AF2F0;
extern s32 data_003AF2F4;
extern u8 data_003AF308[];
extern u8 data_003AF328[];
extern u8 data_003AF348[];
extern u8 data_003AF370[];
extern u8 data_003AF390[];
extern u8 data_003AF39C[];
extern u8 data_003AF3B4[];
extern u8 data_003AF3C4[];
extern u8 data_003AF3D4[];
extern u8 data_003AF3E4[];
extern u8 data_003AF3FC[];
extern s32 data_003AF404;
extern S_003AF2F0* data_003AF408;
extern s32 data_003AF40C;
extern S_003AF2F0* data_003AF410;
extern s32 data_003AF414;
extern u8 data_003AF418[];
extern S_003AF2F0* data_003AF424;
extern S_003AF2F0* data_003AF428;
extern s32 data_003AF430;
extern u8 data_003AF434[];
extern S_003AF2F0* data_003AF478;
extern s32 data_003AF47C;
extern S_003AF2F0* data_003AF480;
extern s32 data_003AF484;
extern u8 data_003AF488[];
extern u8 data_003AF49C[];
extern u32 sTevNoTextureCommands[6];
extern S_003AF2F0* data_003F0790;
extern u32 sTevOneTextureCommands[18];
extern S_003AF2F0* data_003F07A8;
extern S_003AF2F0* data_003F07C0;
extern u32 sTevTwoTexturesCommands[22];
extern S_003AF2F0* data_003F0850;
extern S_003AF2F0* data_003F0868;
extern u8 data_003F0870[];
extern u32 sTevThreeTexturesCommands[34];
extern u8 data_003F08A8[];
extern u8 data_003F08F0[];
extern u8 data_003F08F8[];
extern s32 data_003F0920;
extern sead::Vector2f sTexCoordCenter;
extern nw::lyt::TextureFlipInfo sTextureFlipInfos[6];

void nw::lyt::calcLeftBottomTexCoord(nw::lyt::TexCoordQuad* outTexCoords, const sead::Vector2f& size, const nw::lyt::TexSize& textureSize, s32 textureFlip)
{
    f32 textureSizes[2];
    nw::lyt::TextureFlipInfo* flipInfo = &sTextureFlipInfos[textureFlip];
    u8 xIndex = flipInfo->mXIndex;
    u8 yIndex = flipInfo->mYIndex;
    f32 textureHeight = (f32)(u32)textureSize.mHeight;
    textureSizes[0] = (f32)(u32)textureSize.mWidth;
    textureSizes[1] = textureHeight;
    u8 nearX = flipInfo->mLeftBottom[xIndex];
    field<f32>(outTexCoords, xIndex * 4) = (f32)(u32)nearX;
    field<f32>(outTexCoords, xIndex * 4 + 0x10) = (f32)(u32)nearX;
    u8 nearY = flipInfo->mLeftBottom[yIndex];
    field<f32>(outTexCoords, yIndex * 4 + 0x18) = (f32)(u32)nearY;
    field<f32>(outTexCoords, yIndex * 4 + 0x10) = (f32)(u32)nearY;
    u8 startX = flipInfo->mLeftBottom[xIndex];
    f32 farX = size.x / (textureSizes[xIndex] * (f32)(flipInfo->mRightBottom[xIndex] - startX)) + (f32)(u32)startX;
    field<f32>(outTexCoords, xIndex * 4 + 0x18) = farX;
    field<f32>(outTexCoords, xIndex * 4 + 0x8) = farX;
    u8 startY = flipInfo->mLeftBottom[yIndex];
    f32 farY = size.y / (textureSizes[yIndex] * (f32)(flipInfo->mLeftTop[yIndex] - startY)) + (f32)(u32)startY;
    field<f32>(outTexCoords, yIndex * 4) = farY;
    field<f32>(outTexCoords, yIndex * 4 + 0x8) = farY;
}

void nw::lyt::calcRightBottomTexCoord(nw::lyt::TexCoordQuad* outTexCoords, const sead::Vector2f& size, const nw::lyt::TexSize& textureSize, s32 textureFlip)
{
    f32 textureSizes[2];
    nw::lyt::TextureFlipInfo* flipInfo = &sTextureFlipInfos[textureFlip];
    u8 xIndex = flipInfo->mXIndex;
    u8 yIndex = flipInfo->mYIndex;
    f32 textureHeight = (f32)(u32)textureSize.mHeight;
    textureSizes[0] = (f32)(u32)textureSize.mWidth;
    textureSizes[1] = textureHeight;
    u8 nearX = flipInfo->mRightBottom[xIndex];
    field<f32>(outTexCoords, xIndex * 4 + 0x8) = (f32)(u32)nearX;
    field<f32>(outTexCoords, xIndex * 4 + 0x18) = (f32)(u32)nearX;
    u8 nearY = flipInfo->mRightBottom[yIndex];
    field<f32>(outTexCoords, yIndex * 4 + 0x10) = (f32)(u32)nearY;
    field<f32>(outTexCoords, yIndex * 4 + 0x18) = (f32)(u32)nearY;
    u8 startX = flipInfo->mRightBottom[xIndex];
    f32 farX = size.x / (textureSizes[xIndex] * (f32)(flipInfo->mLeftBottom[xIndex] - startX)) + (f32)(u32)startX;
    field<f32>(outTexCoords, xIndex * 4 + 0x10) = farX;
    field<f32>(outTexCoords, xIndex * 4) = farX;
    u8 startY = flipInfo->mRightBottom[yIndex];
    f32 farY = size.y / (textureSizes[yIndex] * (f32)(flipInfo->mRightTop[yIndex] - startY)) + (f32)(u32)startY;
    field<f32>(outTexCoords, yIndex * 4 + 0x8) = farY;
    field<f32>(outTexCoords, yIndex * 4) = farY;
}

void nw::lyt::calcRightTopTexCoord(nw::lyt::TexCoordQuad* outTexCoords, const sead::Vector2f& size, const nw::lyt::TexSize& textureSize, s32 textureFlip)
{
    f32 textureSizes[2];
    nw::lyt::TextureFlipInfo* flipInfo = &sTextureFlipInfos[textureFlip];
    u8 xIndex = flipInfo->mXIndex;
    u8 yIndex = flipInfo->mYIndex;
    f32 textureHeight = (f32)(u32)textureSize.mHeight;
    textureSizes[0] = (f32)(u32)textureSize.mWidth;
    textureSizes[1] = textureHeight;
    u8 nearX = flipInfo->mRightTop[xIndex];
    field<f32>(outTexCoords, xIndex * 4 + 0x18) = (f32)(u32)nearX;
    field<f32>(outTexCoords, xIndex * 4 + 0x8) = (f32)(u32)nearX;
    u8 nearY = flipInfo->mRightTop[yIndex];
    field<f32>(outTexCoords, yIndex * 4) = (f32)(u32)nearY;
    field<f32>(outTexCoords, yIndex * 4 + 0x8) = (f32)(u32)nearY;
    u8 startX = flipInfo->mRightTop[xIndex];
    f32 farX = size.x / (textureSizes[xIndex] * (f32)(flipInfo->mLeftTop[xIndex] - startX)) + (f32)(u32)startX;
    field<f32>(outTexCoords, xIndex * 4) = farX;
    field<f32>(outTexCoords, xIndex * 4 + 0x10) = farX;
    u8 startY = flipInfo->mRightTop[yIndex];
    f32 farY = size.y / (textureSizes[yIndex] * (f32)(flipInfo->mRightBottom[yIndex] - startY)) + (f32)(u32)startY;
    field<f32>(outTexCoords, yIndex * 4 + 0x18) = farY;
    field<f32>(outTexCoords, yIndex * 4 + 0x10) = farY;
}

// The part of the frame's texture for the piece that begins at the left top corner, for a texture that may be flipped or turned.
void nw::lyt::calcLeftTopTexCoord(nw::lyt::TexCoordQuad* outTexCoords, const sead::Vector2f& size, const nw::lyt::TexSize& textureSize, s32 textureFlip)
{
    f32 textureSizes[2];
    nw::lyt::TextureFlipInfo* flipInfo = &sTextureFlipInfos[textureFlip];
    u8 xIndex = flipInfo->mXIndex;
    u8 yIndex = flipInfo->mYIndex;
    f32 textureHeight = (f32)(u32)textureSize.mHeight;
    textureSizes[0] = (f32)(u32)textureSize.mWidth;
    textureSizes[1] = textureHeight;
    u8 nearX = flipInfo->mLeftTop[xIndex];
    field<f32>(outTexCoords, xIndex * 4 + 0x10) = (f32)(u32)nearX;
    field<f32>(outTexCoords, xIndex * 4) = (f32)(u32)nearX;
    u8 nearY = flipInfo->mLeftTop[yIndex];
    field<f32>(outTexCoords, yIndex * 4 + 0x8) = (f32)(u32)nearY;
    field<f32>(outTexCoords, yIndex * 4) = (f32)(u32)nearY;
    u8 startX = flipInfo->mLeftTop[xIndex];
    f32 farX = size.x / (textureSizes[xIndex] * (f32)(flipInfo->mRightTop[xIndex] - startX)) + (f32)(u32)startX;
    field<f32>(outTexCoords, xIndex * 4 + 0x8) = farX;
    field<f32>(outTexCoords, xIndex * 4 + 0x18) = farX;
    u8 startY = flipInfo->mLeftTop[yIndex];
    f32 farY = size.y / (textureSizes[yIndex] * (f32)(flipInfo->mLeftBottom[yIndex] - startY)) + (f32)(u32)startY;
    field<f32>(outTexCoords, yIndex * 4 + 0x10) = farY;
    field<f32>(outTexCoords, yIndex * 4 + 0x18) = farY;
}

// Takes what was set last as a new quad and draws all of them if there is no room for more.
void nw::lyt::Drawer::addQuad()
{
    mQuadIndices[mQuadCount] = mIndices;
    s32 quadCount = (u8)(mQuadCount + 1);
    mQuadCount = quadCount;
    if ((u32)(quadCount + 1) <= 0x1A && (u32)(mMtxColorCount + 7) <= 32 && (u32)(mRectTexCoordCount + 7) <= 32) return;
    flush();
}

// Four white corners need no colors: then only the opacity is kept, in place of the colors' index.
void nw::lyt::Drawer::setVtxColors(nw::ut::Color8* colors, s32 alpha)
{
    s32 floatColors[16];
    s32 isAllWhite = 1;
    f32 alphaRate = (f32)(u32)alpha * 0.003921569f;
    for (s32 i = 0; i < 4; i++) {
        s32 packedColor = field<s32>(colors, i * 4);
        if ((s32)(packedColor << 0x18 | (0xFF & (u32)packedColor >> 8) << 16 | (0xFF & (u32)packedColor >> 16) << 8 | (u32)packedColor >> 0x18) == -1) {
            if (isAllWhite == 0) {
                s32 whiteColor = (s32)floatColors + (i << 4);
                field<f32>(whiteColor, 0x0) = 1.0f;
                field<f32>(whiteColor, 0x4) = 1.0f;
                field<f32>(whiteColor, 0x8) = 1.0f;
                field<f32>(whiteColor, 0xC) = alphaRate;
            }
        } else {
            s32 floatColor = (s32)floatColors + (i << 4);
            nw::ut::Color8* color = &colors[i];
            field<f32>(floatColor, 0x0) = (f32)(u32)colors[i].mR * 0.003921569f;
            field<f32>(floatColor, 0x4) = (f32)(u32)color->mG * 0.003921569f;
            field<f32>(floatColor, 0x8) = (f32)(u32)color->mB * 0.003921569f;
            s32 j = 0;
            field<f32>(floatColor, 0xC) = (f32)(u32)color->mA * 0.003921569f;
            for (;;) {
                s32 v5 = isAllWhite;
                s32 v6 = 0;
                if (v5 != v6) {
                    v5 = j;
                    v6 = i;
                }
                if (v5 >= v6) break;
                s32 earlierColor = (s32)floatColors + (j << 4);
                j++;
                field<f32>(earlierColor, 0x0) = 1.0f;
                field<f32>(earlierColor, 0x4) = 1.0f;
                field<f32>(earlierColor, 0x8) = 1.0f;
                field<f32>(earlierColor, 0xC) = alphaRate;
            }
            isAllWhite = 0;
            field<f32>(floatColor, 0xC) *= alphaRate;
        }
    }
    if (isAllWhite != 0) {
        mIndices.mColorIndex = alphaRate;
        return;
    }
    u8 mtxColorCount = mMtxColorCount;
    mIndices.mColorIndex = (f32)(u32)mtxColorCount;
    field<f32>(mMtxColors, mtxColorCount * 16) = field<f32>(floatColors, 0x0);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x4) = field<f32>(floatColors, 0x4);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x8) = field<f32>(floatColors, 0x8);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0xC) = field<f32>(floatColors, 0xC);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x10) = field<f32>(floatColors, 0x10);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x14) = field<f32>(floatColors, 0x14);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x18) = field<f32>(floatColors, 0x18);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x1C) = field<f32>(floatColors, 0x1C);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x20) = field<f32>(floatColors, 0x20);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x24) = field<f32>(floatColors, 0x24);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x28) = field<f32>(floatColors, 0x28);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x2C) = field<f32>(floatColors, 0x2C);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x30) = field<f32>(floatColors, 0x30);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x34) = field<f32>(floatColors, 0x34);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x38) = field<f32>(floatColors, 0x38);
    field<f32>(mMtxColors, mMtxColorCount * 16 + 0x3C) = field<f32>(floatColors, 0x3C);
    mMtxColorCount += 4;
}

void nw::lyt::Drawer::setRect(const sead::Vector2f& size, const sead::Vector2f& position)
{
    f32 y = size.y;
    S_C_003D8830_670* s_C_003D8830_670 = &mRectTexCoords[mRectTexCoordCount];
    f32 x = position.x;
    field<f32>(s_C_003D8830_670, 0x0) = size.x;
    f32 y2 = position.y;
    (f32&)s_C_003D8830_670->unk4 = y;
    u8 rectTexCoordCount = mRectTexCoordCount;
    (f32&)s_C_003D8830_670->unk8 = x;
    (f32&)s_C_003D8830_670->unkC = y2;
    mIndices.mRectIndex = (f32)(u32)rectTexCoordCount;
    mRectTexCoordCount = rectTexCoordCount + 1;
}

void nw::lyt::Drawer::setTexCoords(f32* texCoords, s32 num)
{
    if (mTexCoordNum != num) {
        if (mQuadCount != 0) flush();
        mTexCoordNum = num;
    }
    if (num != 0) {
        if (num >= 2 && mQuadCount != 0) flush();
        u8 rectTexCoordCount = mRectTexCoordCount;
        mIndices.mTexCoordIndex = (f32)(u32)rectTexCoordCount;
        memcpy(&mRectTexCoords[rectTexCoordCount], texCoords, num << 4);
        mRectTexCoordCount += num;
    }
}

// Gives the number of textures, or 6 if a quad is not a rectangle any more once it is turned.
s32 nw::lyt::Drawer::calcTexCoords(nw::lyt::Material* material, nw::lyt::TexCoordQuad* quads, f32* outTexCoords)
{
    f32 sin;
    f32 cos[9];
    s32 texCoordNum = (u32)(material->mMemoryCount << 0x1A) >> 0x1E;
    if ((u32)texCoordNum > 3) texCoordNum = 3;
    if (texCoordNum == 0) return 0;
    if ((data_003F0920 & 1) == 0 && __cxa_guard_acquire((s32*)&data_003F0920)) {
        sTexCoordCenter.x = 0.5f;
        sTexCoordCenter.y = 0.5f;
    }
    for (s32 i = 0; (u32)i < (u32)texCoordNum; i++) {
        nw::lyt::TexCoordGen* texCoordGens = material->getTexCoordGens();
        u8 source = texCoordGens[i].mSource;
        nw::lyt::TexMap* texMap = &material->mTexMaps[i];
        f32 widthRate = (f32)(u32)texMap->mWidth / (f32)(u32)texMap->mTextureWidth;
        f32 heightRate = (f32)(u32)texMap->mHeight / (f32)(u32)texMap->mTextureHeight;
        nw::lyt::TexSrt* texSrt = &material->getTexSrts()[i];
        f32 rotate = texSrt->mRotate;
        f32 scaleX = texSrt->mScale.x;
        f32 scaleY = texSrt->mScale.y;
        if (rotate == 0.0f && bits(scaleX) == 0x3F800000 && bits(scaleY) == 0x3F800000) {
            nw::lyt::TexCoordQuad* quad = &quads[source];
            f32 translateX = texSrt->mTranslate.x;
            f32* outQuad = &outTexCoords[i * 4];
            f32 translateY = texSrt->mTranslate.y;
            *outQuad = (quad->mLeftTop.x + translateX) * widthRate;
            outQuad[1] = 1.0f - (quad->mLeftTop.y + translateY) * heightRate;
            outQuad[2] = (quad->mRightBottom.x + translateX) * widthRate;
            outQuad[3] = 1.0f - (quad->mRightBottom.y + translateY) * heightRate;
            outQuad[12] = (quad->mLeftBottom.x + translateX) * widthRate;
            outQuad[13] = 1.0f - (quad->mLeftBottom.y + translateY) * heightRate;
            outQuad[14] = (quad->mRightTop.x + translateX) * widthRate;
            outQuad[15] = 1.0f - (quad->mRightTop.y + translateY) * heightRate;
        } else {
            nw::math::SinCosFIdx(&sin, (f32*)cos, rotate * 0.7111111f);
            f32 centerX = sTexCoordCenter.x;
            f32 cosValue = cos[0];
            f32 sinValue = sin;
            nw::lyt::TexCoordQuad* quad2 = &quads[source];
            f32 offsetU = (centerX + texSrt->mTranslate.x) * widthRate;
            f32 centerY = sTexCoordCenter.y;
            f32 uPerX = cosValue * scaleX * widthRate;
            f32 left = quad2->mLeftTop.x - centerX;
            f32 vPerX = sinValue * scaleX * heightRate;
            f32 uPerY = -sinValue * scaleY * widthRate;
            f32 top = quad2->mLeftTop.y - centerY;
            f32 right = quad2->mRightBottom.x - centerX;
            f32 vPerY = cosValue * scaleY * heightRate;
            f32 bottom = quad2->mRightBottom.y - centerY;
            f32* outQuad2 = &outTexCoords[i * 4];
            f32 offsetV = (centerY + texSrt->mTranslate.y) * heightRate;
            cos[7] = uPerX * left + uPerY * top + offsetU;
            cos[8] = vPerX * left + vPerY * top + offsetV;
            f32 x19 = cos[7];
            f32 x20 = cos[8];
            cos[5] = uPerX * right + uPerY * bottom + offsetU;
            cos[6] = vPerX * right + vPerY * bottom + offsetV;
            f32 x21 = cos[5];
            f32 x22 = cos[6];
            *outQuad2 = x19;
            outQuad2[1] = 1.0f - x20;
            outQuad2[2] = x21;
            outQuad2[3] = 1.0f - x22;
            f32 centerX2 = sTexCoordCenter.x;
            f32 centerY2 = sTexCoordCenter.y;
            f32 left2 = quad2->mLeftBottom.x - centerX2;
            f32 right2 = quad2->mRightTop.x - centerX2;
            f32 top2 = quad2->mRightTop.y - centerY2;
            f32 bottom2 = quad2->mLeftBottom.y - centerY2;
            cos[3] = uPerX * left2 + uPerY * bottom2 + offsetU;
            cos[4] = vPerX * left2 + vPerY * bottom2 + offsetV;
            f32 x28 = cos[3];
            f32 x29 = cos[4];
            cos[1] = uPerX * right2 + uPerY * top2 + offsetU;
            cos[2] = vPerX * right2 + vPerY * top2 + offsetV;
            f32 x30 = cos[1];
            f32 x31 = cos[2];
            outQuad2[12] = x28;
            outQuad2[13] = 1.0f - x29;
            outQuad2[14] = x30;
            outQuad2[15] = 1.0f - x31;
        }
    }
    s32 oddNum = texCoordNum != 0 ? texCoordNum & 1 : texCoordNum;
    for (s32 j = 0; j < oddNum; j++) {
        f32* quadToCheck = &outTexCoords[j * 4];
        if (*quadToCheck != quadToCheck[12] || quadToCheck[2] != quadToCheck[14] || quadToCheck[1] != quadToCheck[15] || quadToCheck[3] != quadToCheck[13]) return 6;
    }
    while ((u32)oddNum < (u32)texCoordNum) {
        f32* pairToCheck = &outTexCoords[oddNum * 4];
        if (*pairToCheck != pairToCheck[12] || pairToCheck[2] != pairToCheck[14] || pairToCheck[1] != pairToCheck[15] || pairToCheck[3] != pairToCheck[13] || pairToCheck[4] != pairToCheck[16] || pairToCheck[6] != pairToCheck[18] || pairToCheck[5] != pairToCheck[19] || pairToCheck[7] != pairToCheck[17]) return 6;
        oddNum += 2;
    }
    return (u8)texCoordNum;
}

void nw::lyt::Drawer::setMaterial(nw::lyt::Material* material)
{
    s32 color83[1];
    s32 color82[1];
    s32 color8[1];
    s32 compareFuncs[8];
    s32 tevMode2;
    if ((material->mFlags & 2) == 0) {
        s32 isDepthColorMaskSet = 0;
        if ((material->mMemoryCapacity & 0x200) == 0) {
            if (mIsAlphaTest) {
                if (mQuadCount != 0) flush();
                mIsAlphaTest = false;
                u32* sCommandPointer2 = sCommandPointer;
                sCommandPointer2[3] = 0x104;
                sCommandPointer2[2] = 0;
                *sCommandPointer2 = 1;
                sCommandPointer2[1] = 0x111;
                isDepthColorMaskSet = 1;
                sCommandPointer = &sCommandPointer2[4];
            }
        } else {
            if (mQuadCount != 0) flush();
            mIsAlphaTest = true;
            u32* sCommandPointer3 = sCommandPointer;
            isDepthColorMaskSet = 1;
            *sCommandPointer3 = 1;
            sCommandPointer3[1] = 0x111;
            sCommandPointer = &sCommandPointer3[2];
            nw::lyt::AlphaCompare* alphaCompare = material->getAlphaCompare();
            f32 reference = 0.5f + alphaCompare->mReference * 255.0f;
            copy<5>(compareFuncs, (void*)data_003AF488);
            copy<3>(&compareFuncs[5], (void*)data_003AF49C);
            u32* sCommandPointer4 = sCommandPointer;
            *sCommandPointer4 = compareFuncs[alphaCompare->mFunc] << 4 | (u8)toUInt(reference) << 8 | 1;
            sCommandPointer4[1] = 0xF0104;
            sCommandPointer = &sCommandPointer4[2];
        }
        if ((material->mMemoryCapacity & 0x400) == 0) {
            if (!mIsDefaultBlend) {
                if (mQuadCount != 0) flush();
                mIsDefaultBlend = true;
                if (isDepthColorMaskSet == 0) {
                    u32* sCommandPointer5 = sCommandPointer;
                    sCommandPointer5[1] = 0x111;
                    *sCommandPointer5 = 1;
                    sCommandPointer = &sCommandPointer5[2];
                }
                s32 v8 = data_003AF2EC;
                S_003AF2F0* s_003AF2F0 = data_003AF2F0;
                s32 v9 = data_003AF2F4;
                compareFuncs[4] = data_003AF2E8;
                compareFuncs[5] = v8;
                s32 compareFuncs2 = compareFuncs[5];
                u32* sCommandPointer6 = sCommandPointer;
                *sCommandPointer6 = compareFuncs[4];
                sCommandPointer6[1] = compareFuncs2;
                sCommandPointer6[2] = (s32)s_003AF2F0;
                sCommandPointer6[3] = v9;
                sCommandPointer = &sCommandPointer[4];
            }
        } else {
            if (mQuadCount != 0) flush();
            mIsDefaultBlend = false;
            if (isDepthColorMaskSet == 0) {
                u32* sCommandPointer7 = sCommandPointer;
                sCommandPointer7[1] = 0x111;
                *sCommandPointer7 = 1;
                sCommandPointer = &sCommandPointer7[2];
            }
            setBlendMode(material);
        }
        s32 memoryCount = material->mMemoryCount;
        if ((memoryCount & 0x1C0) == 0) {
            if ((memoryCount & 3) == 0) {
                field<s32>(((nw::ut::Color8*)color8), 0x0) = field<s32>(material, 0x14);
                if (mTevMode == 0) {
                    u32 v15 = ((nw::ut::Color8*)&data_003F0790)->toU32();
                    if ((s32)v15 == (s32)((nw::ut::Color8*)color8)->toU32()) return;
                    if (mQuadCount != 0) flush();
                    s32 v19 = field<s32>(((nw::ut::Color8*)color8), 0x0);
                    data_003F0790 = (S_003AF2F0*)v19;
                    u32* sCommandPointer8 = sCommandPointer;
                    *sCommandPointer8 = v19;
                    sCommandPointer8[1] = 0xF00FB;
                    sCommandPointer = &sCommandPointer8[2];
                    return;
                }
                if (mQuadCount != 0) flush();
                data_003F0790 = (S_003AF2F0*)field<s32>(((nw::ut::Color8*)color8), 0x0);
                tevMode2 = 0;
                copy<6>(sCommandPointer, (void*)sTevNoTextureCommands);
                sCommandPointer = &sCommandPointer[6];
            } else {
                if ((memoryCount & 3) == 1) {
                    field<s32>(((nw::ut::Color8*)color83), 0x0) = field<s32>(material, 0x14);
                    field<s32>(((nw::ut::Color8*)color82), 0x0) = field<s32>(material, 0x10);
                    if (mTevMode != 1) {
                        if (mQuadCount != 0) flush();
                        data_003F07A8 = (S_003AF2F0*)field<s32>(((nw::ut::Color8*)color82), 0x0);
                        data_003F07C0 = (S_003AF2F0*)field<s32>(((nw::ut::Color8*)color83), 0x0);
                        memcpy(sCommandPointer, (void*)sTevOneTextureCommands, 0x48);
                        sCommandPointer = &sCommandPointer[18];
                        mTevMode = 1;
                        return;
                    }
                    u32 v24 = ((nw::ut::Color8*)&data_003F07A8)->toU32();
                    if ((s32)v24 == (s32)((nw::ut::Color8*)color82)->toU32()) {
                        u32 v27 = ((nw::ut::Color8*)&data_003F07C0)->toU32();
                        if ((s32)v27 == (s32)((nw::ut::Color8*)color83)->toU32()) return;
                    }
                    if (mQuadCount != 0) flush();
                    s32 v31 = field<s32>(((nw::ut::Color8*)color82), 0x0);
                    data_003F07A8 = (S_003AF2F0*)v31;
                    data_003F07C0 = (S_003AF2F0*)field<s32>(((nw::ut::Color8*)color83), 0x0);
                    u32* sCommandPointer9 = sCommandPointer;
                    *sCommandPointer9 = v31;
                    sCommandPointer9[1] = 0xF00DB;
                    S_003AF2F0* s_003AF2F02 = data_003F07C0;
                    sCommandPointer9[3] = 0xF00F3;
                    sCommandPointer9[2] = (s32)s_003AF2F02;
                    sCommandPointer = &sCommandPointer9[4];
                    return;
                }
                if ((memoryCount & 3) == 2) {
                    if (mQuadCount != 0) flush();
                    setTevTwoTextures(material);
                    tevMode2 = 2;
                } else {
                    if ((memoryCount & 3) != 3) return;
                    if (mQuadCount != 0) flush();
                    setTevThreeTextures(material);
                    tevMode2 = 3;
                }
            }
        } else {
            if (mQuadCount != 0) flush();
            setTevStages(material);
            tevMode2 = 5;
        }
        mTevMode = tevMode2;
        return;
    }
    u8 tevMode = mTevMode;
    if (tevMode != 0 && tevMode != 1 && mQuadCount != 0) flush();
}

void nw::lyt::Drawer::setBlendMode(nw::lyt::Material* material)
{
    s32 b68[3];
    s32 b5c[17];
    nw::lyt::BlendMode* blendMode = material->getBlendMode();
    if (blendMode->mBlendOp != 0) {
        copy<4>((void*)((s32)b5c + 0x34), (void*)data_003AF3D4);
        copy<6>((void*)((s32)b5c + 0x14), (void*)data_003AF3E4);
        copy<2>((void*)((s32)b5c + 0x2C), (void*)data_003AF3FC);
        S_003AF2F0* s_003AF2F02 = data_003AF408;
        s32 v2 = data_003AF40C;
        S_003AF2F0* s_003AF2F0 = data_003AF410;
        s32 v = data_003AF414;
        b68[0] = data_003AF404;
        b68[1] = (s32)s_003AF2F02;
        b68[2] = v2;
        field<s32>(b5c, 0x0) = (s32)s_003AF2F0;
        field<s32>(b5c, 0x4) = v;
        copy<3>((void*)((s32)b5c + 8), (void*)data_003AF418);
        s32 blendOp = field<s32>(b5c, blendMode->mBlendOp * 4 + 0x34);
        s32 dstFactor = b68[blendMode->mDstFactor];
        s32 srcFactor = field<s32>(b5c, blendMode->mSrcFactor * 4 + 0x14);
        S_003AF2F0* s_003AF2F03 = data_003AF428;
        s32 v6 = data_003AF430;
        u32* sCommandPointer2 = sCommandPointer;
        *sCommandPointer2 = (s32)data_003AF424;
        sCommandPointer2[1] = (s32)s_003AF2F03;
        sCommandPointer2[2] = blendOp | blendOp << 8 | (srcFactor << 16 | dstFactor << 0x14) | srcFactor << 0x18 | dstFactor << 0x1C;
        sCommandPointer2[3] = v6;
        sCommandPointer = &sCommandPointer[4];
        return;
    }
    if (blendMode->mLogicOp == 0) {
        copy<4>((void*)((s32)b5c + 0x34), (void*)data_003AF3C4);
        copy<4>(sCommandPointer, (void*)((s32)b5c + 0x34));
        sCommandPointer = &sCommandPointer[4];
        return;
    }
    memcpy(b5c, (void*)data_003AF434, 0x44);
    S_003AF2F0* s_003AF2F04 = data_003AF480;
    s32 v8 = data_003AF484;
    S_003AF2F0* s_003AF2F05 = data_003AF478;
    b68[0] = data_003AF47C;
    b68[1] = (s32)s_003AF2F04;
    b68[2] = v8;
    b68[1] = field<s32>(b5c, blendMode->mLogicOp * 4);
    s32 v9 = b68[0];
    s32 v10 = b68[1];
    s32 v11 = b68[2];
    u32* sCommandPointer3 = sCommandPointer;
    *sCommandPointer3 = (s32)s_003AF2F05;
    sCommandPointer3[1] = v9;
    sCommandPointer3[2] = v10;
    sCommandPointer3[3] = v11;
    sCommandPointer = &sCommandPointer[4];
}

void nw::lyt::Drawer::setTevTwoTextures(nw::lyt::Material* material)
{
    s32 bufferColor[1];
    s32 stageColor2[1];
    s32 stageColor[1];
    u32* commandEnd;
    s32 v = field<s32>(material, 0x28);
    field<s32>(((nw::ut::Color8*)stageColor), 0x0) = v;
    s32 v2 = field<s32>(material, 0x14);
    field<s32>(((nw::ut::Color8*)stageColor2), 0x0) = v2;
    s32 v3 = field<s32>(material, 0x10);
    field<s32>(((nw::ut::Color8*)bufferColor), 0x0) = v3;
    if (mTevMode == 2) {
        u32 v5 = ((nw::ut::Color8*)&data_003F0850)->toU32();
        if ((s32)v5 == (s32)((nw::ut::Color8*)stageColor)->toU32()) {
            u32 v8 = ((nw::ut::Color8*)&data_003F0868)->toU32();
            if ((s32)v8 == (s32)((nw::ut::Color8*)stageColor2)->toU32()) {
                u32 v11 = ((nw::ut::Color8*)data_003F0870)->toU32();
                if ((s32)v11 == (s32)((nw::ut::Color8*)bufferColor)->toU32()) return;
            }
        }
        s32 v13 = field<s32>(((nw::ut::Color8*)stageColor), 0x0);
        data_003F0850 = (S_003AF2F0*)v13;
        data_003F0868 = (S_003AF2F0*)field<s32>(((nw::ut::Color8*)stageColor2), 0x0);
        (s32&)data_003F0870 = field<s32>(((nw::ut::Color8*)bufferColor), 0x0);
        u32* sCommandPointer2 = sCommandPointer;
        *sCommandPointer2 = v13;
        sCommandPointer2[1] = 0xF00DB;
        sCommandPointer2[2] = (s32)data_003F0868;
        sCommandPointer2[3] = 0xF00F3;
        sCommandPointer2[4] = (s32&)data_003F0870;
        sCommandPointer2[5] = 0xF00FD;
        commandEnd = &sCommandPointer2[6];
    } else {
        data_003F0850 = (S_003AF2F0*)v;
        data_003F0868 = (S_003AF2F0*)v2;
        (s32&)data_003F0870 = v3;
        memcpy(sCommandPointer, (void*)sTevTwoTexturesCommands, 0x58);
        commandEnd = &sCommandPointer[22];
    }
    sCommandPointer = commandEnd;
}

void nw::lyt::Drawer::setTevThreeTextures(nw::lyt::Material* material)
{
    s32 bufferColor[1];
    s32 stageColor2[1];
    s32 stageColor[1];
    u32* commandEnd;
    s32 v = field<s32>(material, 0x28);
    field<s32>(((nw::ut::Color8*)stageColor), 0x0) = v;
    s32 v2 = field<s32>(material, 0x14);
    field<s32>(((nw::ut::Color8*)stageColor2), 0x0) = v2;
    s32 v3 = field<s32>(material, 0x10);
    field<s32>(((nw::ut::Color8*)bufferColor), 0x0) = v3;
    if (mTevMode == 3) {
        u32 v5 = ((nw::ut::Color8*)data_003F08A8)->toU32();
        if ((s32)v5 == (s32)((nw::ut::Color8*)stageColor)->toU32()) {
            u32 v8 = ((nw::ut::Color8*)data_003F08F0)->toU32();
            if ((s32)v8 == (s32)((nw::ut::Color8*)stageColor2)->toU32()) {
                u32 v11 = ((nw::ut::Color8*)data_003F08F8)->toU32();
                if ((s32)v11 == (s32)((nw::ut::Color8*)bufferColor)->toU32()) return;
            }
        }
        s32 v13 = field<s32>(((nw::ut::Color8*)stageColor), 0x0);
        sTevThreeTexturesCommands[4] = v13;
        sTevThreeTexturesCommands[10] = v13;
        sTevThreeTexturesCommands[16] = v13;
        sTevThreeTexturesCommands[22] = field<s32>(((nw::ut::Color8*)stageColor2), 0x0);
        sTevThreeTexturesCommands[24] = field<s32>(((nw::ut::Color8*)bufferColor), 0x0);
        u32* sCommandPointer2 = sCommandPointer;
        *sCommandPointer2 = v13;
        sCommandPointer2[1] = 0xF00CB;
        u32 sTevThreeTexturesCommands2 = sTevThreeTexturesCommands[10];
        sCommandPointer2[3] = 0xF00D3;
        sCommandPointer2[2] = sTevThreeTexturesCommands2;
        u32 sTevThreeTexturesCommands3 = sTevThreeTexturesCommands[16];
        sCommandPointer2[5] = 0xF00DB;
        sCommandPointer2[4] = sTevThreeTexturesCommands3;
        u32 sTevThreeTexturesCommands4 = sTevThreeTexturesCommands[22];
        sCommandPointer2[7] = 0xF00F3;
        sCommandPointer2[6] = sTevThreeTexturesCommands4;
        u32 sTevThreeTexturesCommands5 = sTevThreeTexturesCommands[24];
        sCommandPointer2[9] = 0xF00FD;
        commandEnd = &sCommandPointer2[10];
        sCommandPointer2[8] = sTevThreeTexturesCommands5;
    } else {
        sTevThreeTexturesCommands[4] = v;
        sTevThreeTexturesCommands[10] = v;
        sTevThreeTexturesCommands[16] = v;
        sTevThreeTexturesCommands[22] = v2;
        sTevThreeTexturesCommands[24] = v3;
        memcpy(sCommandPointer, (void*)sTevThreeTexturesCommands, 0x88);
        commandEnd = &sCommandPointer[34];
    }
    sCommandPointer = commandEnd;
}

void nw::lyt::Drawer::setTevStages(nw::lyt::Material* material)
{
    s32 stageRegisters[6];
    s32 scales[3];
    s32 alphaOperands[8];
    s32 colorOperands[10];
    s32 combineModes[8];
    s32 sources[9];
    copy<8>(sources, (void*)data_003AF308);
    u32* sCommandPointer2 = (u32*)combineModes;
    copy<8>(combineModes, (void*)data_003AF328);
    copy<10>(colorOperands, (void*)data_003AF348);
    s32 v = (s32)alphaOperands;
    copy<8>(alphaOperands, (void*)data_003AF370);
    copy<3>(scales, (void*)data_003AF390);
    s32 i = 0;
    copy<6>(stageRegisters, (void*)data_003AF39C);
    s32 bufferUpdateFlags = 0;
    s32 stageNum = (u32)(material->mMemoryCount << 0x17) >> 0x1D;
    if ((u32)stageNum >= 6) stageNum = 6;
    s32 stageNum2 = stageNum;
    if (stageNum != 0) {
        sources[8] = 6 - stageNum;
        do {
            nw::lyt::TevStage* tevStage = &material->getTevStages()[i];
            u32 constColorSelection = tevStage->mConstColorSelection;
            s32 colorConstant = (s32)((u8*)material + (constColorSelection & 0xF) * 4);
            s32 constantColor = (((field<u8>(colorConstant, 0x10) | (s32)sCommandPointer2 & ~0xFF) & ~0xFF00 | field<u8>(colorConstant, 0x11) << 8 & 0xFF00) & ~0xFF0000 | field<u8>(colorConstant, 0x12) << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(colorConstant, 0x13) << 0x18;
            s32 alphaConstant = (s32)((u8*)material + ((constColorSelection & 0xF0) >> 2));
            s32 constantAlpha = (((field<u8>(alphaConstant, 0x10) | v & ~0xFF) & ~0xFF00 | field<u8>(alphaConstant, 0x11) << 8 & 0xFF00) & ~0xFF0000 | field<u8>(alphaConstant, 0x12) << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(alphaConstant, 0x13) << 0x18;
            s32 stageNo = sources[8] + i;
            if (i == 0) {
                u32 colorCombine = tevStage->mColorCombine;
                s32 isPreviousUnused = (s32)(colorCombine & 0xF) != 4 && (s32)(colorCombine << 0x18 >> 0x1C) != 4 && (s32)(colorCombine << 0x14 >> 0x1C) != 4 ? 1 : 0;
                if (isPreviousUnused == 0) {
                    u32 alphaCombine = tevStage->mAlphaCombine;
                    if ((s32)(alphaCombine & 0xF) == 4 || (s32)(alphaCombine << 0x18 >> 0x1C) == 4 || (s32)(alphaCombine << 0x14 >> 0x1C) == 4) goto L87;
                }
                s32 j = 1;
                if (stageNo >= 1) {
                    do {
                        u32* sCommandPointer3 = sCommandPointer;
                        *sCommandPointer3 = 0xEEF0EEF;
                        s32 stageRegisters2 = stageRegisters[j];
                        j++;
                        sCommandPointer3[1] = stageRegisters2 | (s32)0x804F0000;
                        sCommandPointer = &sCommandPointer3[2];
                        copy<4>(&sCommandPointer3[2], (void*)data_003AF3B4);
                        sCommandPointer = &sCommandPointer[4];
                    } while (j <= stageNo);
                }
                stageNo = 0;
            }
        L87:;
            if ((u32)(i - 1) <= 3) {
                u32 alphaCombine2 = tevStage->mAlphaCombine;
                s32 v11 = stageNo + 7;
                s32 v12 = tevStage->mColorCombine & 0x40000000;
                if (v12 != 0) v12 = 1;
                s32 v13 = lsl(v12, v11);
                s32 v14 = alphaCombine2 & 0x40000000;
                s32 v15 = stageNo + 0xB;
                if (v14 != 0) v14 = 1;
                bufferUpdateFlags = v13 | lsl(v14, v15) | bufferUpdateFlags;
            }
            u32 colorCombine2 = tevStage->mColorCombine;
            u32 alphaCombine3 = tevStage->mAlphaCombine;
            u32 colorCombine3 = tevStage->mColorCombine;
            u32 alphaCombine4 = tevStage->mAlphaCombine;
            i++;
            sCommandPointer2 = sCommandPointer;
            s32 header = stageRegisters[stageNo] | (s32)0x804F0000;
            s32 operands = colorOperands[(0xF & colorCombine3 >> 0xC)] | colorOperands[(0xF & colorCombine3 >> 16)] << 4 | (colorOperands[(0xF & colorCombine3 >> 0x14)] << 8 | alphaOperands[(0xF & alphaCombine4 >> 0xC)] << 0xC) | alphaOperands[(0xF & alphaCombine4 >> 16)] << 16 | alphaOperands[(0xF & alphaCombine4 >> 0x14)] << 0x14;
            s32 combine = combineModes[(0xF & tevStage->mColorCombine >> 0x18)] | combineModes[(0xF & tevStage->mAlphaCombine >> 0x18)] << 16;
            v = constantColor & 0xFFFFFF | (u32)constantAlpha >> 0x18 << 0x18;
            s32 scale = scales[(3 & tevStage->mColorCombine >> 0x1C)] | scales[(3 & tevStage->mAlphaCombine >> 0x1C)] << 16;
            *sCommandPointer2 = sources[(colorCombine2 & 0xF)] | sources[(0xF & colorCombine2 >> 4)] << 4 | (sources[(0xF & colorCombine2 >> 8)] << 8 | sources[(alphaCombine3 & 0xF)] << 16) | sources[(0xF & alphaCombine3 >> 4)] << 0x14 | sources[(0xF & alphaCombine3 >> 8)] << 0x18;
            sCommandPointer2[1] = header;
            sCommandPointer2[2] = operands;
            sCommandPointer2[3] = combine;
            sCommandPointer2[4] = v;
            sCommandPointer2[5] = scale;
            sCommandPointer = &sCommandPointer[6];
        } while ((u32)i < (u32)stageNum2);
    }
    s32 bufferColor = field<s32>(material, 0x10);
    u32* sCommandPointer4 = sCommandPointer;
    *sCommandPointer4 = bufferColor & 0xFFFFFF | (u32)bufferColor >> 0x18 << 0x18;
    sCommandPointer4[1] = 0xF00FD;
    sCommandPointer4[2] = bufferUpdateFlags;
    sCommandPointer4[3] = 0x200E0;
    sCommandPointer = &sCommandPointer4[4];
}

void nw::lyt::Drawer::setMtx(const sead::Matrix34f& mtx)
{
    nn::math::MTX34Copy((sead::Matrix34f*)((u8*)mMtxColors + mMtxColorCount * 16), (sead::Matrix34f*)&mtx);
    u8 mtxColorCount = mMtxColorCount;
    mIndices.mMtxIndex = (f32)(u32)mtxColorCount;
    mMtxColorCount = mtxColorCount + 3;
}

nw::lyt::Material* nw::lyt::Window::findMaterialByName(const char* name, bool isRecursive)
{
    nw::lyt::Material* foundMaterial;
    s32 v5;
    nw::lyt::Material* material = mMaterial;
    if (!material || !nw::lyt::equalsMaterialName(&material->mName[0], name)) {
        s32 i = 0;
        if (mFrameNum > 0) {
            for (;;) {
                bool isFound = nw::lyt::equalsMaterialName(&mFrames[i].mMaterial->mName[0], name);
                if (isFound) break;
                i++;
                if (mFrameNum <= i) goto L22;
            }
            foundMaterial = mFrames[i].mMaterial;
            return foundMaterial;
        }
    L22:;
        if (isRecursive) {
            nw::ut::internal::LinkListNode* next = mChildren.mNode.mNext;
            s32 v3 = next != &mChildren.mNode ? 0 : 1;
            if ((v3 ^ 1) != 0) {
                do {
                    foundMaterial = (nw::lyt::Material*)vcall<s32>(((u8*)next + -0x4), 0x30, (s32)name, isRecursive);
                    if (foundMaterial) return foundMaterial;
                    next = next->mNext;
                    v5 = next != &mChildren.mNode ? 0 : 1;
                } while ((v5 ^ 1) != 0);
            }
        }
        return NULL;
    }
    foundMaterial = mMaterial;
    return foundMaterial;
}

void nw::lyt::Window::setVtxColorElement(s32 index, u8 value)
{
    field<u8>(this, (index & ~3) + (index & 3) + 0x148) = value;
}

nw::lyt::Window::Window(nw::lyt::ResWindow* resWindow, nw::lyt::ResBlockSet* blockSet)
    : nw::lyt::Pane((nw::lyt::ResPane*)resWindow)
{
    nw::lyt::ResBlockSet resBlockSet2;
    nw::lyt::ResBlockSet resBlockSet;
    s32 content = (s32)((u8*)resWindow + resWindow->mContentOffset);
    s32 texCoordNum = field<u8>(content, 0x12);
    if ((u32)texCoordNum > 3) texCoordNum = 3;
    if (texCoordNum != 0) mTexCoordAry.reserve(texCoordNum);
    field<u8>(this, 0xD2) = 0;
    mContentInflation = resWindow->mContentInflation;
    s32 materialOffsets = (s32)((u8*)blockSet->mMaterialList + 0xC);
    s32 colorIndex = 0;
    do {
        s32 resColor = content + (colorIndex << 2);
        s32 v11 = (0 & ~0xFF | field<u8>(resColor, 0x0)) & ~0xFF00;
        s32 v12 = (s32)((u8*)this + colorIndex * 4);
        colorIndex++;
        field<s32>(v12, 0x148) = ((field<u8>(resColor, 0x1) << 8 & 0xFF00 | v11) & ~0xFF0000 | field<u8>(resColor, 0x2) << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(resColor, 0x3) << 0x18;
    } while (colorIndex < 4);
    if (texCoordNum != 0 && mTexCoordAry.mCapacity != 0) mTexCoordAry.copy((void*)(content + 0x14), texCoordNum);
    nw::lyt::ResMaterial* resMaterial = (nw::lyt::ResMaterial*)((u8*)blockSet->mMaterialList + field<s32>(materialOffsets, field<u16>(content, 0x10) * 4));
    resBlockSet2 = *blockSet;
    void* material = nw::lyt::allocMemory(0x50, 4);
    if (material) new (material) nw::lyt::Material(resMaterial, &resBlockSet2);
    mMaterial = (nw::lyt::Material*)material;
    mFrameNum = 0;
    mFrames = NULL;
    u8 frameNum = resWindow->mFrameNum;
    if (frameNum != 0) {
        void* frameMemory = nw::lyt::allocMemory(frameNum << 3, 4);
        if (!frameMemory) {
            frameMemory = NULL;
        } else {
            s32 i = 0;
            if (frameNum != 0) {
                do {
                    s32 newFrame = (s32)((u8*)frameMemory + i * 8);
                    s32 v17 = i << 3;
                    i++;
                    if ((s32)((u8*)frameMemory + v17) != 0) {
                        field<u8>(newFrame, 0x0) = 0;
                        field<s32>(newFrame, 0x4) = 0;
                    }
                } while ((u32)i < frameNum);
            }
        }
        mFrames = (nw::lyt::WindowFrame*)frameMemory;
        if (frameMemory) mFrameNum = frameNum;
        s32 j = 0;
        s32 frameOffsets = (s32)((u8*)resWindow + resWindow->mFrameTableOffset);
        if (mFrameNum > 0) {
            do {
                s32 resFrame = (s32)((u8*)resWindow + field<s32>(frameOffsets, j * 4));
                mFrames[j].mTextureFlip = field<u8>(resFrame, 0x2);
                nw::lyt::ResMaterial* resMaterial2 = (nw::lyt::ResMaterial*)((u8*)blockSet->mMaterialList + field<s32>(materialOffsets, field<u16>(resFrame, 0x0) * 4));
                resBlockSet = *blockSet;
                void* frameMaterial = nw::lyt::allocMemory(0x50, 4);
                if (frameMaterial) new (frameMaterial) nw::lyt::Material(resMaterial2, &resBlockSet);
                s32 v23 = (j << 3) + 4;
                j++;
                field<s32>(mFrames, v23) = (s32)frameMaterial;
            } while (mFrameNum > j);
        }
    }
}

nw::lyt::Material* nw::lyt::Window::getMaterial(s32 index)
{
    if (index == 0) return mMaterial;
    s32 v = (u8)(index - 1);
    if (mFrameNum > (u32)v) return mFrames[v].mMaterial;
    return NULL;
}

// Left, right, top and bottom.
F4 nw::lyt::Window::getFrameSize(s32 frameNum, nw::lyt::WindowFrame* frames)
{
    f32 left = 0.0f;
    f32 x2 = 0.0f;
    f32 x3 = 0.0f;
    f32 bottom = 0.0f;
    if (frameNum == 1) {
        nw::lyt::Material* material = frames->mMaterial;
        if (material && (material->mMemoryCount & 3) != 0) {
            nw::lyt::TexMap* texMaps = material->mTexMaps;
            s32 textureSize = (u16)(texMaps->mWidth | (s32)frames >> 16 << 16) | texMaps->mHeight << 16;
            left = (f32)(u32)(u16)textureSize;
            x3 = (f32)(u32)((u32)textureSize >> 16);
            x2 = (f32)(u32)(u16)textureSize;
            bottom = (f32)(u32)((u32)textureSize >> 16);
        }
    } else if (frameNum == 4 || frameNum == 8) {
        nw::lyt::Material* leftTopMaterial = frames->mMaterial;
        if (leftTopMaterial && (leftTopMaterial->mMemoryCount & 3) != 0) x3 = (f32)(u32)leftTopMaterial->mTexMaps->mHeight;
        s32 rightTopMaterial = field<s32>(frames, 0xC);
        if (rightTopMaterial != 0 && (field<s32>(rightTopMaterial, 0x30) & 3) != 0) x2 = (f32)(u32)field<u16>(field<s32>(rightTopMaterial, 0x34), 0x8);
        s32 rightBottomMaterial = field<s32>(frames, 0x1C);
        if (rightBottomMaterial != 0 && (field<s32>(rightBottomMaterial, 0x30) & 3) != 0) bottom = (f32)(u32)field<u16>(field<s32>(rightBottomMaterial, 0x34), 0xA);
        s32 leftBottomMaterial = field<s32>(frames, 0x14);
        if (leftBottomMaterial != 0 && (field<s32>(leftBottomMaterial, 0x30) & 3) != 0) left = (f32)(u32)field<u16>(field<s32>(leftBottomMaterial, 0x34), 0x8);
    }
    return pack(left, x2, x3, bottom);
}

u8 nw::lyt::Window::getMaterialNum()
{
    return (u8)(mFrameNum + 1);
}

nw::ut::internal::RuntimeTypeInfo* nw::lyt::Window::getRuntimeTypeInfo()
{
    return &sWindowTypeInfo;
}

void nw::lyt::Window::drawSelf(nw::lyt::DrawInfo* drawInfo, nw::lyt::Drawer* drawer)
{
    s32 contentPos[42];
    nw::lyt::Material* material;
    f32 y;
    F4 q1;
    F2 q2;
    q1 = getFrameSize(mFrameNum, mFrames);
    f32 left = q1.v[0];
    f32 right = q1.v[1];
    f32 top = q1.v[2];
    f32 bottom2 = q1.v[3];
    q2 = getVtxPos();
    f32 leftX = q2.v[0];
    f32 topY = q2.v[1];
    field<f32>(contentPos, 0xA0) = leftX;
    field<f32>(contentPos, 0xA4) = topY;
    drawer->setMaterial(mMaterial);
    drawer->setTextures(mMaterial, true);
    u8 isTexCoordReady = field<u8>(this, 0xD2);
    if (isTexCoordReady != 0) {
        s32 isMaterialUpdated = mMaterial->mFlags & 4;
        if (isMaterialUpdated != 0) isMaterialUpdated = 1;
        if ((isMaterialUpdated ^ 1) == 0) goto L2F;
    }
    mTexCoordNum = drawer->calcTexCoords(mMaterial, mTexCoordAry.mTexCoords, &mTexCoords[0]);
    field<u8>(this, 0xD2) = 1;
    material = mMaterial;
    material->mFlags = material->mFlags & 0xFB | 4;
L2F:;
    drawer->setTexCoords(&mTexCoords[0], mTexCoordNum);
    drawer->setMtx(mGlobalMtx);
    f32 contentHeight = mSize.y - top + mContentInflation.mTop;
    f32 bottom = mContentInflation.mBottom;
    field<f32>(contentPos, 0x8) = mSize.x - left + mContentInflation.mLeft - right + mContentInflation.mRight;
    field<f32>(contentPos, 0xC) = contentHeight - bottom2 + bottom;
    f32 contentTop = topY - top + mContentInflation.mTop;
    field<f32>(contentPos, 0x0) = leftX + left - mContentInflation.mLeft;
    field<f32>(contentPos, 0x4) = contentTop;
    drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 8), *(sead::Vector2f*)contentPos);
    drawer->setVtxColors(&mVtxColors[0], mGlobalAlpha);
    drawer->addQuad();
    field<s32>(contentPos, 0x0) = -1;
    field<s32>(contentPos, 0x4) = -1;
    field<s32>(contentPos, 0x8) = -1;
    field<s32>(contentPos, 0xC) = -1;
    drawer->setVtxColors((nw::ut::Color8*)contentPos, mGlobalAlpha);
    field<f32>(contentPos, 0x38) = 0.0f;
    field<f32>(contentPos, 0x3C) = 0.0f;
    u8 frameNum = mFrameNum;
    if (frameNum == 1) {
        nw::lyt::WindowFrame* frames = mFrames;
        nw::lyt::Material* material2 = frames->mMaterial;
        if ((material2->mMemoryCount & 3) == 0) return;
        drawer->setMaterial(material2);
        drawer->setTextures(frames->mMaterial, true);
        nw::lyt::TexMap* texMaps = frames->mMaterial->mTexMaps;
        u16 height = texMaps->mHeight;
        field<u16>(contentPos, 0xC) = texMaps->mWidth;
        field<u16>(contentPos, 0xE) = height;
        copy<2>((void*)((s32)contentPos + 0x30), (void*)((s32)contentPos + 0xA0));
        field<f32>(contentPos, 0x38) = mSize.x - right;
        field<f32>(contentPos, 0x3C) = top;
        nw::lyt::calcLeftTopTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), 0);
        drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords(frames->mMaterial, (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
        drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
        drawer->addQuad();
        field<f32>(contentPos, 0x30) = leftX + mSize.x - right;
        field<f32>(contentPos, 0x34) = topY;
        field<f32>(contentPos, 0x38) = right;
        field<f32>(contentPos, 0x3C) = mSize.y - bottom2;
        nw::lyt::calcRightTopTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), 1);
        drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords(frames->mMaterial, (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
        drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
        drawer->addQuad();
        y = mSize.y;
        field<f32>(contentPos, 0x30) = leftX + left;
        field<f32>(contentPos, 0x34) = topY - y + bottom2;
        field<f32>(contentPos, 0x38) = mSize.x - left;
        field<f32>(contentPos, 0x3C) = bottom2;
        nw::lyt::calcRightBottomTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), 4);
        drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords(frames->mMaterial, (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
        drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
        drawer->addQuad();
        field<f32>(contentPos, 0x30) = leftX;
        field<f32>(contentPos, 0x34) = topY - top;
        field<f32>(contentPos, 0x38) = left;
        field<f32>(contentPos, 0x3C) = mSize.y - top;
        nw::lyt::calcLeftBottomTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), 2);
        drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords(frames->mMaterial, (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
        drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
        drawer->addQuad();
    } else if (frameNum == 4) {
        nw::lyt::WindowFrame* leftTopFrame = mFrames;
        nw::lyt::Material* material3 = leftTopFrame->mMaterial;
        if ((material3->mMemoryCount & 3) != 0) {
            drawer->setMaterial(material3);
            drawer->setTextures(leftTopFrame->mMaterial, true);
            copy<2>((void*)((s32)contentPos + 0x30), (void*)((s32)contentPos + 0xA0));
            field<f32>(contentPos, 0x38) = mSize.x - right;
            field<f32>(contentPos, 0x3C) = top;
            nw::lyt::TexMap* texMaps2 = leftTopFrame->mMaterial->mTexMaps;
            u16 height2 = texMaps2->mHeight;
            field<u16>(contentPos, 0xC) = texMaps2->mWidth;
            field<u16>(contentPos, 0xE) = height2;
            nw::lyt::calcLeftTopTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), leftTopFrame->mTextureFlip);
            drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords(leftTopFrame->mMaterial, (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
            drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
            drawer->addQuad();
        }
        nw::lyt::WindowFrame* rightTopFrame = mFrames;
        nw::lyt::Material* material4 = (nw::lyt::Material*)field<s32>(rightTopFrame, 0xC);
        if ((material4->mMemoryCount & 3) != 0) {
            drawer->setMaterial(material4);
            drawer->setTextures((nw::lyt::Material*)field<s32>(rightTopFrame, 0xC), true);
            field<f32>(contentPos, 0x30) = leftX + mSize.x - right;
            field<f32>(contentPos, 0x34) = topY;
            field<f32>(contentPos, 0x38) = right;
            field<f32>(contentPos, 0x3C) = mSize.y - bottom2;
            s32 v69 = field<s32>(field<s32>(rightTopFrame, 0xC), 0x34);
            u16 v70 = field<u16>(v69, 0xA);
            field<u16>(contentPos, 0xC) = field<u16>(v69, 0x8);
            field<u16>(contentPos, 0xE) = v70;
            nw::lyt::calcRightTopTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), field<u8>(rightTopFrame, 0x8));
            drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords((nw::lyt::Material*)field<s32>(rightTopFrame, 0xC), (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
            drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
            drawer->addQuad();
        }
        nw::lyt::WindowFrame* rightBottomFrame = mFrames;
        nw::lyt::Material* material5 = (nw::lyt::Material*)field<s32>(rightBottomFrame, 0x1C);
        if ((material5->mMemoryCount & 3) != 0) {
            drawer->setMaterial(material5);
            drawer->setTextures((nw::lyt::Material*)field<s32>(rightBottomFrame, 0x1C), true);
            f32 y2 = mSize.y;
            field<f32>(contentPos, 0x30) = leftX + left;
            field<f32>(contentPos, 0x34) = topY - y2 + bottom2;
            field<f32>(contentPos, 0x38) = mSize.x - left;
            field<f32>(contentPos, 0x3C) = bottom2;
            s32 v83 = field<s32>(field<s32>(rightBottomFrame, 0x1C), 0x34);
            u16 v84 = field<u16>(v83, 0xA);
            field<u16>(contentPos, 0xC) = field<u16>(v83, 0x8);
            field<u16>(contentPos, 0xE) = v84;
            nw::lyt::calcRightBottomTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), field<u8>(rightBottomFrame, 0x18));
            drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords((nw::lyt::Material*)field<s32>(rightBottomFrame, 0x1C), (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
            drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
            drawer->addQuad();
        }
        nw::lyt::WindowFrame* leftBottomFrame = mFrames;
        nw::lyt::Material* material6 = (nw::lyt::Material*)field<s32>(leftBottomFrame, 0x14);
        if ((material6->mMemoryCount & 3) != 0) {
            drawer->setMaterial(material6);
            drawer->setTextures((nw::lyt::Material*)field<s32>(leftBottomFrame, 0x14), true);
            field<f32>(contentPos, 0x30) = leftX;
            field<f32>(contentPos, 0x34) = topY - top;
            field<f32>(contentPos, 0x38) = left;
            field<f32>(contentPos, 0x3C) = mSize.y - top;
            s32 v97 = field<s32>(field<s32>(leftBottomFrame, 0x14), 0x34);
            u16 v98 = field<u16>(v97, 0xA);
            field<u16>(contentPos, 0xC) = field<u16>(v97, 0x8);
            field<u16>(contentPos, 0xE) = v98;
            nw::lyt::calcLeftBottomTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), field<u8>(leftBottomFrame, 0x10));
            drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords((nw::lyt::Material*)field<s32>(leftBottomFrame, 0x14), (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
            drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
            drawer->addQuad();
        }
    } else if (frameNum == 8) {
        nw::lyt::WindowFrame* leftTopFrame2 = mFrames;
        nw::lyt::Material* material7 = leftTopFrame2->mMaterial;
        if ((material7->mMemoryCount & 3) != 0) {
            drawer->setMaterial(material7);
            drawer->setTextures(leftTopFrame2->mMaterial, true);
            field<f32>(contentPos, 0x38) = left;
            field<f32>(contentPos, 0x3C) = top;
            copy<2>((void*)((s32)contentPos + 0x30), (void*)((s32)contentPos + 0xA0));
            nw::lyt::TexMap* texMaps3 = leftTopFrame2->mMaterial->mTexMaps;
            u16 height3 = texMaps3->mHeight;
            field<u16>(contentPos, 0xC) = texMaps3->mWidth;
            field<u16>(contentPos, 0xE) = height3;
            nw::lyt::calcLeftTopTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), leftTopFrame2->mTextureFlip);
            drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords(leftTopFrame2->mMaterial, (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
            drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
            drawer->addQuad();
        }
        nw::lyt::WindowFrame* topFrame = mFrames;
        nw::lyt::Material* material8 = (nw::lyt::Material*)field<s32>(topFrame, 0x34);
        if ((material8->mMemoryCount & 3) != 0) {
            drawer->setMaterial(material8);
            drawer->setTextures((nw::lyt::Material*)field<s32>(topFrame, 0x34), true);
            field<f32>(contentPos, 0x38) = mSize.x - left - right;
            field<f32>(contentPos, 0x3C) = top;
            field<f32>(contentPos, 0x30) = leftX + left;
            field<f32>(contentPos, 0x34) = topY;
            s32 v123 = field<s32>(field<s32>(topFrame, 0x34), 0x34);
            u16 v124 = field<u16>(v123, 0xA);
            field<u16>(contentPos, 0xC) = field<u16>(v123, 0x8);
            field<u16>(contentPos, 0xE) = v124;
            nw::lyt::calcLeftTopTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), field<u8>(topFrame, 0x30));
            drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords((nw::lyt::Material*)field<s32>(topFrame, 0x34), (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
            drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
            drawer->addQuad();
        }
        nw::lyt::WindowFrame* rightTopFrame2 = mFrames;
        nw::lyt::Material* material9 = (nw::lyt::Material*)field<s32>(rightTopFrame2, 0xC);
        if ((material9->mMemoryCount & 3) != 0) {
            drawer->setMaterial(material9);
            drawer->setTextures((nw::lyt::Material*)field<s32>(rightTopFrame2, 0xC), true);
            field<f32>(contentPos, 0x38) = right;
            field<f32>(contentPos, 0x3C) = top;
            field<f32>(contentPos, 0x30) = mSize.x + leftX - right;
            field<f32>(contentPos, 0x34) = topY;
            s32 v137 = field<s32>(field<s32>(rightTopFrame2, 0xC), 0x34);
            u16 v138 = field<u16>(v137, 0xA);
            field<u16>(contentPos, 0xC) = field<u16>(v137, 0x8);
            field<u16>(contentPos, 0xE) = v138;
            nw::lyt::calcRightTopTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), field<u8>(rightTopFrame2, 0x8));
            drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords((nw::lyt::Material*)field<s32>(rightTopFrame2, 0xC), (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
            drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
            drawer->addQuad();
        }
        nw::lyt::WindowFrame* rightFrame = mFrames;
        nw::lyt::Material* material10 = (nw::lyt::Material*)field<s32>(rightFrame, 0x2C);
        if ((material10->mMemoryCount & 3) != 0) {
            drawer->setMaterial(material10);
            drawer->setTextures((nw::lyt::Material*)field<s32>(rightFrame, 0x2C), true);
            f32 y3 = mSize.y;
            field<f32>(contentPos, 0x38) = right;
            field<f32>(contentPos, 0x3C) = y3 - top - bottom2;
            field<f32>(contentPos, 0x30) = mSize.x + leftX - right;
            field<f32>(contentPos, 0x34) = topY - top;
            s32 v151 = field<s32>(field<s32>(rightFrame, 0x2C), 0x34);
            u16 v152 = field<u16>(v151, 0xA);
            field<u16>(contentPos, 0xC) = field<u16>(v151, 0x8);
            field<u16>(contentPos, 0xE) = v152;
            nw::lyt::calcRightTopTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), field<u8>(rightFrame, 0x28));
            drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords((nw::lyt::Material*)field<s32>(rightFrame, 0x2C), (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
            drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
            drawer->addQuad();
        }
        nw::lyt::WindowFrame* rightBottomFrame2 = mFrames;
        nw::lyt::Material* material11 = (nw::lyt::Material*)field<s32>(rightBottomFrame2, 0x1C);
        if ((material11->mMemoryCount & 3) != 0) {
            drawer->setMaterial(material11);
            drawer->setTextures((nw::lyt::Material*)field<s32>(rightBottomFrame2, 0x1C), true);
            field<f32>(contentPos, 0x38) = right;
            field<f32>(contentPos, 0x3C) = bottom2;
            f32 x188 = topY - mSize.y + bottom2;
            field<f32>(contentPos, 0x30) = mSize.x + leftX - right;
            field<f32>(contentPos, 0x34) = x188;
            s32 v165 = field<s32>(field<s32>(rightBottomFrame2, 0x1C), 0x34);
            u16 v166 = field<u16>(v165, 0xA);
            field<u16>(contentPos, 0xC) = field<u16>(v165, 0x8);
            field<u16>(contentPos, 0xE) = v166;
            nw::lyt::calcRightBottomTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), field<u8>(rightBottomFrame2, 0x18));
            drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords((nw::lyt::Material*)field<s32>(rightBottomFrame2, 0x1C), (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
            drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
            drawer->addQuad();
        }
        nw::lyt::WindowFrame* bottomFrame = mFrames;
        nw::lyt::Material* material12 = (nw::lyt::Material*)field<s32>(bottomFrame, 0x3C);
        if ((material12->mMemoryCount & 3) != 0) {
            drawer->setMaterial(material12);
            drawer->setTextures((nw::lyt::Material*)field<s32>(bottomFrame, 0x3C), true);
            field<f32>(contentPos, 0x38) = mSize.x - left - right;
            field<f32>(contentPos, 0x3C) = bottom2;
            f32 y4 = mSize.y;
            field<f32>(contentPos, 0x30) = leftX + left;
            field<f32>(contentPos, 0x34) = topY - y4 + bottom2;
            s32 v179 = field<s32>(field<s32>(bottomFrame, 0x3C), 0x34);
            u16 v180 = field<u16>(v179, 0xA);
            field<u16>(contentPos, 0xC) = field<u16>(v179, 0x8);
            field<u16>(contentPos, 0xE) = v180;
            nw::lyt::calcRightBottomTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), field<u8>(bottomFrame, 0x38));
            drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords((nw::lyt::Material*)field<s32>(bottomFrame, 0x3C), (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
            drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
            drawer->addQuad();
        }
        nw::lyt::WindowFrame* leftBottomFrame2 = mFrames;
        nw::lyt::Material* material13 = (nw::lyt::Material*)field<s32>(leftBottomFrame2, 0x14);
        if ((material13->mMemoryCount & 3) != 0) {
            drawer->setMaterial(material13);
            drawer->setTextures((nw::lyt::Material*)field<s32>(leftBottomFrame2, 0x14), true);
            field<f32>(contentPos, 0x38) = left;
            field<f32>(contentPos, 0x3C) = bottom2;
            f32 y5 = mSize.y;
            field<f32>(contentPos, 0x30) = leftX;
            field<f32>(contentPos, 0x34) = topY - y5 + bottom2;
            s32 v193 = field<s32>(field<s32>(leftBottomFrame2, 0x14), 0x34);
            u16 v194 = field<u16>(v193, 0xA);
            field<u16>(contentPos, 0xC) = field<u16>(v193, 0x8);
            field<u16>(contentPos, 0xE) = v194;
            nw::lyt::calcLeftBottomTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), field<u8>(leftBottomFrame2, 0x10));
            drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords((nw::lyt::Material*)field<s32>(leftBottomFrame2, 0x14), (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
            drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
            drawer->addQuad();
        }
        nw::lyt::WindowFrame* leftFrame = mFrames;
        nw::lyt::Material* material14 = (nw::lyt::Material*)field<s32>(leftFrame, 0x24);
        if ((material14->mMemoryCount & 3) != 0) {
            drawer->setMaterial(material14);
            drawer->setTextures((nw::lyt::Material*)field<s32>(leftFrame, 0x24), true);
            f32 y6 = mSize.y;
            field<f32>(contentPos, 0x38) = left;
            field<f32>(contentPos, 0x3C) = y6 - top - bottom2;
            field<f32>(contentPos, 0x30) = leftX;
            field<f32>(contentPos, 0x34) = topY - top;
            s32 v207 = field<s32>(field<s32>(leftFrame, 0x24), 0x34);
            u16 v208 = field<u16>(v207, 0xA);
            field<u16>(contentPos, 0xC) = field<u16>(v207, 0x8);
            field<u16>(contentPos, 0xE) = v208;
            nw::lyt::calcLeftBottomTexCoord((nw::lyt::TexCoordQuad*)((s32)contentPos + 16), *(sead::Vector2f*)((s32)contentPos + 0x38), *(nw::lyt::TexSize*)((s32)contentPos + 0xC), field<u8>(leftFrame, 0x20));
            drawer->setTexCoords((f32*)((s32)contentPos + 64), drawer->calcTexCoords((nw::lyt::Material*)field<s32>(leftFrame, 0x24), (nw::lyt::TexCoordQuad*)((s32)contentPos + 16), (f32*)((s32)contentPos + 64)));
            drawer->setRect(*(sead::Vector2f*)((s32)contentPos + 0x38), *(sead::Vector2f*)((s32)contentPos + 0x30));
            drawer->addQuad();
        }
    }
    if (drawer->mQuadCount != 0) drawer->flush();
}

nw::lyt::TexSrt* nw::lyt::Material::getTexSrts()
{
    return (nw::lyt::TexSrt*)((u8*)mTexMaps + ((u32)(mMemoryCapacity << 0x1E) >> 0x19));
}

nw::lyt::TevStage* nw::lyt::Material::getTevStages()
{
    s32 memoryCapacity = mMemoryCapacity;
    s32 v = (u32)(memoryCapacity << 0x1C) >> 0x1E;
    return (nw::lyt::TevStage*)((u8*)mTexMaps + (4 & (u32)memoryCapacity >> 8) + ((u32)(memoryCapacity << 0x1E) >> 0x19) + v * 20 + (0xC & (u32)memoryCapacity >> 2) + (8 & (u32)memoryCapacity >> 6));
}

nw::lyt::BlendMode* nw::lyt::Material::getBlendMode()
{
    s32 memoryCapacity = mMemoryCapacity;
    s32 v = (u32)(memoryCapacity << 0x1C) >> 0x1E;
    return (nw::lyt::BlendMode*)((u8*)mTexMaps + (8 & (u32)memoryCapacity >> 6) + ((u32)(memoryCapacity << 0x1E) >> 0x19) + v * 20 + (0xC & (u32)memoryCapacity >> 2));
}

nw::lyt::TexCoordGen* nw::lyt::Material::getTexCoordGens()
{
    s32 memoryCapacity = mMemoryCapacity;
    s32 v = (u32)(memoryCapacity << 0x1C) >> 0x1E;
    return (nw::lyt::TexCoordGen*)((u8*)mTexMaps + ((u32)(memoryCapacity << 0x1E) >> 0x19) + v * 20);
}

nw::lyt::AlphaCompare* nw::lyt::Material::getAlphaCompare()
{
    s32 memoryCapacity = mMemoryCapacity;
    s32 v = (u32)(memoryCapacity << 0x1C) >> 0x1E;
    return (nw::lyt::AlphaCompare*)((u8*)mTexMaps + (0xC & (u32)memoryCapacity >> 2) + ((u32)(memoryCapacity << 0x1E) >> 0x19) + v * 20);
}
