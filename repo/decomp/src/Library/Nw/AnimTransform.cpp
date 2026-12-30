#include "Library/Nw/TexMap.hpp"

#include "Library/Nw/AnimTransform.hpp"
#include "Library/Nw/AnimationLink.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/Material.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/ResHermiteKey.hpp"
#include "Library/Nw/ResourceAccessor.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/TextureLoader.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003AF4A8[];
extern u8 data_003AF4B0[];

void nw::lyt::TexMap::updateRegisterValues()
{
    s32 b1c[3];
    s32 b10[2];
    s32 v;
    u32 flags = mFlags;
    switch (flags << 0x14 >> 0x1C) {
    case 0:
        v = 7;
        break;
    case 1:
        v = 8;
        break;
    case 2:
        v = 9;
        break;
    case 3:
        v = 5;
        break;
    case 4:
        v = 6;
        break;
    case 5:
        v = 3;
        break;
    case 6:
        v = 1;
        break;
    case 7:
        v = 2;
        break;
    case 8:
        v = 4;
        break;
    case 9:
        v = 0;
        break;
    case 10:
        v = 0xC;
        break;
    case 11:
        v = 0xD;
        break;
    case 12:
        v = 0xA;
        break;
    case 13:
        v = 0xB;
        break;
    default:
        goto L32;
    }
    mHardwareFormat = v;
L32:;
    mTextureSize = mTextureHeight | mTextureWidth << 16;
    copy<2>(b10, (void*)data_003AF4A8);
    copy<3>(b1c, (void*)data_003AF4B0);
    s32 v2 = b10[(flags << 0x19 >> 0x1D)];
    s32 v3 = v2;
    s32 v4 = 2;
    s32 v5 = flags << 0x18 >> 0x1F << 1 | (v2 == 3 || v2 == 4 || v2 == 5 ? 1 : 0) << 2 | ((s32)mHardwareFormat != 0xC ? 0 : 2) << 4;
    if (v3 != v4) {
        v3 = v2;
        v4 = 5;
    }
    mTextureParam = v5 | b1c[(flags << 0x1C >> 0x1E)] << 8 | b1c[(flags & 3)] << 0xC | (v3 == v4 ? 1 : 0) << 0x18;
}

f32 nw::lyt::calcHermiteValue(nw::lyt::ResHermiteKey* keys, s32 keyNum, f32 frame)
{
    if (keyNum != 1) {
        if (keys->mFrame >= frame) return keys->mValue;
    } else if (keyNum >= 1) {
        return keys->mValue;
    }
    nw::lyt::ResHermiteKey* keysEnd = &keys[keyNum];
    if (field<f32>(keysEnd, -0xC) <= frame) return field<f32>(keysEnd, -0x8);
    s32 first = 0;
    s32 last = keyNum - 1;
    while (first != last - 1 && first != last) {
        s32 middle = (u32)(first + last) >> 1;
        if (!(keys[middle].mFrame >= frame)) {
            first = middle;
        } else {
            last = middle;
        }
    }
    nw::lyt::ResHermiteKey* prevKey = &keys[first];
    keys = &keys[last];
    f32 nextFrame = keys->mFrame;
    if (!(-0.001f < frame - nextFrame) || !(frame - nextFrame < 0.001f)) {
        f32 prevFrame = prevKey->mFrame;
        f32 inverseLength = 1.0f / (nextFrame - prevFrame);
        f32 x2 = (frame - prevFrame) * (frame - prevFrame) * inverseLength;
        f32 x3 = (frame - prevFrame) * (x2 * inverseLength);
        return (x3 * inverseLength * 2.0f - x2 * inverseLength * 3.0f + 1.0f) * prevKey->mValue + keys->mValue * (x3 * inverseLength * -2.0f + x2 * inverseLength * 3.0f) + prevKey->mSlope * (x3 - x2 * 2.0f + (frame - prevFrame)) + keys->mSlope * (x3 - x2);
    }
    if ((u32)last < (u32)(keyNum - 1) && nextFrame == field<f32>(keys, 0xC)) return field<f32>(keys, 0x10);
    return keys->mValue;
}

