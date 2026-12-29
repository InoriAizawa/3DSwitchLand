#include "Library/Nw/ResExtUserDataList.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimTransform.hpp"
#include "Library/Nw/Drawer.hpp"
#include "Library/Nw/LayoutTexMap.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/Material.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

// out = matrix x translation x scale.
void nw::math::multTranslateScale(sead::Matrix34f* out, sead::Matrix34f* matrix, sead::Vector2f* scale, sead::Vector3f* translate)
{
    f32 m = matrix->m[0][0];
    f32 m2 = matrix->m[0][1];
    f32 m4 = matrix->m[0][2];
    f32 m5 = matrix->m[1][0];
    f32 m6 = matrix->m[1][1];
    f32 m7 = matrix->m[1][2];
    f32 m8 = matrix->m[2][0];
    f32 m9 = matrix->m[2][1];
    f32 m3 = matrix->m[2][2];
    f32 translateX = translate->x;
    f32 y = translate->y;
    f32 z = translate->z;
    f32 translatedX = matrix->m[0][3] + m * translateX + m2 * y + m4 * z;
    f32 x3 = scale->x;
    f32 y2 = scale->y;
    f32 translatedY = matrix->m[1][3] + m5 * translateX + m6 * y + m7 * z;
    f32 translatedZ = matrix->m[2][3] + m8 * translateX + m9 * y + m3 * z;
    out->m[0][0] = m * x3;
    out->m[0][1] = m2 * y2;
    out->m[0][2] = m4;
    out->m[0][3] = translatedX;
    out->m[1][0] = m5 * x3;
    out->m[1][1] = m6 * y2;
    out->m[1][2] = m7;
    out->m[1][3] = translatedY;
    out->m[2][0] = m8 * x3;
    out->m[2][1] = m9 * y2;
    out->m[2][2] = m3;
    out->m[2][3] = translatedZ;
}

// The upper left corner, as the base position says where the pane's origin lies.
F2 nw::lyt::Pane::getVtxPos()
{
    u8 basePosition = mBasePosition;
    f32 y = 0.0f;
    f32 x = y;
    s32 quotient = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)basePosition)) >> 32) >> 1;
    s32 horizontalPosition = (u8)(quotient - (quotient << 2) + basePosition);
    if (horizontalPosition == 1) {
        x = mSize.x * -0.5f;
    } else if (horizontalPosition == 2) {
        x = -mSize.x;
    }
    s32 verticalPosition = (u32)(basePosition * 0xAB) >> 9;
    if (verticalPosition == 1) {
        y = mSize.y * 0.5f;
    } else if (verticalPosition == 2) {
        y = mSize.y;
    }
    return pack(x, y);
}

nw::lyt::Pane::Pane(nw::lyt::ResPane* resPane)
{
    s32 v3;
    s32 v4;
    f32 y;
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    mChildren.mCount = 0;
    mChildren.mNode.mNext = &mChildren.mNode;
    mChildren.mNode.mPrev = &mChildren.mNode;
    mAnimations.mCount = 0;
    mAnimations.mNode.mNext = &mAnimations.mNode;
    mAnimations.mNode.mPrev = &mAnimations.mNode;
    mSize.x = 0.0f;
    mSize.y = 0.0f;
    init();
    const char* p = &mName[0];
    mBasePosition = resPane->mBasePosition;
    const char* p2 = &resPane->mName[0];
    s32 i = 0;
    do {
        const char* p3 = p;
        p = &p[1];
        *((char*)p3) = *p2;
        char p22 = p2[1];
        p2 = &p2[1];
        i++;
        if (p22 == 0) break;
        v3 = 16 >= 16 ? 16 : 16;
    } while ((u32)v3 > (u32)i);
    *((char*)p) = 0;
    const char* p4 = &resPane->mUserData[0];
    const char* p5 = &mUserData[0];
    s32 j = 0;
    do {
        const char* p6 = p5;
        p5 = &p5[1];
        *((char*)p6) = *p4;
        char p42 = p4[1];
        p4 = &p4[1];
        j++;
        if (p42 == 0) break;
        v4 = 8 >= 8 ? 8 : 8;
    } while ((u32)v4 > (u32)j);
    *((char*)p5) = 0;
    y = resPane->mTranslate.y;
    f32 z = resPane->mTranslate.z;
    mTranslate.x = resPane->mTranslate.x;
    mTranslate.y = y;
    mTranslate.z = z;
    f32 y2 = resPane->mRotate.y;
    f32 z2 = resPane->mRotate.z;
    mRotate.x = resPane->mRotate.x;
    mRotate.y = y2;
    mRotate.z = z2;
    f32 y3 = resPane->mScale.y;
    mScale.x = resPane->mScale.x;
    mScale.y = y3;
    mSize = resPane->mSize;
    u8 alpha = resPane->mAlpha;
    mAlpha = alpha;
    mGlobalAlpha = alpha;
    mFlags = resPane->mFlags;
}

