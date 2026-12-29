#include "Library/Nw/Picture.hpp"

#include "Library/Nw/AutoStopwatch.hpp"
#include "Library/Nw/Drawer.hpp"
#include "Library/Nw/DrawerTypes.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/Material.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/ResExtUserDataList.hpp"
#include "Library/Nw/ResMaterial.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

void nw::lyt::Picture::setVtxColorElement(s32 index, u8 value)
{
    field<u8>(this, (index & ~3) + (index & 3) + 0x13C) = value;
}

nw::lyt::Picture::Picture(nw::lyt::ResPane* resPicture, const nw::lyt::ResBlockSet& blockSet)
    : nw::lyt::Pane(resPicture)
{
    nw::lyt::ResBlockSet resBlockSet;
    s32 r8;
    s32 texCoordNum = resPicture->mTextColors[0].mB;
    if ((u32)texCoordNum > 3) texCoordNum = 3;
    if (texCoordNum != 0) mTexCoordAry.reserve(texCoordNum);
    s32 i = 0;
    field<u8>(this, 0xD2) = i;
    do {
        s32 v6 = (s32)((u8*)resPicture + i * 4);
        r8 &= ~0xFF;
        s32 v7 = (s32)((u8*)this + i * 4);
        i++;
        field<s32>(v7, 0x13C) = ((field<u8>(v6, 0x4D) << 8 & 0xFF00 | (field<u8>(v6, 0x4C) | r8) & ~0xFF00) & ~0xFF0000 | field<u8>(v6, 0x4E) << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(v6, 0x4F) << 0x18;
    } while (i < 4);
    if (texCoordNum != 0 && mTexCoordAry.mCapacity != 0) mTexCoordAry.copy(&resPicture->mTextColors[1], texCoordNum);
    void* materialList = blockSet.mMaterialList;
    nw::lyt::ResMaterial* resMaterial = (nw::lyt::ResMaterial*)((u8*)materialList + field<s32>(materialList, field<u16>(resPicture, 0x5C) * 4 + 0xC));
    resBlockSet = blockSet;
    void* material = nw::lyt::allocMemory(0x50, 4);
    if (material) new (material) nw::lyt::Material(resMaterial, &resBlockSet);
    mMaterial = (nw::lyt::Material*)material;
}

nw::lyt::Material* nw::lyt::Picture::getMaterial(s32 index)
{
    return index == 0 ? mMaterial : NULL;
}

u8 nw::lyt::Picture::getMaterialNum()
{
    s32 material = (s32)mMaterial;
    if (material != 0) material = 1;
    return material;
}

nw::ut::internal::RuntimeTypeInfo* nw::lyt::Picture::getRuntimeTypeInfo()
{
    return &sPictureTypeInfo;
}

void nw::lyt::Picture::drawSelf(nw::lyt::DrawInfo* drawInfo, nw::lyt::Drawer* drawer)
{
    nw::lyt::Material* material;
    F2 q1;
    drawer->setMaterial(mMaterial);
    drawer->setTextures(mMaterial, true);
    u8 v5 = field<u8>(this, 0xD2);
    if (v5 != 0) {
        s32 v6 = mMaterial->mFlags & 4;
        if (v6 != 0) v6 = 1;
        if ((v6 ^ 1) == 0) goto L20;
    }
    mTexCoordNum = drawer->calcTexCoords(mMaterial, mTexCoordAry.mTexCoords, &mTexCoords[0]);
    field<u8>(this, 0xD2) = 1;
    material = mMaterial;
    material->mFlags = material->mFlags & 0xFB | 4;
L20:;
    s32 texCoordNum = mTexCoordNum;
    if (drawer->mTexCoordNum != texCoordNum) {
        if (drawer->mQuadCount != 0) drawer->flush();
        drawer->mTexCoordNum = texCoordNum;
    }
    if (texCoordNum != 0) {
        if (texCoordNum >= 2 && drawer->mQuadCount != 0) drawer->flush();
        u8 rectTexCoordCount = drawer->mRectTexCoordCount;
        drawer->mIndices.mTexCoordIndex = (f32)(u32)rectTexCoordCount;
        memcpy(&drawer->mRectTexCoords[rectTexCoordCount], (void*)mTexCoords, texCoordNum << 4);
        drawer->mRectTexCoordCount += texCoordNum;
    }
    nn::math::MTX34Copy((sead::Matrix34f*)((u8*)drawer->mMtxColors + drawer->mMtxColorCount * 16), &mGlobalMtx);
    u8 mtxColorCount = drawer->mMtxColorCount;
    drawer->mIndices.mMtxIndex = (f32)(u32)mtxColorCount;
    drawer->mMtxColorCount = mtxColorCount + 3;
    q1 = getVtxPos();
    f32 vtxPosX = q1.v[0];
    f32 vtxPosY = q1.v[1];
    S_C_003D8830_670* rect = &drawer->mRectTexCoords[drawer->mRectTexCoordCount];
    field<f32>(rect, 0x0) = mSize.x;
    (f32&)rect->unk4 = mSize.y;
    (f32&)rect->unk8 = vtxPosX;
    (f32&)rect->unkC = vtxPosY;
    u8 rectTexCoordCount2 = drawer->mRectTexCoordCount;
    drawer->mIndices.mRectIndex = (f32)(u32)rectTexCoordCount2;
    drawer->mRectTexCoordCount = rectTexCoordCount2 + 1;
    drawer->setVtxColors(&mVtxColors[0], mGlobalAlpha);
    drawer->mQuadIndices[drawer->mQuadCount] = drawer->mIndices;
    s32 quadCount = (u8)(drawer->mQuadCount + 1);
    drawer->mQuadCount = quadCount;
    if ((u32)(quadCount + 1) <= 0x1A && (u32)(drawer->mMtxColorCount + 7) <= 32 && (u32)(drawer->mRectTexCoordCount + 7) <= 32) return;
    drawer->flush();
}