void nw::lyt::AnimTransform::setResource(nw::lyt::ResAnimBlock* resource, nw::lyt::ResourceAccessor* resourceAccessor)
{
    setResourceWithLinkNum(resource, resourceAccessor, resource->mContentNum);
}

void nw::lyt::AnimTransform::setResourceWithLinkNum(nw::lyt::ResAnimBlock* resource, nw::lyt::ResourceAccessor* resourceAccessor, u16 animLinkNum)
{
    s32 textureInfo[5];
    void* textures;
    mResource = resource;
    mTextures = NULL;
    u16 textureNum = resource->mTextureNum;
    if (textureNum != 0) {
        void* p = nw::lyt::allocMemory(textureNum * 0x14, 4);
        if (!p) {
            textures = NULL;
        } else {
            textures = p;
            for (s32 i = 0; (u32)i < textureNum; i++) {
                s32 v2 = i * 5;
                s32 texture = (s32)((u8*)textures + v2 * 4);
                if ((s32)((u8*)textures + v2 * 4) != 0) {
                    field<s32>(texture, 0x0) = 0;
                    field<s32>(texture, 0x4) = 0;
                    field<u16>(texture, 0x8) = 0;
                    field<u16>(texture, 0xA) = 0;
                    field<u16>(texture, 0xC) = 0;
                    field<u16>(texture, 0xE) = 0;
                }
            }
        }
        mTextures = (nw::lyt::TextureInfo*)textures;
        if (textures) {
            for (s32 j = 0; resource->mTextureNum > j; j++) {
                ((void (*)(s32, s32, s32))field<s32>(field<s32>(resourceAccessor, 0x0), 0x10))((s32)textureInfo, (s32)resourceAccessor, (s32)((u8*)resource + field<s32>(resource, j * 4 + 0x14) + 0x14));
                memcpy(&mTextures[j], textureInfo, 0x11);
            }
        }
    }
    void* animLinks = nw::lyt::allocMemory(animLinkNum << 4, 4);
    if (!animLinks) {
        animLinks = NULL;
    } else {
        for (s32 k = 0; (u32)k < animLinkNum; k++) {
            s32 link = (s32)((u8*)animLinks + k * 16);
            if ((s32)((u8*)animLinks + k * 16) != 0) {
                field<s32>(link, 0x0) = 0;
                field<s32>(link, 0x4) = 0;
                field<s32>(link, 0x8) = 0;
                field<u16>(link, 0xC) = 0;
                field<u8>(link, 0xE) = 0;
            }
        }
    }
    mAnimLinks = (nw::lyt::AnimationLink*)animLinks;
    if (animLinks) mAnimLinkNum = animLinkNum;
}

