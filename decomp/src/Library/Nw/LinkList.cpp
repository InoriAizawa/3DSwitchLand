#include "Library/Nw/LinkList.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nw/AnimObjectType.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/GfxTextureMapperCommands.hpp"
#include "Library/Nw/LightAnimValue.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/MaterialSetup.hpp"
#include "Library/Nw/MultiVoiceManagerDestroy.hpp"
#include "Library/Nw/ResAnimGroupMember.hpp"
#include "Library/Nw/ResTextureSampler.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Nw/TextureMapperCommands.hpp"
#include "Library/Nw/TextureMapperTexture.hpp"
#include "Library/Nw/TransformAnimValue.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/SoundHeap.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sAllocatedFillValue;
extern s32 sFreedFillValue;

// Writes an animated value to its target, and what is worked out from it: colors as bytes, normalized directions, flags of transforms.
void nw::gfx::setAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value)
{
    nw::gfx::TextureMapperCommands textureMapperCommands;
    nw::anim::ResAnimGroupMemberPtr samplerPtr;
    nw::gfx::ResTexture* texture;
    s32 memberType;
    s8 isVisible;
    s32 visibilityAddress;
    s32 viewUpdaterType;
    s8 isLightEnabled;
    s32 memberType4;
    s32 transformFlags;
    s32 samplerOffset;
    s32 sampler;
    u32 samplerColor;
    s32 mapperOffset;
    s32 mapper;
    nw::anim::ResAnimGroupMember* resMember = member->mMember;
    switch (resMember->mObjectType) {
    case cAnimObjectType_Bone:
        nw::gfx::setTransformAnimValue((nw::gfx::CalculatedTransform*)target, (nw::math::Transform3*)value);
        transformFlags = field<s32>(target, 0x3C);
        if ((8 & ~transformFlags) != 0) {
            field<s32>(target, 0x3C) = transformFlags & ~0x600;
            f32 scaleX = field<f32>(target, 0x30);
            if (scaleX == field<f32>(target, 0x34) && scaleX == field<f32>(target, 0x38)) {
                s32 newTransformFlags = transformFlags & ~0x600 | 0x400;
                field<s32>(target, 0x3C) = newTransformFlags;
                if (field<s32>(target, 0x30) == 0x3F800000) field<s32>(target, 0x3C) = newTransformFlags | 0x200;
            }
        }
        ((nw::gfx::CalculatedTransform*)target)->updateRotateIdentityFlagByDiagonal();
        ((nw::gfx::CalculatedTransform*)target)->updateTranslateZeroFlag();
        ((nw::gfx::CalculatedTransform*)target)->updateIdentityFlags();
        return;
    case cAnimObjectType_MaterialColor:
        samplerPtr.mMember = resMember;
        nw::gfx::setMaterialColorAnimValue(&samplerPtr, target, value);
        return;
    case cAnimObjectType_TextureSampler:
        samplerOffset = field<s32>(target, 0xC);
        sampler = (s32)(samplerOffset == 0 ? NULL : (u8*)target + samplerOffset + 0xC);
        samplerPtr.mMember = (nw::anim::ResAnimGroupMember*)sampler;
        resMember = (nw::anim::ResAnimGroupMember*)resMember->mMemberType;
        if (resMember) return;
        copy<4>((void*)(sampler + 0xC), value);
        samplerColor = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)samplerPtr.mMember + 0xC));
        nw::gfx::getTextureMapperCommands(&textureMapperCommands, (nw::gfx::ResTextureSampler**)&samplerPtr);
        textureMapperCommands.mCommands[2] = samplerColor;
        return;
    case cAnimObjectType_TextureMapper:
        samplerPtr.mMember = (nw::anim::ResAnimGroupMember*)target;
        mapperOffset = field<s32>(value, 0x0);
        resMember = (nw::anim::ResAnimGroupMember*)resMember->mMemberType;
        mapper = (s32)(mapperOffset == 0 ? NULL : (u8*)value + mapperOffset);
        if (resMember) return;
        texture = (nw::gfx::ResTexture*)field<s32>(mapper, 0x1C);
        if (texture) texture = (nw::gfx::ResTexture*)((u8*)texture + mapper + 0x1C);
        nw::gfx::setTextureMapperTexture((nw::gfx::ResTextureMapper**)&samplerPtr, texture);
        return;
    case cAnimObjectType_BlendOperation:
        resMember = (nw::anim::ResAnimGroupMember*)resMember->mMemberType;
        if (resMember) return;
        copy<4>((u8*)target + 0x4, value);
        field<s32>(target, 0x24) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0x4));
        return;
    case cAnimObjectType_TextureCoordinator:
        samplerPtr.mMember = resMember;
        nw::gfx::setTextureCoordinatorAnimValue(&samplerPtr, target, value);
        return;
    case cAnimObjectType_Model:
        memberType = resMember->mMemberType;
        if (memberType == 0) {
            resMember = (nw::anim::ResAnimGroupMember*)field<u8>(value, 0x0);
            field<u8>(target, 0x30) = (s32)resMember;
            return;
        }
        if (memberType == 1) {
            memberType = field<u8>(value, 0x0);
            field<u8>(target, 0x1F6) = memberType;
        }
        return;
    case cAnimObjectType_Mesh:
        isVisible = field<s8>(value, 0x0);
        visibilityAddress = (s32)((u8*)target + 0x24);
        break;
    case cAnimObjectType_MeshNodeVisibility:
        isVisible = field<s8>(value, 0x0);
        visibilityAddress = (s32)((u8*)target + 0x4);
        break;
    case cAnimObjectType_TransformNode:
        resMember = (nw::anim::ResAnimGroupMember*)resMember->mMemberType;
        if (resMember) return;
        nw::gfx::setTransformAnimValue((nw::gfx::CalculatedTransform*)((u8*)target + 0x4C), (nw::math::Transform3*)value);
        field<s32>(target, 0x88) |= 0x800;
        return;
    case cAnimObjectType_CameraViewUpdater:
        viewUpdaterType = field<s32>(target, 0x0);
        if (viewUpdaterType == (s32)(s32)0x80000000) {
            s32 memberType2 = resMember->mMemberType;
            if (memberType2 != 0) {
                if (memberType2 == 1) field<f32>(target, 0x14) = field<f32>(value, 0x0);
                return;
            }
        } else if (viewUpdaterType == 0x20000000) {
            resMember = (nw::anim::ResAnimGroupMember*)resMember->mMemberType;
            if ((u32)(s32)resMember != (u32)3) return;
        } else {
            if (viewUpdaterType != 0x40000000) return;
            s32 memberType3 = resMember->mMemberType;
            if (memberType3 != 0) {
                if (memberType3 == 2) {
                    memberType3 = (s32)((u8*)target + 0x14);
                    copy<3>((void*)memberType3, value);
                }
                return;
            }
        }
        copy<3>((u8*)target + 0x8, value);
        return;
    case cAnimObjectType_CameraProjectionUpdater:
        samplerPtr.mMember = resMember;
        nw::gfx::setCameraProjectionAnimValue(&samplerPtr, target, value);
        return;
    case cAnimObjectType_Light:
        isLightEnabled = field<s8>(value, 0x0);
        if (resMember->mMemberType == 0) field<u8>(target, 0xB4) = isLightEnabled;
        return;
    case cAnimObjectType_FragmentLight:
        samplerPtr.mMember = resMember;
        nw::gfx::setFragmentLightAnimValue(&samplerPtr, target, value);
        return;
    case cAnimObjectType_VertexLight:
        samplerPtr.mMember = resMember;
        nw::gfx::setVertexLightAnimValue(&samplerPtr, target, value);
        return;
    case cAnimObjectType_HemiSphereLight:
        samplerPtr.mMember = resMember;
        nw::gfx::setHemiSphereLightAnimValue(&samplerPtr, target, value);
        return;
    case cAnimObjectType_AmbientLight:
        resMember = (nw::anim::ResAnimGroupMember*)resMember->mMemberType;
        if (resMember) return;
        copy<4>((u8*)target + 0xB8, value);
        field<s32>(target, 0xC8) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0xB8));
        return;
    case cAnimObjectType_Fog:
        memberType4 = resMember->mMemberType;
        if (memberType4 == 0) {
            memberType4 = (s32)((u8*)target + 0xB4);
            copy<4>((void*)memberType4, value);
        }
        return;
    default:
        return;
    }
    field<u8>(visibilityAddress, 0x0) = isVisible;
    return;
}