void nw::lyt::Pane::animateSelf(s32 options)
{
    nw::ut::internal::LinkListNode* next = mAnimations.mNode.mNext;
    s32 v = (next != &mAnimations.mNode ? 0 : 1) ^ 1;
    s32 v2 = (next >= &mAnimations.mNode);
    while (v != 0) {
        u8 v3 = field<u8>(next, 0xE);
        s32 v4 = 1 >= v3 ? 1 - v3 : 0;
        if (v4 != 0) {
            s32 v5 = field<s32>(next, 0x8);
            vcall<void>(v5, 0x8, field<u16>(next, 0xC), (s32)this);
        }
        next = next->mNext;
        v = (next != &mAnimations.mNode ? 0 : 1) ^ 1;
        v2 = (next >= &mAnimations.mNode);
    }
    s32 v8 = mFlags & 1;
    if (v8 != 0) v8 = 1;
    if ((options & ~v8 & 1) == 0) {
        s32 materialNum = getMaterialNum();
        for (s32 i = 0; (u32)i < (u32)materialNum; i++) {
            nw::lyt::Material* material = getMaterial(i);
            if (material) material->animate();
        }
    }
}

void nw::lyt::Pane::removeChild(nw::lyt::Pane* child)
{
    mChildren.erase(&child->mLink);
    child->mParent = NULL;
}

