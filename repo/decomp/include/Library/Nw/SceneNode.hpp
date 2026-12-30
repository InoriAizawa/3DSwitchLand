#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class AnimBinding; } }
namespace nw { namespace gfx { class ResTransformNode; } }
namespace nw { namespace gfx { class SceneNode; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// A node of the tree that a model, a light, a camera and so on are in.
// 0x4c bytes, as far as is known
class nw::gfx::SceneNode
{
public:
    virtual ~SceneNode(); // 002B4CA4 v00
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033CAF4 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual sead::Matrix34f* getWorldMtx(); // 0033CB00 v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 initialize(nw::os::IAllocator* allocator); // 002B3F68 v24
    s32 createChildren(nw::os::IAllocator* allocator); // 002B4138
    s32 createCallbacks(nw::os::IAllocator* allocator); // 002B4538
    s32 createAnimBinding(nw::os::IAllocator* allocator); // 002B4670
    static nw::gfx::SceneNode* create(nw::gfx::SceneNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator); // 002B4A88
    bool attachChild(nw::gfx::SceneNode* child); // 002B3FC4
    bool isDescendantOf(nw::gfx::SceneNode* node); // 00231EE8

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::ResTransformNode* mResource; // 8
    nw::gfx::SceneNode* mParent; // C
    nw::gfx::SceneNode* mChildrenOwner; // 10
    nw::os::IAllocator* mChildrenAllocator; // 14
    nw::gfx::SceneNode** mChildrenBegin; // 18
    nw::gfx::SceneNode** mChildrenEnd; // 1C
    u32 mChildrenCapacity; // 20
    u8 unk24[0x4];
    nw::gfx::AnimBinding* mAnimBinding; // 28
    bool mIsAnimBindingOwner; // 2C
    u8 unk2D[0x3];
    bool mIsVisible; // 30
    u8 unk31[0xb];
    nw::gfx::SceneNodeDescription mDescription; // 3C
};

inline nw::gfx::SceneNode::~SceneNode()
{
    nw::gfx::SceneNode* parent = mParent;
    if (parent) {
        nw::gfx::SceneNode** childrenBegin = parent->mChildrenBegin;
        nw::gfx::SceneNode** childrenEnd = parent->mChildrenEnd;
        while (childrenBegin != childrenEnd && *childrenBegin != this) {
            childrenBegin = &childrenBegin[1];
        }
        if (childrenBegin != childrenEnd) {
            nw::gfx::SceneNode** src = &childrenBegin[1];
            s32 restSize = (s32)((u8*)childrenEnd + -(s32)src);
            if (restSize >> 2 > 0) {
                if (restSize << 0x1D < 0) {
                    nw::gfx::SceneNode* p2 = *src;
                    src = &src[1];
                    if (p2 != this) {
                        *childrenBegin = p2;
                        childrenBegin = &childrenBegin[1];
                    }
                }
                s32 v2 = restSize >> 3;
                if (v2 != 0) {
                    do {
                        nw::gfx::SceneNode* p3 = *src;
                        if (p3 != this) {
                            *childrenBegin = p3;
                            childrenBegin = &childrenBegin[1];
                        }
                        nw::gfx::SceneNode* p4 = src[1];
                        src = &src[2];
                        if (p4 != this) {
                            *childrenBegin = p4;
                            childrenBegin = &childrenBegin[1];
                        }
                        v2--;
                    } while (v2 != 0);
                }
            }
        }
        nw::gfx::SceneNode** childrenEnd2 = parent->mChildrenEnd;
        parent->mChildrenEnd = childrenBegin;
        s32 isRemoved = (s32)(childrenEnd2 == childrenBegin ? (u8*)childrenEnd2 + -(s32)childrenBegin : (u8*)(void*)1);
        if (isRemoved != 0) mParent = NULL;
    }
    s32 callbacks = field<s32>(this, 0x34);
    if (callbacks != 0) {
        s32 callbackIt = field<s32>(callbacks, 0x8);
        s32 callbackEnd = field<s32>(callbacks, 0xC);
        while (callbackIt != callbackEnd) {
            s32 callback = field<s32>(callbackIt, 0x0);
            s32 v8 = field<s32>(callback, 0x4);
            if (v8 != 0) {
                vcall<void>(callback, 0x4);
                vcall<void>(v8, 0xC, callback);
            }
            callbackIt += 4;
        }
        s32 v13 = field<s32>(callbacks, 0x8);
        field<s32>(callbacks, 0xC) = v13;
        s32 v14 = field<s32>(callbacks, 0x4);
        if (v14 != 0 && v13 != 0) vcall<void>(v14, 0xC, v13);
        s32 v17 = field<s32>(callbacks, 0x0);
        vcall<void>(v17, 0xC, callbacks);
        field<s32>(this, 0x34) = 0;
    }
    nw::gfx::AnimBinding* animBinding = mAnimBinding;
    if (animBinding && mIsAnimBindingOwner) {
        vcall<void>(animBinding, 0x0);
        nw::os::IAllocator* allocator = animBinding->mAllocator;
        vcall<void>(allocator, 0xC, (s32)animBinding);
    }
    nw::gfx::SceneNode** childrenBegin2 = mChildrenBegin;
    s32 i = 1;
    s32 childrenSize = (s32)((u8*)mChildrenEnd + -(s32)childrenBegin2);
    s32 v25 = i;
    if (i + (childrenSize >> 2) > 1) {
        do {
            nw::gfx::SceneNode* childrenBegin22 = *childrenBegin2;
            i++;
            childrenBegin2 = &childrenBegin2[1];
            if (childrenBegin22) childrenBegin22->mParent = NULL;
        } while (v25 + (childrenSize >> 2) > i);
    }
    mChildrenEnd = mChildrenBegin;
    nw::os::IAllocator* childrenAllocator = mChildrenAllocator;
    if (childrenAllocator) {
        nw::gfx::SceneNode** childrenBegin3 = mChildrenBegin;
        if (childrenBegin3) vcall<void>(childrenAllocator, 0xC, (s32)childrenBegin3);
    }
}