// Option 1 clears memory that is given out, option 2 fills it with a value that shows up when debugging.
void nw::ut::FrameHeap::fillAllocated(void* start, s32 size)
{
    s32 options = mOptions;
    if ((options & 1) != 0) {
        __aeabi_memclr(start, size);
        return;
    }
    if ((options & 2) == 0) return;
    __aeabi_memset(start, size, sAllocatedFillValue);
}

void nw::ut::FrameHeap::fillFreed(void* start, s32 size)
{
    if ((mOptions & 2) == 0) return;
    __aeabi_memset(start, size, sFreedFillValue);
}

nw::ut::internal::LinkListNode* nw::ut::internal::LinkListImpl::eraseRange(nw::ut::internal::LinkListNode* begin, nw::ut::internal::LinkListNode* end)
{
    nw::ut::internal::LinkListNode* next;
    if (begin != end) {
        do {
            next = begin->mNext;
            nw::ut::internal::LinkListNode* prev = begin->mPrev;
            next->mPrev = prev;
            prev->mNext = next;
            mCount = (s32)mCount - 1;
            begin->mNext = NULL;
            begin->mPrev = NULL;
            begin = next;
        } while (next != end);
    }
    return end;
}

void nw::snd::internal::driver::SoundThread::unregisterPlayerCallback(nw::snd::internal::driver::PlayerCallback* callback)
{
    mPlayerCallbacks.erase(&callback->mCallbackLink);
}