void nw::lyt::Pane::calculateMtx(nw::lyt::DrawInfo* drawInfo)
{
    f32 b102c;
    f32 b1028;
    f32 b3c;
    f32 b38;
    f32 b34;
    f32 b30;
    f32 b2c;
    f32 b28;
    sead::Vector2f vector;
    f32 z;
    u8 alpha;
    s32 v8;
    s32 v12;
    u8 flags = mFlags;
    if ((flags & 1) == 0) {
        s32 calculatesInvisible = drawInfo->mFlags & 4;
        if ((s32)((u32)calculatesInvisible >> 2) == 0) return;
    }
    if ((flags & 128) == 0) {
        nw::lyt::Pane* parent = mParent;
        sead::Matrix34f* matrix34f = !parent ? &drawInfo->mViewMtx : &parent->mGlobalMtx;
        if ((flags & 64) == 0) {
            f32 x = mScale.x;
            f32 y = mScale.y;
            s32 isLocationAdjusted = drawInfo->mFlags & 2;
            s32 v3 = 1;
            if ((s32)((u32)isLocationAdjusted >> 1) != 0 && (mFlags & 4) != 0) {
                v3 = 2;
                x = drawInfo->mLocationAdjustScale.x * x;
                y = drawInfo->mLocationAdjustScale.y * y;
            }
            vector.x = x;
            vector.y = y;
            f32 x2 = mRotate.x;
            if (x2 == 0.0f && mRotate.y == 0.0f) {
                z = mRotate.z;
                if (z == 0.0f) {
                    nw::math::multTranslateScale(&mGlobalMtx, matrix34f, &vector, &mTranslate);
                    goto LA7;
                }
                u8 flags2 = mFlags;
                if ((s32)((u32)(flags2 << 0x1A) >> 0x1E) != v3) {
                    mFlags = flags2 & 0xCF | v3 << 4;
                    nw::math::SinCosFIdx(&b28, &b2c, z * 0.7111111f);
                    f32 y2 = vector.y;
                    f32 x10 = vector.x;
                    f32 x11 = b2c;
                    f32 x12 = b28;
                    mMtx.m[0][0] = x10 * x11;
                    mMtx.m[0][1] = -y2 * x12;
                    mMtx.m[0][2] = 0.0f;
                    mMtx.m[0][3] = mTranslate.x;
                    mMtx.m[1][0] = x10 * x12;
                    mMtx.m[1][1] = y2 * x11;
                    mMtx.m[1][2] = 0.0f;
                    mMtx.m[1][3] = mTranslate.y;
                    mMtx.m[2][0] = 0.0f;
                    mMtx.m[2][1] = 0.0f;
                    mMtx.m[2][2] = 1.0f;
                    mMtx.m[2][3] = mTranslate.z;
                }
            } else {
                u8 flags3 = mFlags;
                if ((s32)((u32)(flags3 << 0x1A) >> 0x1E) != v3) {
                    mFlags = flags3 & 0xCF | v3 << 4;
                    nw::math::SinCosFIdx(&b1028, &b102c, x2 * 0.7111111f);
                    nw::math::SinCosFIdx(&b30, &b34, mRotate.y * 0.7111111f);
                    nw::math::SinCosFIdx(&b38, &b3c, mRotate.z * 0.7111111f);
                    f32 x22 = b102c;
                    f32 x23 = b38;
                    f32 x24 = b3c;
                    f32 x25 = b1028;
                    f32 x26 = b30;
                    f32 x27 = b34;
                    f32 x28 = vector.x;
                    f32 y3 = vector.y;
                    mMtx.m[0][0] = x28 * (x27 * x24);
                    mMtx.m[0][1] = y3 * (x25 * x26 * x24 - x22 * x23);
                    mMtx.m[0][2] = x22 * x24 * x26 + x25 * x23;
                    mMtx.m[0][3] = mTranslate.x;
                    mMtx.m[1][0] = x28 * (x27 * x23);
                    mMtx.m[1][1] = y3 * (x22 * x24 + x25 * x26 * x23);
                    mMtx.m[1][2] = x22 * x23 * x26 - x25 * x24;
                    mMtx.m[1][3] = mTranslate.y;
                    mMtx.m[2][0] = x28 * -x26;
                    mMtx.m[2][1] = y3 * (x25 * x27);
                    mMtx.m[2][2] = x22 * x27;
                    mMtx.m[2][3] = mTranslate.z;
                }
            }
        }
        nn::math::MTX34Mult(&mGlobalMtx, matrix34f, &mMtx);
    }
LA7:;
    if ((drawInfo->mFlags & 1) != 0) {
        if (!mParent) {
            mGlobalAlpha = mAlpha;
            if ((mFlags & 2) == 0) goto LE0;
        } else {
            mGlobalAlpha = toUInt(drawInfo->mGlobalAlpha * (f32)(u32)mAlpha);
            if ((mFlags & 2) == 0) goto LE0;
        }
    } else {
        mGlobalAlpha = mAlpha;
        if ((mFlags & 2) == 0) goto LE0;
    }
    alpha = mAlpha;
    if (alpha != 0xFF) {
        f32 globalAlpha = drawInfo->mGlobalAlpha;
        u8 flags4 = drawInfo->mFlags;
        drawInfo->mGlobalAlpha = (f32)(u32)alpha * globalAlpha * 0.003921569f;
        drawInfo->mFlags = flags4 | 1;
        nw::ut::internal::LinkListNode* next = mChildren.mNode.mNext;
        s32 v5 = next != &mChildren.mNode ? 0 : 1;
        if ((v5 ^ 1) != 0) {
            do {
                vcall<void>(((u8*)next + -0x4), 0x5C, (s32)drawInfo);
                next = next->mNext;
                v8 = next != &mChildren.mNode ? 0 : 1;
            } while ((v8 ^ 1) != 0);
        }
        drawInfo->mGlobalAlpha = globalAlpha;
        drawInfo->mFlags = drawInfo->mFlags & ~1 | flags4 & 1;
        return;
    }
LE0:;
    nw::ut::internal::LinkListNode* next2 = mChildren.mNode.mNext;
    s32 v9 = next2 != &mChildren.mNode ? 0 : 1;
    if ((v9 ^ 1) != 0) {
        do {
            vcall<void>(((u8*)next2 + -0x4), 0x5C, (s32)drawInfo);
            next2 = next2->mNext;
            v12 = next2 != &mChildren.mNode ? 0 : 1;
        } while ((v12 ^ 1) != 0);
    }
}

