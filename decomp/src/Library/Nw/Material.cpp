#include "Library/Nw/ResMaterial.hpp"

#include "Library/Nw/AnimTransform.hpp"
#include "Library/Nw/AutoStopwatch.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/Material.hpp"
#include "Library/Nw/ResExtUserDataList.hpp"
#include "Library/Nw/ResourceAccessor.hpp"
#include "Library/Nw/TexMap.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

nw::lyt::Material::Material(nw::lyt::ResMaterial* resMaterial, nw::lyt::ResBlockSet* resBlockSet)
{
    s32 b70[16];
    s32 r5;
    s32 maxLength;
    mAnimLinks.mCount = 0;
    mAnimLinks.mNode.mNext = &mAnimLinks.mNode;
    mAnimLinks.mNode.mPrev = &mAnimLinks.mNode;
    init();
    const char* p2 = &mName[0];
    s32 v3 = (s32)resMaterial;
    s32 i = 0;
    do {
        const char* nameChar = p2;
        p2 = &p2[1];
        *((char*)nameChar) = field<u8>(v3, 0x0);
        u8 nextChar = field<u8>(v3, 0x1);
        v3++;
        i++;
        if (nextChar == 0) break;
        maxLength = 0x14 >= 0x14 ? 0x14 : 0x14;
    } while ((u32)maxLength > (u32)i);
    *((char*)p2) = 0;
    s32 j = 0;
    do {
        r5 &= ~0xFF;
        s32 v6 = (s32)((u8*)resMaterial + j * 4);
        s32 v7 = (s32)((u8*)this + j * 4);
        j++;
        field<s32>(v7, 0x10) = ((field<u8>(v6, 0x15) << 8 & 0xFF00 | (field<u8>(v6, 0x14) | r5) & ~0xFF00) & ~0xFF0000 | field<u8>(v6, 0x16) << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(v6, 0x17) << 0x18;
    } while (j < 7);
    field<s32>(b70, 0x3C) = (s32)((u8*)resMaterial + 0x34);
    s32 resourceBits = resMaterial->unk30;
    s32 texMapNum = resourceBits & 3;
    s32 texSrtOffset = (texMapNum << 2) + 0x34;
    field<s32>(b70, 0x38) = (s32)((u8*)resMaterial + texSrtOffset);
    s32 texSrtNum = (u32)(resourceBits << 0x1C) >> 0x1E;
    s32 texCoordGenOffset = texSrtOffset + texSrtNum * 0x14;
    field<s32>(b70, 0x34) = (s32)((u8*)resMaterial + texCoordGenOffset);
    s32 texCoordGenNum = (u32)(resourceBits << 0x1A) >> 0x1E;
    s32 tevStageOffset = texCoordGenOffset + (texCoordGenNum << 2);
    field<s32>(b70, 0x30) = (s32)((u8*)resMaterial + tevStageOffset);
    s32 tevStageNum = (u32)(resourceBits << 0x17) >> 0x1D;
    s32 alphaCompareOffset = tevStageOffset + tevStageNum * 0xC;
    field<s32>(b70, 0x2C) = (s32)((u8*)resMaterial + alphaCompareOffset);
    s32 alphaCompareSize = resourceBits & 0x200;
    if (alphaCompareSize != 0) alphaCompareSize = 8;
    if ((u32)texMapNum > 3) texMapNum = 3;
    if ((u32)texSrtNum > 3) texSrtNum = 3;
    if ((u32)texCoordGenNum > 3) texCoordGenNum = 3;
    if ((u32)tevStageNum > 6) tevStageNum = 6;
    field<s32>(b70, 0x20) = tevStageNum;
    s32 hasAlphaCompare = resourceBits & 0x200;
    if (hasAlphaCompare != 0) hasAlphaCompare = 1;
    s32 hasBlendMode = resourceBits & 0x400;
    field<s32>(b70, 0x24) = texCoordGenNum;
    if (hasBlendMode != 0) hasBlendMode = 1;
    field<s32>(b70, 0x1C) = hasAlphaCompare;
    s32 v19 = field<s32>(b70, 0x20);
    field<s32>(b70, 0x18) = hasBlendMode;
    field<s32>(b70, 0x8) = hasBlendMode;
    field<s32>(b70, 0x28) = (s32)((u8*)resMaterial + alphaCompareOffset + alphaCompareSize);
    field<s32>(b70, 0x0) = v19;
    field<s32>(b70, 0x4) = hasAlphaCompare;
    reserveMemory(texMapNum, texSrtNum, field<s32>(b70, 0x24), field<s32>(b70, 0x0), field<s32>(b70, 0x4), field<s32>(b70, 0x8));
    u8 flags = mFlags;
    s32 v22 = resMaterial->unk30 & 0x800;
    if (v22 != 0) v22 = 1;
    mFlags = flags & 0xFD | v22 << 1;
    nw::lyt::TexMap* texMaps = mTexMaps;
    if (texMaps) {
        s32 v23 = texMapNum;
        s32 v24 = 0;
        if (v23 != v24) {
            v3 = mMemoryCount & 3;
            v23 = v3;
            v24 = texMapNum;
        }
        if ((u32)v23 < (u32)v24) {
            do {
                nw::lyt::TexMap* texMap = &texMaps[v3];
                if (&texMaps[v3]) new (texMap) nw::lyt::TexMap();
                v3++;
            } while ((u32)v3 < (u32)texMapNum);
        }
        s32 v26 = texMapNum;
        mMemoryCount = mMemoryCount & ~3 | texMapNum & 3;
        mFlags &= 0xFB;
        if (v26 != 0) {
            s32 texMapIndex = 0;
            s32 resTexMapIndex = texMapIndex;
            s32 textureNames = (s32)((u8*)resBlockSet->mTextureList + 0xC);
            field<s32>(b70, 0x14) = (s32)mTexMaps;
            if (v26 != 0) {
                do {
                    s32 resTexMap = field<s32>(b70, 0x3C) + (resTexMapIndex << 2);
                    nw::lyt::ResourceAccessor* resourceAccessor = resBlockSet->mResourceAccessor;
                    ((void (*)(s32, s32, s32))field<s32>(field<s32>(resourceAccessor, 0x0), 0x10))((s32)b70, (s32)resourceAccessor, textureNames + field<s32>(textureNames, field<u16>(resTexMap, 0x0) * 4));
                    nw::lyt::TexMap* texMap2 = (nw::lyt::TexMap*)(field<s32>(b70, 0x14) + (texMapIndex << 5));
                    texMap2->mTextureObject = field<s32>(b70, 0x0);
                    texMap2->mPhysicalAddress = field<s32>(b70, 0x4);
                    texMap2->mWidth = field<u16>(b70, 0x8);
                    texMap2->mHeight = field<u16>(b70, 0xA);
                    texMap2->mTextureWidth = field<u16>(b70, 0xC);
                    texMap2->mTextureHeight = field<u16>(b70, 0xE);
                    texMap2->mFlags = texMap2->mFlags & ~0xF00 | 0xF00 & field<u8>(b70, 0x10) << 8;
                    texMap2->updateRegisterValues();
                    texMap2->mFlags = 0xC & (field<u8>(resTexMap, 0x3) & 3) << 2 | (field<u8>(resTexMap, 0x2) & 3 | texMap2->mFlags & ~3) & ~0xC;
                    texMap2->updateRegisterValues();
                    texMap2->mFlags = (0x70 & (3 & field<u8>(resTexMap, 0x2) >> 2) << 4 | texMap2->mFlags & ~0x70) & ~128 | 128 & (3 & field<u8>(resTexMap, 0x3) >> 2) << 7;
                    texMap2->updateRegisterValues();
                    texMapIndex = (u8)(texMapIndex + 1);
                    resTexMapIndex = (u8)(resTexMapIndex + 1);
                } while ((u32)resTexMapIndex < (u32)texMapNum);
            }
        }
        s32 texSrts = (s32)((u8*)mTexMaps + ((u32)(mMemoryCapacity << 0x1E) >> 0x19));
        if (texSrtNum != 0) {
            s32 texSrtIndex = (u32)(mMemoryCount << 0x1C) >> 0x1E;
            while ((u32)texSrtIndex < (u32)texSrtNum) {
                s32 v38 = texSrtIndex * 5;
                s32 texSrt = texSrts + (v38 << 2);
                if (texSrts + (v38 << 2) != 0) {
                    field<s32>(texSrt, 0x0) = 0;
                    field<s32>(texSrt, 0x4) = 0;
                    field<s32>(texSrt, 0x8) = 0;
                    field<s32>(texSrt, 0xC) = 0;
                    field<s32>(texSrt, 0x10) = 0;
                }
                texSrtIndex++;
            }
        }
        mMemoryCount = mMemoryCount & ~0xC | 0xC & texSrtNum << 2;
        mFlags &= 0xFB;
        if (texSrtNum != 0) {
            s32 v40 = texSrts + 8;
            s32 m = 0;
            s32 v41 = field<s32>(b70, 0x38) + 8;
            do {
                s32 v42 = m * 5;
                s32 v43 = v40;
                s32 v44 = texSrts + (v42 << 2);
                s32 v45 = field<s32>(b70, 0x38) + (v42 << 2);
                s32 v46 = v41;
                texSrtNum--;
                v41 += 0x14;
                copy<2>((void*)v44, (void*)v45);
                v40 += 0x14;
                field<f32>(v43, 0x0) = field<f32>(v46, 0x0);
                s32 v47 = field<s32>(v45, 0x10);
                m++;
                field<s32>(v44, 0xC) = field<s32>(v45, 0xC);
                field<s32>(v44, 0x10) = v47;
            } while (texSrtNum != 0);
        }
        s32 memoryCapacity = mMemoryCapacity;
        s32 v48 = (u32)(memoryCapacity << 0x1C) >> 0x1E;
        s32 texCoordGens = (s32)((u8*)mTexMaps + ((u32)(memoryCapacity << 0x1E) >> 0x19) + v48 * 20);
        if (field<s32>(b70, 0x24) != 0) {
            s32 texCoordGenIndex = (u32)(mMemoryCount << 0x1A) >> 0x1E;
            while ((u32)texCoordGenIndex < (u32)field<s32>(b70, 0x24)) {
                s32 texCoordGen = texCoordGens + (texCoordGenIndex << 2);
                s32 v51 = texCoordGenIndex << 2;
                texCoordGenIndex++;
                if (texCoordGens + v51 != 0) {
                    field<u8>(texCoordGen, 0x0) = 0;
                    field<u8>(texCoordGen, 0x1) = 0;
                }
            }
        }
        s32 v53 = mMemoryCount & ~0x30 | 0x30 & field<s32>(b70, 0x24) << 4;
        mMemoryCount = v53;
        mFlags &= 0xFB;
        if ((v53 & 0x30) != 0) {
            s32 sourceTexCoordGen = field<s32>(b70, 0x34) - 4;
            s32 destTexCoordGen = texCoordGens - 4;
            if ((v53 & 16) != 0) {
                u8 v56 = field<u8>(sourceTexCoordGen, 0x4);
                sourceTexCoordGen += 4;
                field<u8>(destTexCoordGen, 0x4) = v56;
                destTexCoordGen += 4;
                field<u8>(destTexCoordGen, 0x1) = field<u8>(sourceTexCoordGen, 0x1);
                field<u8>(destTexCoordGen, 0x2) = field<u8>(sourceTexCoordGen, 0x2);
                field<u8>(destTexCoordGen, 0x3) = field<u8>(sourceTexCoordGen, 0x3);
            }
            s32 v57 = mMemoryCount << 0x1A;
            s32 texCoordGenPairNum = (u32)v57 >> 0x1F;
            if (texCoordGenPairNum != 0) {
                do {
                    field<u8>(destTexCoordGen, 0x4) = field<u8>(sourceTexCoordGen, 0x4);
                    texCoordGenPairNum--;
                    field<u8>(destTexCoordGen, 0x5) = field<u8>(sourceTexCoordGen, 0x5);
                    field<u8>(destTexCoordGen, 0x6) = field<u8>(sourceTexCoordGen, 0x6);
                    field<u8>(destTexCoordGen, 0x7) = field<u8>(sourceTexCoordGen, 0x7);
                    u8 v59 = field<u8>(sourceTexCoordGen, 0x8);
                    sourceTexCoordGen += 8;
                    field<u8>(destTexCoordGen, 0x8) = v59;
                    destTexCoordGen += 8;
                    field<u8>(destTexCoordGen, 0x1) = field<u8>(sourceTexCoordGen, 0x1);
                    field<u8>(destTexCoordGen, 0x2) = field<u8>(sourceTexCoordGen, 0x2);
                    field<u8>(destTexCoordGen, 0x3) = field<u8>(sourceTexCoordGen, 0x3);
                } while (texCoordGenPairNum != 0);
            }
        }
        s32 v60 = field<s32>(b70, 0x20);
        if (v60 != 0) {
            setTevStageNum(v60);
            s32 memoryCapacity2 = mMemoryCapacity;
            s32 v62 = (u32)(memoryCapacity2 << 0x1C) >> 0x1E;
            s32 destTevStage = (s32)((u8*)mTexMaps + (4 & (u32)memoryCapacity2 >> 8) + ((u32)(memoryCapacity2 << 0x1E) >> 0x19) + v62 * 20 + (0xC & (u32)memoryCapacity2 >> 2) + (8 & (u32)memoryCapacity2 >> 6) - 0xC);
            s32 sourceTevStage = field<s32>(b70, 0x30) - 0xC;
            if ((field<s32>(b70, 0x20) & 1) != 0) {
                sourceTevStage += 0xC;
                destTevStage += 0xC;
                copy<3>((void*)destTevStage, (void*)sourceTevStage);
            }
            s32 v65 = field<s32>(b70, 0x20);
            s32 tevStagePairNum = (u32)v65 >> 1;
            if (tevStagePairNum != 0) {
                do {
                    s32 v67 = sourceTevStage + 0xC;
                    s32 v68 = destTevStage + 0xC;
                    sourceTevStage += 0x18;
                    destTevStage += 0x18;
                    tevStagePairNum--;
                    copy<3>((void*)v68, (void*)v67);
                    copy<3>((void*)destTevStage, (void*)sourceTevStage);
                } while (tevStagePairNum != 0);
            }
        }
        if (field<s32>(b70, 0x1C) != 0) {
            s32 memoryCapacity3 = mMemoryCapacity;
            s32 v69 = (u32)(memoryCapacity3 << 0x1C) >> 0x1E;
            copy<2>((u8*)mTexMaps + (0xC & (u32)memoryCapacity3 >> 2) + ((u32)(memoryCapacity3 << 0x1E) >> 0x19) + v69 * 20, (void*)field<s32>(b70, 0x2C));
        }
        if (field<s32>(b70, 0x18) != 0) {
            s32 memoryCapacity4 = mMemoryCapacity;
            s32 v70 = (u32)(memoryCapacity4 << 0x1C) >> 0x1E;
            s32 sourceBlendMode = field<s32>(b70, 0x28);
            s32 destBlendMode = (s32)((u8*)mTexMaps + (8 & (u32)memoryCapacity4 >> 6) + ((u32)(memoryCapacity4 << 0x1E) >> 0x19) + v70 * 20 + (0xC & (u32)memoryCapacity4 >> 2));
            field<u8>(destBlendMode, 0x0) = field<u8>(sourceBlendMode, 0x0);
            field<u8>(destBlendMode, 0x1) = field<u8>(sourceBlendMode, 0x1);
            field<u8>(destBlendMode, 0x2) = field<u8>(sourceBlendMode, 0x2);
            field<u8>(destBlendMode, 0x3) = field<u8>(sourceBlendMode, 0x3);
        }
    }
}

nw::lyt::TexMap::TexMap()
{
    mTextureObject = 0;
    mPhysicalAddress = 0;
    mWidth = 0;
    mHeight = 0;
    mTextureWidth = 0;
    mTextureHeight = 0;
    mFlags = mFlags & (-0xF80) | 0xE90;
    updateRegisterValues();
}

void nw::lyt::Material::reserveMemory(u32 texMapNum, u32 texSrtNum, u32 texCoordGenNum, u32 tevStageNum, bool hasAlphaCompare, bool hasBlendMode)
{
    s32 memoryCapacity = mMemoryCapacity;
    if ((u32)(memoryCapacity & 3) < texMapNum || texSrtNum > (u32)(memoryCapacity << 0x1C) >> 0x1E || texCoordGenNum > (u32)(memoryCapacity << 0x1A) >> 0x1E || tevStageNum > (u32)(memoryCapacity << 0x17) >> 0x1D || hasAlphaCompare > (u32)(memoryCapacity << 0x16) >> 0x1F || hasBlendMode > (u32)(memoryCapacity << 0x15) >> 0x1F) {
        nw::lyt::TexMap* texMaps = mTexMaps;
        if (texMaps) {
            nw::lyt::freeMemory(texMaps);
            mTexMaps = NULL;
            mMemoryCapacity = (u32)mMemoryCapacity >> 0xB << 0xB;
            mMemoryCount = (u32)mMemoryCount >> 0xB << 0xB;
        }
        void* memory = nw::lyt::allocMemory((texMapNum << 5) + texSrtNum * 0x14 + (texCoordGenNum << 2) + (hasAlphaCompare << 3) + (hasBlendMode << 2) + tevStageNum * 0xC, 4);
        mTexMaps = (nw::lyt::TexMap*)memory;
        if (memory) {
            s32 newCapacity = (((((mMemoryCapacity & ~3 | texMapNum & 3) & ~0xC | 0xC & texSrtNum << 2) & ~0x30 | 0x30 & texCoordGenNum << 4) & ~0x1C0 | 0x1C0 & tevStageNum << 6) & ~0x200 | 0x200 & hasAlphaCompare << 9) & ~0x400 | 0x400 & hasBlendMode << 0xA;
            mMemoryCapacity = newCapacity;
            s32 newCount = mMemoryCount & ~0xC | newCapacity & 0xC;
            mMemoryCount = newCount;
            s32 texSrtCount = (u32)(newCount << 0x1C) >> 0x1E;
            s32 i = 0;
            if (texSrtCount != 0) {
                do {
                    s32 v7 = i * 5;
                    i++;
                    s32 texSrt = (s32)((u8*)memory + ((u32)(newCapacity << 0x1E) >> 0x19) + v7 * 4);
                    field<s32>(texSrt, 0x0) = 0;
                    field<s32>(texSrt, 0x4) = 0;
                    field<f32>(texSrt, 0x8) = 0.0f;
                    field<s32>(texSrt, 0xC) = 0x3F800000;
                    field<s32>(texSrt, 0x10) = 0x3F800000;
                } while ((u32)i < (u32)texSrtCount);
            }
            s32 memoryCapacity2 = mMemoryCapacity;
            s32 countWithAlphaCompare = mMemoryCount & ~0x200 | memoryCapacity2 & 0x200;
            mMemoryCount = countWithAlphaCompare;
            if ((countWithAlphaCompare & 0x200) != 0) {
                s32 v10 = (u32)(memoryCapacity2 << 0x1C) >> 0x1E;
                s32 alphaCompare = (s32)((u8*)mTexMaps + (0xC & (u32)memoryCapacity2 >> 2) + ((u32)(memoryCapacity2 << 0x1E) >> 0x19) + v10 * 20);
                field<u8>(alphaCompare, 0x0) = 7;
                field<f32>(alphaCompare, 0x4) = 0.0f;
            }
            s32 memoryCapacity3 = mMemoryCapacity;
            s32 countWithBlendMode = mMemoryCount & ~0x400 | memoryCapacity3 & 0x400;
            mMemoryCount = countWithBlendMode;
            if ((countWithBlendMode & 0x400) != 0) {
                s32 v13 = (u32)(memoryCapacity3 << 0x1C) >> 0x1E;
                s32 blendMode = (s32)((u8*)mTexMaps + (8 & (u32)memoryCapacity3 >> 6) + ((u32)(memoryCapacity3 << 0x1E) >> 0x19) + v13 * 20 + (0xC & (u32)memoryCapacity3 >> 2));
                field<u8>(blendMode, 0x0) = 0;
                field<u8>(blendMode, 0x1) = 4;
                field<u8>(blendMode, 0x2) = 5;
                field<u8>(blendMode, 0x3) = 0;
            }
        }
    }
}

void nw::lyt::Material::setTevStageNum(u32 tevStageNum)
{
    if ((s32)tevStageNum != 0) {
        s32 memoryCapacity = mMemoryCapacity;
        s32 texSrtCapacity = (u32)(memoryCapacity << 0x1C) >> 0x1E;
        s32 tevStages = (s32)((u8*)mTexMaps + (4 & (u32)memoryCapacity >> 8) + ((u32)(memoryCapacity << 0x1E) >> 0x19) + texSrtCapacity * 20 + (0xC & (u32)memoryCapacity >> 2) + (8 & (u32)memoryCapacity >> 6));
        s32 stageIndex = (u32)(mMemoryCount << 0x17) >> 0x1D;
        while ((u32)stageIndex < tevStageNum) {
            s32 stageWordOffset = stageIndex * 3;
            s32 tevStage = tevStages + (stageWordOffset << 2);
            if (tevStages + (stageWordOffset << 2) != 0) {
                field<s32>(tevStage, 0x0) &= ~0xF000000;
                field<s32>(tevStage, 0x4) &= ~0xF000000;
                field<s32>(tevStage, 0x0) = (u32)field<s32>(tevStage, 0x0) >> 0xC << 0xC | 0x555;
                field<s32>(tevStage, 0x4) = (u32)field<s32>(tevStage, 0x4) >> 0xC << 0xC | 0x555;
                field<s32>(tevStage, 0x0) &= (s32)0xFF000FFF;
                field<s32>(tevStage, 0x4) &= (s32)0xFF000FFF;
                field<s32>(tevStage, 0x0) &= ~0x30000000;
                field<s32>(tevStage, 0x4) &= ~0x30000000;
                field<s32>(tevStage, 0x8) = field<s32>(tevStage, 0x8) & ~0xFF | 0x11;
                field<s32>(tevStage, 0x0) &= ~0x40000000;
                field<s32>(tevStage, 0x4) &= ~0x40000000;
            }
            stageIndex++;
        }
    }
    mMemoryCount = 0x1C0 & tevStageNum << 6 | mMemoryCount & ~0x1C0;
}

void nw::lyt::Material::unbindAnimation(nw::lyt::AnimTransform* anim)
{
    nw::lyt::unbindAnimationLinks(&mAnimLinks, anim);
}

void nw::lyt::Material::init()
{
    field<s32>(this, 0x10) = 0;
    field<s32>(this, 0x14) = -1;
    field<s32>(this, 0x18) = -1;
    mMemoryCapacity &= (-0x800);
    mMemoryCount &= (-0x800);
    mFlags = 0;
    mTexMaps = NULL;
}

void nw::lyt::Material::animate()
{
    s32 isEnd;
    nw::ut::internal::LinkListNode* next = mAnimLinks.mNode.mNext;
    s32 isListEnd = next != &mAnimLinks.mNode ? 0 : 1;
    if ((isListEnd ^ 1) != 0) {
        do {
            u8 isDisabled = field<u8>(next, 0xE);
            s32 isEnabled = 1 >= isDisabled ? 1 - isDisabled : 0;
            if (isEnabled != 0) {
                s32 animTransform = field<s32>(next, 0x8);
                vcall<void>(animTransform, 0xC, field<u16>(next, 0xC), (s32)this);
            }
            next = next->mNext;
            isEnd = next != &mAnimLinks.mNode ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
}