void nw::ut::internal::LinkListImpl::erase(nw::ut::internal::LinkListNode* node)
{
    nw::ut::internal::LinkListNode* next = node->mNext;
    nw::ut::internal::LinkListNode* prev = node->mPrev;
    next->mPrev = prev;
    prev->mNext = next;
    mCount = (s32)mCount - 1;
    node->mNext = NULL;
    node->mPrev = NULL;
}

void nw::snd::internal::driver::MultiVoiceManager::free(nw::snd::internal::driver::MultiVoice* voice)
{
    mPriorityList.erase(&voice->mLink);
    mFreeList.insert(&mFreeList.mNode, &voice->mLink);
}

void nw::ut::internal::LinkListImpl::insert(nw::ut::internal::LinkListNode* at, nw::ut::internal::LinkListNode* node)
{
    nw::ut::internal::LinkListNode* prev = at->mPrev;
    node->mNext = at;
    node->mPrev = prev;
    at->mPrev = node;
    prev->mNext = node;
    mCount = (s32)mCount + 1;
}

// Finds the innermost heap that the address lies in.
nw::ut::FrameHeap* nw::ut::FrameHeap::findContaining(nw::ut::internal::LinkListImpl* heaps, void* address)
{
    nw::ut::internal::LinkListNode* heapLink;
    nw::ut::internal::LinkListNode* nextLink = heaps->mNode.mNext;
    s32 v = nextLink != &heaps->mNode ? 0 : 1;
    if ((v ^ 1) != 0) {
        for (;;) {
            heapLink = nextLink;
            nextLink = nextLink->mNext;
            nw::ut::internal::LinkListNode* linkListNode2 = nextLink;
            if ((u32)field<s32>(heapLink, 0x8) <= (u32)(s32)address && (u32)field<s32>(heapLink, 0xC) > (u32)(s32)address) break;
            s32 v2 = linkListNode2 != &heaps->mNode ? 0 : 1;
            if ((v2 ^ 1) == 0) return NULL;
        }
        nw::ut::FrameHeap* heap = nw::ut::FrameHeap::findContaining((nw::ut::internal::LinkListImpl*)((u8*)heapLink + 0x14), address);
        if (!heap) heap = (nw::ut::FrameHeap*)((u8*)heapLink + -0x4);
        return heap;
    }
    return NULL;
}