void nw::lyt::AnimTransform::bind(nw::lyt::Pane* pane, bool isRecursive, bool isDisabled)
{
    nw::lyt::AnimationLink* link = NULL;
    nw::lyt::AnimationLink* index = link;
    nw::lyt::ResAnimBlock* resource = mResource;
    s32 contentOffsets = (s32)((u8*)resource + resource->mContentOffsetsOffset);
    if (resource->mContentNum != 0) {
        do {
            const char* contentName = (const char*)((u8*)resource + field<s32>(contentOffsets, (s32)index * 4));
            if (contentName[21] != 0) {
                nw::lyt::Material* material = pane->findMaterialByName(contentName, isRecursive);
                if (material) {
                    if (!link) {
                        link = mAnimLinks;
                        if (!link) goto L4F;
                    }
                    while (&mAnimLinks[mAnimLinkNum] > link) {
                        if (!link->mAnimTransform) goto L50;
                        link = (nw::lyt::AnimationLink*)((u8*)link + 0x10);
                    }
                L4F:;
                    link = NULL;
                L50:;
                    if (link) {
                        link->mAnimTransform = this;
                        link->mIndex = (s32)index;
                        link->mIsDisabled = isDisabled;
                        material->addAnimationLink(link);
                        link = (nw::lyt::AnimationLink*)((u8*)link + 0x10);
                    }
                    if (!link) break;
                }
            } else {
                nw::lyt::Pane* target = pane->findPaneByName(contentName, isRecursive);
                if (target) {
                    if (!link) {
                        link = mAnimLinks;
                        if (!link) goto L2B;
                    }
                    while (&mAnimLinks[mAnimLinkNum] > link) {
                        if (!link->mAnimTransform) goto L2C;
                        link = (nw::lyt::AnimationLink*)((u8*)link + 0x10);
                    }
                L2B:;
                    link = NULL;
                L2C:;
                    if (link) {
                        link->mAnimTransform = this;
                        link->mIndex = (s32)index;
                        link->mIsDisabled = isDisabled;
                        target->addAnimationLink(link);
                        link = (nw::lyt::AnimationLink*)((u8*)link + 0x10);
                    }
                    if (!link) break;
                }
            }
            index = (nw::lyt::AnimationLink*)(u16)(s32)((u8*)index + 0x1);
        } while ((u32)resource->mContentNum > (u32)(s32)index);
    }
}

void nw::lyt::AnimTransform::animatePane(s32 index, nw::lyt::Pane* pane)
{
    s32 isShown;
    s32 v17;
    nw::lyt::ResAnimBlock* resource = mResource;
    s32 content = (s32)((u8*)resource + field<s32>(resource, resource->mContentOffsetsOffset + index * 4));
    for (s32 i = 0; field<u8>(content, 0x14) > i; i++) {
        s32 info = field<s32>(content, i * 4 + 0x18) + content;
        s32 kind = field<s32>(info, 0x0);
        if (kind + (s32)(s32)0xBEAFB3BD == 0) {
            f32 frame = mFrame;
            s32 j = 0;
            if (field<u8>(info, 0x4) > 0) {
                do {
                    s32 element = field<s32>(info, j * 4 + 0x8) + info;
                    u8 elementIndex = field<u8>(element, 0x1);
                    field<f32>(pane, elementIndex * 4 + 0x28) = nw::lyt::calcHermiteValue((nw::lyt::ResHermiteKey*)(field<s32>(element, 0x8) + element), field<u16>(element, 0x4), frame);
                    j++;
                    if (elementIndex < 8) pane->mFlags &= 0xCF;
                } while (field<u8>(info, 0x4) > j);
            }
        } else if (kind + (s32)(s32)0xBCAFB3BD == 0x60000) {
            f32 frame2 = mFrame;
            for (s32 k = 0; field<u8>(info, 0x4) > k; k++) {
                s32 colorElement = field<s32>(info, k * 4 + 0x8) + info;
                f32 color = nw::lyt::calcHermiteValue((nw::lyt::ResHermiteKey*)(field<s32>(colorElement, 0x8) + colorElement), field<u16>(colorElement, 0x4), frame2) + 0.5f;
                if (color > 255.0f) {
                    color = 255.0f;
                } else if (color < 0.0f) {
                    color = 0.0f;
                }
                pane->setColorElement(field<u8>(colorElement, 0x1), (u8)toUInt(color));
            }
        } else if (kind + (s32)(s32)0xBCA9B3BD == 0x6000000) {
            f32 frame3 = mFrame;
            s32 m = 0;
            if (field<u8>(info, 0x4) > 0) {
                do {
                    s32 visibilityElement = field<s32>(info, m * 4 + 0x8) + info;
                    s32 stepKeys = visibilityElement + field<s32>(visibilityElement, 0x8);
                    u16 keyNum = field<u16>(visibilityElement, 0x4);
                    if (keyNum != 1) {
                        if (!(field<f32>(stepKeys, 0x0) >= frame3)) goto L51;
                    } else if (keyNum < 1) {
                        goto L51;
                    }
                    isShown = field<u16>(stepKeys, 0x4);
                    goto L75;
                L51:;
                    v17 = stepKeys + (keyNum << 3);
                    if (field<f32>(v17, -0x8) <= frame3) {
                        isShown = field<u16>(v17, -0x4);
                    } else {
                        s32 first = 0;
                        s32 last = keyNum - 1;
                        while (first != last - 1 && first != last) {
                            s32 middle = (s32)(first + last + ((u32)(first + last) >> 0x1F)) >> 1;
                            if (!(field<f32>(stepKeys, middle * 8) > frame3)) {
                                first = middle;
                            } else {
                                last = middle;
                            }
                        }
                        s32 v21 = stepKeys + (last << 3);
                        f32 x12 = frame3 - field<f32>(v21, 0x0);
                        isShown = !(-0.001f < x12) || !(x12 < 0.001f) ? field<u16>(stepKeys, first * 8 + 0x4) : field<u16>(v21, 0x4);
                    }
                L75:;
                    m++;
                    pane->mFlags = (isShown == 0 ? isShown : 1) | pane->mFlags & 0xFE;
                } while (field<u8>(info, 0x4) > m);
            }
        }
    }
}