void nw::lyt::Pane::bindAnimation(nw::lyt::AnimTransform* animation, bool isRecursive, bool isDisabled)
{
    animation->bind(this, isRecursive, isDisabled);
}

nw::lyt::Pane* nw::lyt::Pane::findPaneByName(const char* name, bool isRecursive)
{
    nw::lyt::Pane* pane;
    s32 v5;
    bool isFound = nw::lyt::equalsPaneName(&mName[0], name);
    if (!isFound) {
        if (isRecursive) {
            nw::ut::internal::LinkListNode* next = mChildren.mNode.mNext;
            s32 v3 = next != &mChildren.mNode ? 0 : 1;
            if ((v3 ^ 1) != 0) {
                do {
                    pane = (nw::lyt::Pane*)vcall<s32>(((u8*)next + -0x4), 0x2C, (s32)name, isRecursive);
                    if (pane) return pane;
                    next = next->mNext;
                    v5 = next != &mChildren.mNode ? 0 : 1;
                } while ((v5 ^ 1) != 0);
            }
        }
        return NULL;
    }
    pane = this;
    return pane;
}

void nw::lyt::Pane::setColorElement(s32 index, u8 value)
{
    if (index != 16) {
        setVtxColorElement(index, value);
        return;
    }
    mAlpha = value;
}

void nw::lyt::Pane::unbindAnimation(nw::lyt::AnimTransform* animation, bool isRecursive)
{
    s32 v6;
    unbindAnimationSelf(animation);
    if (isRecursive) {
        nw::ut::internal::LinkListNode* next = mChildren.mNode.mNext;
        s32 v3 = next != &mChildren.mNode ? 0 : 1;
        if ((v3 ^ 1) != 0) {
            do {
                vcall<void>(((u8*)next + -0x4), 0x40, (s32)animation, isRecursive);
                next = next->mNext;
                v6 = next != &mChildren.mNode ? 0 : 1;
            } while ((v6 ^ 1) != 0);
        }
    }
}

nw::lyt::Material* nw::lyt::Pane::findMaterialByName(const char* name, bool isRecursive)
{
    nw::lyt::Material* material6;
    nw::lyt::Material* material7;
    s32 v3;
    s32 materialNum = getMaterialNum();
    s32 i = 0;
    if (materialNum != 0) {
        for (;;) {
            material6 = getMaterial(i);
            if (material6 && nw::lyt::equalsMaterialName(&material6->mName[0], name)) break;
            i++;
            if ((u32)i >= (u32)materialNum) goto L1D;
        }
        material7 = material6;
        return material7;
    }
L1D:;
    if (isRecursive) {
        nw::ut::internal::LinkListNode* next = mChildren.mNode.mNext;
        s32 v = next != &mChildren.mNode ? 0 : 1;
        if ((v ^ 1) != 0) {
            do {
                material7 = (nw::lyt::Material*)vcall<s32>(((u8*)next + -0x4), 0x30, (s32)name, isRecursive);
                if (material7) return material7;
                next = next->mNext;
                v3 = next != &mChildren.mNode ? 0 : 1;
            } while ((v3 ^ 1) != 0);
        }
    }
    return NULL;
}

void nw::lyt::Pane::setVtxColorElement(s32 index, u8 value)
{

}

void nw::lyt::Pane::init()
{
    mParent = NULL;
    mFlags = 0;
    mExtUserDataList = NULL;
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&mMtx, &sIdentityMtx34);
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&mGlobalMtx, &sIdentityMtx34);
}

void nw::lyt::Pane::animate(s32 options)
{
    s32 v7;
    animateSelf(options);
    s32 isVisible = mFlags & 1;
    if (isVisible != 0) isVisible = 1;
    if ((options & ~isVisible & 1) == 0) {
        nw::ut::internal::LinkListNode* next = mChildren.mNode.mNext;
        s32 v4 = next != &mChildren.mNode ? 0 : 1;
        if ((v4 ^ 1) != 0) {
            do {
                vcall<void>(((u8*)next + -0x4), 0x34, options);
                next = next->mNext;
                v7 = next != &mChildren.mNode ? 0 : 1;
            } while ((v7 ^ 1) != 0);
        }
    }
}

