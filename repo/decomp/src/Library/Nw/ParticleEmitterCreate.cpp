#include "Library/Nw/ParticleEmitterCreate.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/ParticleEmitter.hpp"
#include "Library/Nw/ParticleModel.hpp"
#include "Library/Nw/PlayPolicyLoop.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D8260[];

void nw::gfx::ParticleEmitter::getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleEmitter* resource, const nw::gfx::SceneNodeDescription& description)
{
    s32 b50[1];
    s32 b40[1];
    s32 b30[1];
    s32 v8;
    s32 v10;
    if (resource->unkC0 != 0) {
        s32 alignment = calculator->mAlignment;
        calculator->mSize = (s32)((s32)(calculator->mSize + alignment) - 1 & ~(alignment - 1)) + 32;
    }
    s32 v = resource->unkBC;
    s32 v2 = (s32)(v == 0 ? NULL : (u8*)resource + v + 0xBC);
    if (v2 != 0 && field<u8>(v2, 0x4) != 0) {
        s32 v3 = field<s32>(v2, 0x0);
        if (v3 == 0x10000000) {
            s32 alignment2 = calculator->mAlignment;
            calculator->mSize = (s32)((s32)(calculator->mSize + alignment2) - 1 & ~(alignment2 - 1)) + 8;
        } else {
            if (v3 > 0x10000000) {
                if (v3 == 0x20000000) {
                    s32 alignment3 = calculator->mAlignment;
                    calculator->mSize = (s32)((s32)(calculator->mSize + alignment3) - 1 & ~(alignment3 - 1)) + 0x24;
                    goto L37;
                }
                if (v3 != 0x40000000) goto L37;
            } else {
                if (v3 == (s32)(s32)0x80000000) {
                    s32 alignment4 = calculator->mAlignment;
                    calculator->mSize = (s32)((s32)(calculator->mSize + alignment4) - 1 & ~(alignment4 - 1)) + 0x1C;
                    goto L37;
                }
                if (v3 != 0x4000000) {
                    if (v3 != 0x8000000) goto L37;
                    s32 alignment6 = calculator->mAlignment;
                    calculator->mSize = (s32)((s32)(calculator->mSize + alignment6) - 1 & ~(alignment6 - 1)) + 0x18;
                    goto L37;
                }
            }
            s32 alignment5 = calculator->mAlignment;
            calculator->mSize = (s32)((s32)(calculator->mSize + alignment5) - 1 & ~(alignment5 - 1)) + 0x28;
        }
    }
L37:;
    s32 alignment7 = calculator->mAlignment;
    calculator->mSize = (s32)((s32)(calculator->mSize + alignment7) - 1 & ~(alignment7 - 1)) + 0x188;
    s32 maxCallbackNum = description.mMaxCallbackNum;
    s32 maxChildNum = description.mMaxChildNum;
    s32 maxAnimObjectNumPerGroup = description.mMaxAnimObjectNumPerGroup;
    field<s32>(b30, 0x0) = field<s32>(&description, 0x0);
    field<u8>(b40, 0x0) = field<u8>(b30, 0x0);
    field<u8>(b40, 0x1) = field<u8>(b30, 0x1);
    field<s32>(b50, 0x0) = field<s32>(b40, 0x0);
    s32 alignment8 = calculator->mAlignment;
    calculator->mAlignment = 32;
    s32 maxAlignment = calculator->mMaxAlignment;
    if ((u32)maxAlignment < 32) maxAlignment = 32;
    calculator->mMaxAlignment = maxAlignment;
    u32 size = calculator->mSize;
    calculator->mAlignment = alignment8;
    calculator->mSize = (maxChildNum << 2) + ((s32)size + 0x1F & ~0x1F);
    s32 maxAlignment2 = calculator->mMaxAlignment;
    if ((u32)maxAlignment2 < (u32)alignment8) maxAlignment2 = alignment8;
    calculator->mMaxAlignment = maxAlignment2;
    if (maxCallbackNum != 0) {
        s32 alignment9 = calculator->mAlignment;
        s32 v7 = (s32)((s32)(calculator->mSize + alignment9) - 1 & ~(alignment9 - 1)) + 0x14;
        calculator->mSize = v7;
        v8 = (v7 + calculator->mAlignment - 1 & ~(alignment9 - 1)) + (maxCallbackNum << 2);
    } else {
        s32 alignment10 = calculator->mAlignment;
        v8 = (s32)((s32)(calculator->mSize + alignment10) - 1 & ~(alignment10 - 1)) + 0x14;
    }
    calculator->mSize = v8;
    if (field<u8>(b50, 0x1) != 0 && resource) {
        s32 animGroupNum = resource->mAnimGroupNum;
        if (animGroupNum != 0) {
            s32 alignment11 = calculator->mAlignment;
            s32 alignment12 = calculator->mAlignment;
            s32 alignment13 = calculator->mAlignment;
            calculator->mSize = ((s32)(((s32)(((s32)(calculator->mSize + alignment11) - 1 & ~(alignment11 - 1)) + alignment12) + 0x2B & ~(alignment12 - 1)) + (animGroupNum << 2) + alignment13) - 1 & ~(alignment13 - 1)) + (animGroupNum * maxAnimObjectNumPerGroup << 2);
        }
    }
    if (maxCallbackNum != 0) {
        s32 alignment14 = calculator->mAlignment;
        s32 v9 = (s32)((s32)(calculator->mSize + alignment14) - 1 & ~(alignment14 - 1)) + 0x14;
        calculator->mSize = v9;
        s32 alignment15 = calculator->mAlignment;
        v10 = (v9 + alignment15 - 1 & ~(alignment15 - 1)) + (maxCallbackNum << 2);
    } else {
        s32 alignment16 = calculator->mAlignment;
        v10 = (s32)((s32)(calculator->mSize + alignment16) - 1 & ~(alignment16 - 1)) + 0x14;
    }
    calculator->mSize = v10;
}