void nw::lyt::AnimTransform::animateMaterial(s32 index, nw::lyt::Material* material)
{
    s32 textureIndex;
    s32 v16;
    nw::lyt::ResAnimBlock* resource = mResource;
    if (resource) {
        s32 content = (s32)((u8*)resource + field<s32>(resource, resource->mContentOffsetsOffset + index * 4));
        for (s32 infoIndex = 0; field<u8>(content, 0x14) > infoIndex; infoIndex++) {
            s32 info = field<s32>(content, infoIndex * 4 + 0x18) + content;
            s32 kind = field<s32>(info, 0x0);
            if (kind + (s32)(s32)0xBCB2B3BD == 0) {
                f32 frame = mFrame;
                for (s32 i = 0; field<u8>(info, 0x4) > i; i++) {
                    s32 colorElement = field<s32>(info, i * 4 + 0x8) + info;
                    f32 color = nw::lyt::calcHermiteValue((nw::lyt::ResHermiteKey*)(field<s32>(colorElement, 0x8) + colorElement), field<u16>(colorElement, 0x4), frame) + 0.5f;
                    u8 colorIndex = field<u8>(colorElement, 0x1);
                    if (color < 0.0f) color = 0.0f;
                    if (color > 255.0f) color = 255.0f;
                    material->setColorElement(colorIndex, (u8)toUInt(color));
                }
            } else if (kind + (s32)(s32)0xAFB2B3BD == 0x70000) {
                nw::lyt::TextureInfo* textures = mTextures;
                if (textures) {
                    f32 frame2 = mFrame;
                    for (s32 j = 0; field<u8>(info, 0x4) > j; j++) {
                        s32 elementOffset = field<s32>(info, j * 4 + 0x8);
                        u8 texMapIndex = field<u8>(elementOffset, info);
                        if (texMapIndex < (u32)(material->mMemoryCount & 3)) {
                            s32 stepKeys = elementOffset + info + field<s32>(elementOffset, info + 0x8);
                            u16 keyNum = field<u16>(elementOffset, info + 0x4);
                            if (keyNum != 1) {
                                if (!(field<f32>(stepKeys, 0x0) >= frame2)) goto L88;
                            } else if (keyNum < 1) {
                                goto L88;
                            }
                            textureIndex = field<u16>(stepKeys, 0x4);
                            goto LAC;
                        L88:;
                            v16 = stepKeys + (keyNum << 3);
                            if (field<f32>(v16, -0x8) <= frame2) {
                                textureIndex = field<u16>(v16, -0x4);
                            } else {
                                s32 first = 0;
                                s32 last = keyNum - 1;
                                while (first != last - 1 && first != last) {
                                    s32 middle = (s32)(first + last + ((u32)(first + last) >> 0x1F)) >> 1;
                                    if (!(field<f32>(stepKeys, middle * 8) > frame2)) {
                                        first = middle;
                                    } else {
                                        last = middle;
                                    }
                                }
                                s32 v20 = stepKeys + (last << 3);
                                f32 x5 = frame2 - field<f32>(v20, 0x0);
                                textureIndex = !(-0.001f < x5) || !(x5 < 0.001f) ? field<u16>(stepKeys, first * 8 + 0x4) : field<u16>(v20, 0x4);
                            }
                        LAC:;
                            s32 v21 = textureIndex * 5;
                            s32 texture = (s32)((u8*)textures + v21 * 4);
                            s32 v23 = field<s32>(texture, 0x4);
                            if (v23 != 0) v23 = 1;
                            if (v23 != 0) {
                                nw::lyt::TexMap* texMaps = material->mTexMaps;
                                texMaps[texMapIndex].mTextureObject = field<s32>(textures, v21 * 4);
                                nw::lyt::TexMap* texMap = &texMaps[texMapIndex];
                                texMap->mPhysicalAddress = field<s32>(texture, 0x4);
                                texMap->mWidth = field<u16>(texture, 0x8);
                                texMap->mHeight = field<u16>(texture, 0xA);
                                texMap->mTextureWidth = field<u16>(texture, 0xC);
                                texMap->mTextureHeight = field<u16>(texture, 0xE);
                                texMap->mFlags = texMap->mFlags & ~0xF00 | 0xF00 & field<u8>(texture, 0x10) << 8;
                                texMap->updateRegisterValues();
                                material->mFlags &= 0xFB;
                            }
                        }
                    }
                }
            } else if (kind + (s32)(s32)0xAFABB3BD == 0x3000000) {
                f32 frame3 = mFrame;
                for (s32 k = 0; field<u8>(info, 0x4) > k; k++) {
                    s32 srtElement = field<s32>(info, k * 4 + 0x8) + info;
                    u8 srtIndex = field<u8>(srtElement, 0x0);
                    if (srtIndex < (u32)(material->mMemoryCapacity << 0x1C) >> 0x1E) {
                        u8 srtElementIndex = field<u8>(srtElement, 0x1);
                        f32 srtValue = nw::lyt::calcHermiteValue((nw::lyt::ResHermiteKey*)(field<s32>(srtElement, 0x8) + srtElement), field<u16>(srtElement, 0x4), frame3);
                        material->getTexSrts_002B9600()[srtIndex * 5 + srtElementIndex] = srtValue;
                        material->mFlags &= 0xFB;
                    }
                }
            }
        }
    }
}