bool nw::lyt::equalsPaneName(const char* a, const char* b)
{
    s32 difference = strncmp(a, b, 16);
    return 1 >= (u32)difference ? 1 - difference : 0;
}

void nw::lyt::Pane::unbindAnimationSelf(nw::lyt::AnimTransform* animation)
{
    s32 materialNum = getMaterialNum();
    for (s32 i = 0; (u32)i < (u32)materialNum; i++) {
        nw::lyt::Material* material = getMaterial(i);
        if (material) material->unbindAnimation(animation);
    }
    nw::lyt::unbindAnimationLinks(&mAnimations, animation);
}

// Without an animation, unbinds all of them.
void nw::lyt::unbindAnimationLinks(nw::ut::internal::LinkListImpl* links, nw::lyt::AnimTransform* animation)
{
    s32 v4;
    nw::ut::internal::LinkListNode* next = links->mNode.mNext;
    s32 v = next != &links->mNode ? 0 : 1;
    if ((v ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* node = next;
            next = next->mNext;
            if (!animation || (u32)field<s32>(node, 0x8) == (u32)(s32)animation) {
                links->eraseNode(node);
                field<s32>(node, 0x8) = 0;
                field<u16>(node, 0xC) = 0;
                field<u8>(node, 0xE) = 0;
            }
            v4 = next != &links->mNode ? 0 : 1;
        } while ((v4 ^ 1) != 0);
    }
}

nw::lyt::Material* nw::lyt::Pane::getMaterial(s32 index)
{
    return NULL;
}

nw::ut::Rect nw::lyt::Pane::getPaneRect()
{
    nw::ut::Rect result;
    f32 y = 0.0f;
    result.mLeft = y;
    result.mTop = y;
    result.mRight = y;
    result.mBottom = y;
    u8 basePosition = mBasePosition;
    f32 x = y;
    s32 quotient = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)basePosition)) >> 32) >> 1;
    s32 horizontalPosition = (u8)(quotient - (quotient << 2) + basePosition);
    if (horizontalPosition == 1) {
        x = mSize.x * -0.5f;
    } else if (horizontalPosition == 2) {
        x = -mSize.x;
    }
    s32 verticalPosition = (u32)(basePosition * 0xAB) >> 9;
    if (verticalPosition == 1) {
        y = mSize.y * 0.5f;
    } else if (verticalPosition == 2) {
        y = mSize.y;
    }
    result.mLeft = x;
    result.mTop = y;
    result.mRight = x + mSize.x;
    result.mBottom = y - mSize.y;
    return result;
}

u8 nw::lyt::Pane::getMaterialNum()
{
    return 0;
}

// Draws a pane and all its visible children.
void nw::lyt::drawPaneTree(nw::lyt::Pane* pane, nw::lyt::DrawInfo* drawInfo, nw::lyt::Drawer* drawer)
{
    pane->drawSelf(drawInfo, drawer);
    nw::ut::internal::LinkListNode* end = &pane->mChildren.mNode;
    for (nw::ut::internal::LinkListNode* node = end->mNext; node != end; node = node->mNext) {
        nw::lyt::Pane* child = (nw::lyt::Pane*)((u8*)node + -0x4);
        if ((child->mFlags & 1) != 0) nw::lyt::drawPaneTree(child, drawInfo, drawer);
    }
}

u16 nw::lyt::Pane::getExtUserDataNum()
{
    nw::lyt::ResExtUserDataList* extUserDataList = mExtUserDataList;
    if (extUserDataList) extUserDataList = (nw::lyt::ResExtUserDataList*)extUserDataList->mNum;
    return (s32)extUserDataList;
}

nw::ut::internal::RuntimeTypeInfo* nw::lyt::Pane::getRuntimeTypeInfo()
{
    return &sPaneTypeInfo;
}

void* nw::lyt::Pane::getExtUserDataArray()
{
    s32 extUserDataList = (s32)mExtUserDataList;
    if (extUserDataList != 0) extUserDataList += 0xC;
    return (void*)extUserDataList;
}

void nw::lyt::Pane::drawSelf(nw::lyt::DrawInfo* drawInfo, nw::lyt::Drawer* drawer)
{

}