nw::gfx::ParticleEmitter* nw::gfx::ParticleEmitter::create(nw::gfx::TransformNode* parent, nw::gfx::ResParticleEmitter* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator)
{
    s32 secondSize;
    void* secondMemory;
    nw::gfx::TransformNode* freedMemory;
    s32 freeFunc;
    nw::os::IAllocator* freeingAllocator;
    nw::gfx::SceneNode* child;
    nw::gfx::SceneNode** childSlot;
    nw::gfx::ResParticleEmitter* checkedResource = resource && (s32)(0x40000006 & ~resource->mTypeInfo) == 0 ? resource : NULL;
    void* firstCopy = NULL;
    if (checkedResource->unkC0 != 0) {
        void* firstMemory = (void*)vcall<s32>(allocator, 0x8, 32, 4);
        if (!firstMemory) return NULL;
        firstCopy = firstMemory;
        memcpy(firstMemory, &checkedResource->unkC0, 32);
    }
    s32 secondOffset = checkedResource->unkBC;
    void* secondCopy = NULL;
    void* second = secondOffset == 0 ? NULL : (u8*)checkedResource + secondOffset + 0xBC;
    if (second && field<u8>(second, 0x4) != 0) {
        s32 secondTypeInfo = field<s32>(second, 0x0);
        if (secondTypeInfo == 0x10000000) {
            secondSize = 8;
            secondMemory = (void*)vcall<s32>(allocator, 0x8, secondSize, 4);
            if (secondMemory) goto L52;
        } else if (secondTypeInfo > 0x10000000) {
            if (secondTypeInfo == 0x20000000) {
                secondSize = 0x24;
                secondMemory = (void*)vcall<s32>(allocator, 0x8, secondSize, 4);
                if (secondMemory) goto L52;
            } else if (secondTypeInfo == 0x40000000) {
                secondSize = 0x28;
                secondMemory = (void*)vcall<s32>(allocator, 0x8, secondSize, 4);
                if (secondMemory) goto L52;
            }
        } else if (secondTypeInfo == (s32)(s32)0x80000000) {
            secondSize = 0x1C;
            secondMemory = (void*)vcall<s32>(allocator, 0x8, secondSize, 4);
            if (secondMemory) goto L52;
        } else if (secondTypeInfo == 0x4000000) {
            secondSize = 0x28;
            secondMemory = (void*)vcall<s32>(allocator, 0x8, secondSize, 4);
            if (secondMemory) goto L52;
        } else if (secondTypeInfo == 0x8000000) {
            secondSize = 0x18;
            secondMemory = (void*)vcall<s32>(allocator, 0x8, secondSize, 4);
            if (secondMemory) goto L52;
        }
        if (!firstCopy) goto L80;
        vcall<void>(allocator, 0xC, (s32)firstCopy);
        return NULL;
    L52:;
        secondCopy = secondMemory;
        memcpy(secondMemory, second, secondSize);
    }
L80:;
    nw::gfx::TransformNode* emitter = (nw::gfx::TransformNode*)vcall<s32>(allocator, 0x8, 0x188, 4);
    if (emitter) {
        new (emitter) nw::gfx::TransformNode(allocator, (nw::gfx::ResTransformNode*)checkedResource, description);
        field<s32>(emitter, 0x0) = (s32)data_003D8260;
        field<u8>(emitter, 0x148) = 1;
        field<f32>(emitter, 0x14C) = 0.0f;
        field<s32>(emitter, 0x150) = 0;
        field<s32>(emitter, 0x154) = 0;
        field<s32>(emitter, 0x15C) = (s32)data_003D91E8;
        field<s32>(emitter, 0x160) = (s32)data_003D921C;
        field<s32>(emitter, 0x158) = 0;
        field<f32>(emitter, 0x168) = 0.0f;
        field<f32>(emitter, 0x164) = 0.0f;
        field<f32>(emitter, 0x16C) = 1.0f;
        field<f32>(emitter, 0x170) = 0.0f;
        field<f32>(emitter, 0x174) = 16777215.0f;
        field<s32>(emitter, 0x178) = (s32)&nw::gfx::playPolicyLoop;
        field<s32>(emitter, 0x17C) = 0;
        field<s32>(emitter, 0x184) = (s32)secondCopy;
        field<s32>(emitter, 0x180) = (s32)firstCopy;
        s32 initializeResult = emitter->initialize(allocator);
        if ((initializeResult >> 0x1F) + 1 != 0) {
            if (parent) {
                nw::gfx::SceneNode* parent2 = parent->mParent;
                if ((!parent2 || (parent2 != emitter && !parent2->isDescendantOf(emitter))) && !emitter->mParent) {
                    u32 childrenCapacity = parent->mChildrenCapacity;
                    s32 isAttached = 1;
                    if ((s32)(childrenCapacity & 0x3FFFFFFF) <= (s32)((u8*)parent->mChildrenEnd + -(s32)parent->mChildrenBegin) >> 2) {
                        s32 newCapacity = (s32)(childrenCapacity & 0x3FFFFFFF) != 0 ? (s32)((childrenCapacity & 0x3FFFFFFF) << 1) : 1;
                        if ((s32)(childrenCapacity & 0x3FFFFFFF) >= newCapacity) {
                            isAttached = 1;
                        } else if (parent->mChildrenAllocator && (s32)(childrenCapacity >> 0x1E) == 1) {
                            nw::os::IAllocator* childrenAllocator = parent->mChildrenAllocator;
                            s32 newMemory = vcall<s32>(childrenAllocator, 0x8, newCapacity << 2, 32);
                            nw::gfx::SceneNode** childrenBegin = parent->mChildrenBegin;
                            nw::gfx::SceneNode** childrenEnd = parent->mChildrenEnd;
                            s32 childNum = 0;
                            if (childrenBegin != childrenEnd) {
                                s32 newChild = newMemory;
                                do {
                                    s32 newChildSlot = newChild;
                                    if (newChildSlot != 0) child = *childrenBegin;
                                    childrenBegin = &childrenBegin[1];
                                    if (newChildSlot != 0) field<s32>(newChild, 0x0) = (s32)child;
                                    newChild += 4;
                                } while (childrenBegin != childrenEnd);
                                childNum = (s32)((u8*)parent->mChildrenEnd + -(s32)parent->mChildrenBegin) >> 2;
                            }
                            nw::gfx::SceneNode** childrenBegin3 = parent->mChildrenBegin;
                            if (childrenBegin3) {
                                nw::os::IAllocator* childrenAllocator2 = parent->mChildrenAllocator;
                                vcall<void>(childrenAllocator2, 0xC, (s32)childrenBegin3);
                            }
                            parent->mChildrenBegin = (nw::gfx::SceneNode**)newMemory;
                            parent->mChildrenEnd = (nw::gfx::SceneNode**)(newMemory + (childNum << 2));
                            parent->mChildrenCapacity = parent->mChildrenCapacity & (s32)0xC0000000 | newCapacity;
                            isAttached = 1;
                        } else {
                            isAttached = 0;
                        }
                        if (isAttached == 0) goto L11C;
                    }
                    childSlot = parent->mChildrenEnd;
                    if (childSlot) *childSlot = emitter;
                    parent->mChildrenEnd = &parent->mChildrenEnd[1];
                L11C:;
                    if (isAttached != 0) emitter->mParent = parent->mChildrenOwner;
                }
            }
            return (nw::gfx::ParticleEmitter*)emitter;
        }
        vcall<void>(emitter, 0x0);
        freeingAllocator = emitter->mAllocator;
        freeFunc = field<s32>(field<s32>(freeingAllocator, 0x0), 0xC);
        freedMemory = emitter;
    } else {
        if (firstCopy) vcall<void>(allocator, 0xC, (s32)firstCopy);
        if (!secondCopy) return NULL;
        freedMemory = (nw::gfx::TransformNode*)secondCopy;
        freeFunc = field<s32>(field<s32>(allocator, 0x0), 0xC);
        freeingAllocator = allocator;
    }
    ((void (*)(s32, s32))freeFunc)((s32)freeingAllocator, (s32)freedMemory);
    return NULL;
}