nw::lyt::AnimTransform::AnimTransform()
{
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    mResource = NULL;
    mFrame = 0.0f;
    mTextures = NULL;
    mAnimLinks = NULL;
    mAnimLinkNum = 0;
}

void nw::lyt::Pane::addAnimationLink(nw::lyt::AnimationLink* link)
{
    mAnimations.insert(&mAnimations.mNode, &link->mLink);
}

// Five numbers for each texture matrix: translation, rotation and scale; they lie behind the texture maps.
f32* nw::lyt::Material::getTexSrts_002B9600()
{
    return (f32*)((u8*)mTexMaps + ((u32)(mMemoryCapacity << 0x1E) >> 0x19));
}

void nw::lyt::Material::setColorElement(s32 index, u8 value)
{
    if ((u32)index < 0x1C) {
        s32 v = (s32)((u8*)this + ((u32)index >> 2) * 4);
        if ((index & 3) == 0) {
            field<u8>(v, 0x10) = value;
            return;
        }
        if ((index & 3) == 1) {
            field<u8>(v, 0x11) = value;
            return;
        }
        if ((index & 3) == 2) {
            field<u8>(v, 0x12) = value;
            return;
        }
        if ((index & 3) == 3) field<u8>(v, 0x13) = value;
    }
}

void nw::lyt::Material::addAnimationLink(nw::lyt::AnimationLink* link)
{
    mAnimLinks.insert(&mAnimLinks.mNode, &link->mLink);
}
