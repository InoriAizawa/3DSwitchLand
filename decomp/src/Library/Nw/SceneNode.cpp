#include "Library/Nw/SceneNodeParts.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003D7FF8[];
extern u8 data_003D8708[];

// A negative result means that there was no memory.
s32 nw::gfx::SceneNode::initialize(nw::os::IAllocator* allocator)
{
    s32 result = createChildren(allocator) | 0;
    s32 childrenResult = result;
    if ((result & (s32)0x80000000) >= 0) {
        mChildrenOwner = this;
        result = createCallbacks(allocator) | childrenResult;
        s32 callbacksResult = result;
        if ((result & (s32)0x80000000) >= 0) result = createAnimBinding(allocator) | callbacksResult;
    }
    return result;
}

// Not for a node that has a parent already or is above this one; the array grows if it may.
bool nw::gfx::SceneNode::attachChild(nw::gfx::SceneNode* child)
{
    nw::gfx::SceneNode* childrenBegin2;
    nw::gfx::SceneNode** childrenEnd2;
    nw::gfx::SceneNode* parent = mParent;
    if (parent && (parent == child || parent->isDescendantOf(child))) return false;
    if (child->mParent) return false;
    u32 childrenCapacity = mChildrenCapacity;
    s32 hasRoom = 1;
    if ((s32)(childrenCapacity & 0x3FFFFFFF) <= (s32)((u8*)mChildrenEnd + -(s32)mChildrenBegin) >> 2) {
        s32 newCapacity = (s32)(childrenCapacity & 0x3FFFFFFF) != 0 ? (s32)((childrenCapacity & 0x3FFFFFFF) << 1) : 1;
        if ((s32)(childrenCapacity & 0x3FFFFFFF) >= newCapacity) {
            hasRoom = 1;
        } else {
            nw::os::IAllocator* childrenAllocator = mChildrenAllocator;
            if (childrenAllocator && (s32)(childrenCapacity >> 0x1E) == 1) {
                s32 memory = vcall<s32>(childrenAllocator, 0x8, newCapacity << 2, 32);
                nw::gfx::SceneNode** childrenBegin = mChildrenBegin;
                nw::gfx::SceneNode** childrenEnd = mChildrenEnd;
                s32 newChildren = memory;
                s32 childNum = 0;
                if (childrenBegin != childrenEnd) {
                    s32 dst = newChildren;
                    do {
                        s32 v8 = dst;
                        if (v8 != 0) childrenBegin2 = *childrenBegin;
                        childrenBegin = &childrenBegin[1];
                        if (v8 != 0) field<s32>(dst, 0x0) = (s32)childrenBegin2;
                        dst += 4;
                    } while (childrenBegin != childrenEnd);
                    childrenBegin = mChildrenBegin;
                    childNum = (s32)((u8*)mChildrenEnd + -(s32)childrenBegin) >> 2;
                }
                if (childrenBegin) {
                    nw::os::IAllocator* childrenAllocator2 = mChildrenAllocator;
                    vcall<void>(childrenAllocator2, 0xC, (s32)childrenBegin);
                }
                mChildrenBegin = (nw::gfx::SceneNode**)newChildren;
                mChildrenEnd = (nw::gfx::SceneNode**)(newChildren + (childNum << 2));
                mChildrenCapacity = mChildrenCapacity & (s32)0xC0000000 | newCapacity;
                hasRoom = 1;
            } else {
                hasRoom = 0;
            }
        }
        if (hasRoom == 0) goto L59;
    }
    childrenEnd2 = mChildrenEnd;
    if (childrenEnd2) *childrenEnd2 = child;
    mChildrenEnd = &mChildrenEnd[1];
L59:;
    if (hasRoom != 0) child->mParent = mChildrenOwner;
    return hasRoom;
}

s32 nw::gfx::SceneNode::createChildren(nw::os::IAllocator* allocator)
{
    s32 b40[10];
    nw::os::IAllocator* iAllocator;
    s32 v17;
    s32 result = 0;
    if (!mDescription.mIsFixedSizeMemory) {
        s32 v5 = 0 & 0 | 0x40000000;
        mChildrenOwner = NULL;
        field<s32>(b40, 0x0) = (s32)allocator;
        field<s32>(b40, 0x4) = 0;
        field<s32>(b40, 0x8) = 0;
        field<s32>(b40, 0xC) = v5;
        v5 &= (s32)0xC0000000;
        if ((u32)(s32)&mChildrenAllocator != (u32)(s32)b40) {
            s32 v6 = field<s32>(b40, 0x4);
            s32 v7 = field<s32>(b40, 0x8);
            s32 v8 = field<s32>(b40, 0xC);
            field<s32>(b40, 0x4) = (s32)mChildrenBegin;
            s32 v9 = field<s32>(b40, 0x0);
            field<s32>(b40, 0x8) = (s32)mChildrenEnd;
            field<s32>(b40, 0xC) = mChildrenCapacity;
            field<s32>(b40, 0x0) = (s32)mChildrenAllocator;
            mChildrenBegin = (nw::gfx::SceneNode**)v6;
            mChildrenEnd = (nw::gfx::SceneNode**)v7;
            mChildrenCapacity = v8;
            mChildrenAllocator = (nw::os::IAllocator*)v9;
        }
        field<s32>(b40, 0x8) = field<s32>(b40, 0x4);
        if (field<s32>(b40, 0x0) != 0) {
            s32 v10 = field<s32>(b40, 0x4);
            if (v10 != 0) {
                s32 v11 = field<s32>(b40, 0x0);
                vcall<void>(v11, 0xC, v10);
            }
        }
        s32 v14 = 0;
        s32 i = 1;
        s32 v15 = -v14;
        if ((v15 >> 2) + 1 > 1) {
            do {
                s32 v16 = field<s32>(v14, 0x0);
                i++;
                v14 += 4;
                if (v16 != 0) field<s32>(v16, 0xC) = 0;
            } while ((v15 >> 2) + 1 > i);
        }
        iAllocator = allocator;
        if (!iAllocator) return result;
        v17 = 0;
        if (v17 == 0) return result;
    } else {
        s32 maxChildNum = mDescription.mMaxChildNum;
        if (maxChildNum != 0) {
            s32 memory = vcall<s32>(allocator, 0x8, maxChildNum << 2, 32);
            if (memory == 0) result = (s32)(s32)0x80000000;
            if ((result & (s32)0x80000000) < 0) return result;
            s32 v20 = (0 & (s32)0xC0000000 | mDescription.mMaxChildNum) & 0x3FFFFFFF;
            mChildrenOwner = NULL;
            field<s32>(b40, 0x0) = (s32)allocator;
            field<s32>(b40, 0x4) = memory;
            field<s32>(b40, 0x8) = memory;
            field<s32>(b40, 0xC) = v20;
            v20 &= (s32)0xC0000000;
            if ((u32)(s32)&mChildrenAllocator != (u32)(s32)b40) {
                s32 v21 = field<s32>(b40, 0x4);
                s32 v22 = field<s32>(b40, 0x8);
                s32 v23 = field<s32>(b40, 0xC);
                field<s32>(b40, 0x4) = (s32)mChildrenBegin;
                s32 v24 = field<s32>(b40, 0x0);
                field<s32>(b40, 0x8) = (s32)mChildrenEnd;
                field<s32>(b40, 0xC) = mChildrenCapacity;
                field<s32>(b40, 0x0) = (s32)mChildrenAllocator;
                mChildrenBegin = (nw::gfx::SceneNode**)v21;
                mChildrenEnd = (nw::gfx::SceneNode**)v22;
                mChildrenCapacity = v23;
                mChildrenAllocator = (nw::os::IAllocator*)v24;
            }
            field<s32>(b40, 0x8) = field<s32>(b40, 0x4);
            if (field<s32>(b40, 0x0) != 0) {
                s32 v25 = field<s32>(b40, 0x4);
                if (v25 != 0) {
                    s32 v26 = field<s32>(b40, 0x0);
                    vcall<void>(v26, 0xC, v25);
                }
            }
            s32 v29 = 0;
            s32 j = 1;
            s32 v30 = -v29;
            if ((v30 >> 2) + 1 > 1) {
                do {
                    s32 v31 = field<s32>(v29, 0x0);
                    j++;
                    v29 += 4;
                    if (v31 != 0) field<s32>(v31, 0xC) = 0;
                } while ((v30 >> 2) + 1 > j);
            }
            iAllocator = allocator;
            if (!iAllocator) return result;
            v17 = 0;
            if (v17 == 0) return result;
        } else {
            s32 v32 = 0 & 0;
            mChildrenOwner = NULL;
            field<s32>(b40, 0x0) = 0;
            field<s32>(b40, 0x4) = 0;
            field<s32>(b40, 0x8) = 0;
            field<s32>(b40, 0xC) = v32;
            v32 &= (s32)0xC0000000;
            if ((u32)(s32)&mChildrenAllocator != (u32)(s32)b40) {
                s32 v33 = field<s32>(b40, 0x4);
                s32 v34 = field<s32>(b40, 0x8);
                s32 v35 = field<s32>(b40, 0xC);
                field<s32>(b40, 0x4) = (s32)mChildrenBegin;
                s32 v36 = field<s32>(b40, 0x0);
                field<s32>(b40, 0x8) = (s32)mChildrenEnd;
                field<s32>(b40, 0xC) = mChildrenCapacity;
                field<s32>(b40, 0x0) = (s32)mChildrenAllocator;
                mChildrenBegin = (nw::gfx::SceneNode**)v33;
                mChildrenEnd = (nw::gfx::SceneNode**)v34;
                mChildrenCapacity = v35;
                mChildrenAllocator = (nw::os::IAllocator*)v36;
            }
            field<s32>(b40, 0x8) = field<s32>(b40, 0x4);
            if (field<s32>(b40, 0x0) != 0) {
                s32 v37 = field<s32>(b40, 0x4);
                if (v37 != 0) {
                    s32 v38 = field<s32>(b40, 0x0);
                    vcall<void>(v38, 0xC, v37);
                }
            }
            s32 v41 = 0;
            s32 k = 1;
            s32 v42 = -v41;
            if ((v42 >> 2) + 1 > 1) {
                do {
                    s32 v43 = field<s32>(v41, 0x0);
                    k++;
                    v41 += 4;
                    if (v43 != 0) field<s32>(v43, 0xC) = 0;
                } while ((v42 >> 2) + 1 > k);
            }
            iAllocator = NULL;
            if (!iAllocator) return result;
            v17 = 0;
            if (v17 == 0) return result;
        }
    }
    vcall<void>(iAllocator, 0xC, v17);
    return result;
}

s32 nw::gfx::SceneNode::createCallbacks(nw::os::IAllocator* allocator)
{
    s32 callbacks;
    s32 v4;
    s32 v5;
    s32 v8;
    s32 result = 0;
    if (!mDescription.mIsFixedSizeMemory) {
        callbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
        if (callbacks != 0) {
            field<s32>(callbacks, 0x0) = (s32)allocator;
            field<s32>(callbacks, 0x4) = (s32)allocator;
            field<s32>(callbacks, 0x8) = result;
            v4 = callbacks + 4;
            field<s32>(callbacks, 0xC) = result;
            v5 = 0x40000000;
            goto L48;
        }
    } else {
        s32 maxCallbackNum = mDescription.mMaxCallbackNum;
        if (maxCallbackNum != 0) {
            s32 fixedCallbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
            if (fixedCallbacks == 0) {
                v8 = result;
            } else {
                s32 callbackBuffer = vcall<s32>(allocator, 0x8, maxCallbackNum << 2, 4);
                if (callbackBuffer == 0) {
                    vcall<void>(allocator, 0xC, fixedCallbacks);
                    v8 = result;
                } else {
                    field<s32>(fixedCallbacks, 0x0) = (s32)allocator;
                    field<s32>(fixedCallbacks, 0x8) = callbackBuffer;
                    field<s32>(fixedCallbacks, 0x4) = (s32)allocator;
                    field<s32>(fixedCallbacks, 0xC) = callbackBuffer;
                    v8 = fixedCallbacks;
                    field<s32>(fixedCallbacks, 0x10) = (field<s32>(fixedCallbacks, 0x10) & (s32)0xC0000000 | maxCallbackNum) & 0x3FFFFFFF;
                }
            }
            callbacks = v8;
            field<s32>(this, 0x34) = v8;
            goto L4A;
        }
        callbacks = vcall<s32>(allocator, 0x8, 0x14, 4);
        if (callbacks != 0) {
            field<s32>(callbacks, 0x0) = (s32)allocator;
            field<s32>(callbacks, 0x4) = (s32)allocator;
            field<s32>(callbacks, 0x8) = result;
            v4 = callbacks + 4;
            field<s32>(callbacks, 0xC) = result;
            v5 = 0;
            goto L48;
        }
    }
    callbacks = result;
    goto L49;
L48:;
    field<s32>(v4, 0xC) = v5;
L49:;
    field<s32>(this, 0x34) = callbacks;
L4A:;
    if (callbacks == 0) result = (s32)(s32)0x80000000;
    return result;
}

s32 nw::gfx::SceneNode::createAnimBinding(nw::os::IAllocator* allocator)
{
    s32 b3c[6];
    s32 newAnimBinding;
    s32 result = 0;
    if (mDescription.mIsAnimationEnabled) {
        nw::gfx::ResTransformNode* resource = mResource;
        if (resource) {
            s32 animGroupNum = resource->mAnimGroupNum;
            if (animGroupNum != 0) {
                s32 groupIndex = 0;
                if (animGroupNum > 0) {
                    s32 animGroupsOffset = resource->mAnimGroupsOffset;
                    s32 v3 = result;
                    for (;;) {
                        s32 animGroup = (s32)(animGroupsOffset == 0 ? (u8*)(void*)v3 : (u8*)resource + animGroupsOffset + 0x2C);
                        if (animGroup != 0) {
                            s32 v5 = animGroup + (groupIndex << 4);
                            s32 v6 = field<s32>(v5, 0x28);
                            animGroup = v6 == 0 ? v3 : v5 + v6 + 0x28;
                        }
                        if (field<s32>(animGroup, 0x10) > 0) break;
                        groupIndex++;
                        if (groupIndex >= animGroupNum) {
                            if (0 == 0) return result;
                            break;
                        }
                    }
                    field<s32>(b3c, 0x14) = 1;
                    field<s32>(b3c, 0x10) = animGroupNum;
                    field<s32>(b3c, 0x14) = mDescription.mMaxAnimObjectNumPerGroup;
                    s32 v7 = vcall<s32>(allocator, 0x8, 0x2C, 4);
                    if (v7 != 0) {
                        s32 v9 = field<s32>(b3c, 0x14);
                        newAnimBinding = v7;
                        field<s32>(v7, 0x4) = (s32)allocator;
                        s32 bindingResult = v3;
                        field<s32>(newAnimBinding, 0x0) = (s32)data_003D7FF8;
                        field<s32>(newAnimBinding, 0x8) = v3;
                        field<s32>(newAnimBinding, 0xC) = v3;
                        field<s32>(newAnimBinding, 0x10) = v3;
                        field<s32>(newAnimBinding, 0x14) = 0;
                        field<s32>(newAnimBinding, 0x18) = v3;
                        field<s32>(newAnimBinding, 0x1C) = v3;
                        field<s32>(newAnimBinding, 0x20) = v3;
                        field<s32>(newAnimBinding, 0x24) = 0;
                        field<s32>(newAnimBinding, 0x28) = v9;
                        s32 groupNum = field<s32>(b3c, 0x10);
                        s32 animObjectNum = groupNum * field<s32>(b3c, 0x14);
                        s32 v14 = field<s32>(newAnimBinding, 0x4);
                        s32 groupBuffer = vcall<s32>(v14, 0x8, groupNum << 2, 4);
                        if (groupBuffer == 0) bindingResult = (s32)(s32)0x80000000;
                        if ((bindingResult & (s32)0x80000000) >= 0) {
                            s32 v17 = field<s32>(newAnimBinding, 0x4);
                            field<s32>(b3c, 0x4) = groupBuffer;
                            field<s32>(b3c, 0x8) = groupBuffer;
                            s32 v18 = newAnimBinding + 8;
                            s32 v19 = (field<s32>(b3c, 0xC) & (s32)0xC0000000 | groupNum) & 0x3FFFFFFF;
                            field<s32>(b3c, 0x0) = v17;
                            field<s32>(b3c, 0xC) = v19;
                            if (v18 != (s32)b3c) {
                                s32 v20 = field<s32>(b3c, 0x4);
                                s32 v21 = field<s32>(b3c, 0x8);
                                field<s32>(b3c, 0x4) = field<s32>(v18, 0x4);
                                s32 v22 = field<s32>(b3c, 0xC);
                                field<s32>(b3c, 0x8) = field<s32>(v18, 0x8);
                                field<s32>(b3c, 0xC) = field<s32>(v18, 0xC);
                                field<s32>(b3c, 0x0) = field<s32>(v18, 0x0);
                                field<s32>(v18, 0x0) = v17;
                                field<s32>(v18, 0x4) = v20;
                                field<s32>(v18, 0x8) = v21;
                                field<s32>(v18, 0xC) = v22;
                            }
                            field<s32>(b3c, 0x8) = field<s32>(b3c, 0x4);
                            if (field<s32>(b3c, 0x0) != 0) {
                                s32 v23 = field<s32>(b3c, 0x4);
                                if (v23 != 0) {
                                    s32 v24 = field<s32>(b3c, 0x0);
                                    vcall<void>(v24, 0xC, v23);
                                }
                            }
                            s32 v27 = field<s32>(newAnimBinding, 0x4);
                            s32 animObjectBuffer = vcall<s32>(v27, 0x8, animObjectNum << 2, 4);
                            if (animObjectBuffer == 0) {
                                bindingResult |= (s32)0x80000000;
                                if ((bindingResult & (s32)0x80000000) < 0) goto LC1;
                            }
                            s32 v30 = field<s32>(newAnimBinding, 0x4);
                            field<s32>(b3c, 0x4) = animObjectBuffer;
                            field<s32>(b3c, 0x8) = animObjectBuffer;
                            s32 v31 = newAnimBinding + 0x18;
                            s32 v32 = (field<s32>(b3c, 0xC) & (s32)0xC0000000 | animObjectNum) & 0x3FFFFFFF;
                            field<s32>(b3c, 0x0) = v30;
                            field<s32>(b3c, 0xC) = v32;
                            if (v31 != (s32)b3c) {
                                s32 v33 = field<s32>(b3c, 0x4);
                                s32 v34 = field<s32>(b3c, 0x8);
                                field<s32>(b3c, 0x4) = field<s32>(v31, 0x4);
                                s32 v35 = field<s32>(b3c, 0xC);
                                s32 v36 = field<s32>(b3c, 0x0);
                                field<s32>(b3c, 0x8) = field<s32>(v31, 0x8);
                                field<s32>(b3c, 0xC) = field<s32>(v31, 0xC);
                                field<s32>(b3c, 0x0) = field<s32>(v31, 0x0);
                                field<s32>(v31, 0x0) = v36;
                                field<s32>(v31, 0x4) = v33;
                                field<s32>(v31, 0x8) = v34;
                                field<s32>(v31, 0xC) = v35;
                            }
                            field<s32>(b3c, 0x8) = field<s32>(b3c, 0x4);
                            if (field<s32>(b3c, 0x0) != 0) {
                                s32 v37 = field<s32>(b3c, 0x4);
                                if (v37 != 0) {
                                    s32 v38 = field<s32>(b3c, 0x0);
                                    vcall<void>(v38, 0xC, v37);
                                }
                            }
                            s32 i = 0;
                            if (groupNum > 0) {
                                do {
                                    s32 v41 = field<s32>(newAnimBinding, 0x10);
                                    i++;
                                    field<s32>(newAnimBinding, 0x10) = v41 + 4;
                                    if (v41 != 0) field<s32>(v41, 0x0) = 0;
                                } while (i < groupNum);
                            }
                            s32 j = 0;
                            if (animObjectNum > 0) {
                                do {
                                    s32 v42 = field<s32>(newAnimBinding, 0x20);
                                    j++;
                                    field<s32>(newAnimBinding, 0x20) = v42 + 4;
                                    if (v42 != 0) field<s32>(v42, 0x0) = 0;
                                } while (j < animObjectNum);
                            }
                        }
                    LC1:;
                        if ((bindingResult >> 0x1F) + 1 != 0) goto LD0;
                        if (newAnimBinding != 0) {
                            vcall<void>(newAnimBinding, 0x0);
                            s32 v45 = field<s32>(newAnimBinding, 0x4);
                            vcall<void>(v45, 0xC, newAnimBinding);
                        }
                    }
                    newAnimBinding = v3;
                LD0:;
                    if (newAnimBinding == 0) result |= (s32)0x80000000;
                    if ((result & (s32)0x80000000) >= 0) {
                        field<u8>(b3c, 0xC) = 1;
                        field<s32>(b3c, 0x0) = newAnimBinding;
                        field<u8>(b3c, 0x4) = 1;
                        field<s32>(b3c, 0x8) = v3;
                        if ((u32)(s32)&mAnimBinding != (u32)(s32)b3c) {
                            s32 v48 = field<s32>(b3c, 0x0);
                            s32 v49 = field<s32>(b3c, 0x4);
                            field<s32>(b3c, 0x0) = (s32)mAnimBinding;
                            field<u8>(b3c, 0x4) = mIsAnimBindingOwner;
                            mAnimBinding = (nw::gfx::AnimBinding*)v48;
                            mIsAnimBindingOwner = v49;
                        }
                        s32 v50 = field<s32>(b3c, 0x0);
                        if (v50 != 0 && field<u8>(b3c, 0x4) != 0) {
                            vcall<void>(v50, 0x0);
                            s32 v53 = field<s32>(v50, 0x4);
                            vcall<void>(v53, 0xC, v50);
                        }
                        s32 v56 = field<s32>(b3c, 0x8);
                        if (v56 != 0 && field<u8>(b3c, 0xC) != 0) {
                            vcall<void>(v56, 0x0);
                            s32 v59 = field<s32>(v56, 0x4);
                            vcall<void>(v59, 0xC, v56);
                        }
                    }
                }
            }
        }
    }
    return result;
}

nw::gfx::SceneNode* nw::gfx::SceneNode::create(nw::gfx::SceneNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator)
{
    nw::gfx::SceneNode** childrenEnd2;
    nw::gfx::SceneNode* childrenBegin2;
    s32 node = vcall<s32>(allocator, 0x8, 0x4C, 4);
    if (node != 0) {
        field<s32>(node, 0x0) = (s32)data_003D8708;
        field<s32>(node, 0x4) = (s32)allocator;
        field<s32>(node, 0x8) = (s32)resource;
        field<s32>(node, 0x14) = 0;
        field<s32>(node, 0x18) = 0;
        field<s32>(node, 0x1C) = 0;
        field<s32>(node, 0x20) = 0;
        field<s32>(node, 0x28) = 0;
        field<u8>(node, 0x2C) = 1;
        field<u8>(node, 0x30) = 1;
        field<s32>(node, 0x38) = 3;
        field<s32>(node, 0x34) = 0;
        copy<4>((void*)(node + 0x3C), &description);
        field<s32>(node, 0xC) = 0;
        if (resource) field<u8>(node, 0x30) = resource->mFlags & 1;
    }
    vcall<void>(node, 0x24, (s32)allocator);
    if (parent) {
        nw::gfx::SceneNode* parent2 = parent->mParent;
        if ((!parent2 || ((u32)(s32)parent2 != (u32)node && !parent2->isDescendantOf((nw::gfx::SceneNode*)node))) && field<s32>(node, 0xC) == 0) {
            u32 childrenCapacity = parent->mChildrenCapacity;
            s32 hasRoom = 1;
            if ((s32)(childrenCapacity & 0x3FFFFFFF) <= (s32)((u8*)parent->mChildrenEnd + -(s32)parent->mChildrenBegin) >> 2) {
                s32 newCapacity = (s32)(childrenCapacity & 0x3FFFFFFF) != 0 ? (s32)((childrenCapacity & 0x3FFFFFFF) << 1) : 1;
                if ((s32)(childrenCapacity & 0x3FFFFFFF) >= newCapacity) {
                    hasRoom = 1;
                } else if (parent->mChildrenAllocator && (s32)(childrenCapacity >> 0x1E) == 1) {
                    nw::os::IAllocator* childrenAllocator = parent->mChildrenAllocator;
                    s32 memory = vcall<s32>(childrenAllocator, 0x8, newCapacity << 2, 32);
                    nw::gfx::SceneNode** childrenBegin = parent->mChildrenBegin;
                    nw::gfx::SceneNode** childrenEnd = parent->mChildrenEnd;
                    s32 newChildren = memory;
                    s32 childNum = 0;
                    if (childrenBegin != childrenEnd) {
                        s32 dst = newChildren;
                        do {
                            s32 v12 = dst;
                            if (v12 != 0) childrenBegin2 = *childrenBegin;
                            childrenBegin = &childrenBegin[1];
                            if (v12 != 0) field<s32>(dst, 0x0) = (s32)childrenBegin2;
                            dst += 4;
                        } while (childrenBegin != childrenEnd);
                        childrenBegin = parent->mChildrenBegin;
                        childNum = (s32)((u8*)parent->mChildrenEnd + -(s32)childrenBegin) >> 2;
                    }
                    if (childrenBegin) {
                        nw::os::IAllocator* childrenAllocator2 = parent->mChildrenAllocator;
                        vcall<void>(childrenAllocator2, 0xC, (s32)childrenBegin);
                    }
                    parent->mChildrenBegin = (nw::gfx::SceneNode**)newChildren;
                    parent->mChildrenEnd = (nw::gfx::SceneNode**)(newChildren + (childNum << 2));
                    parent->mChildrenCapacity = parent->mChildrenCapacity & (s32)0xC0000000 | newCapacity;
                    hasRoom = 1;
                } else {
                    hasRoom = 0;
                }
                if (hasRoom == 0) goto L81;
            }
            childrenEnd2 = parent->mChildrenEnd;
            if (childrenEnd2) *childrenEnd2 = (nw::gfx::SceneNode*)node;
            parent->mChildrenEnd = &parent->mChildrenEnd[1];
        L81:;
            if (hasRoom != 0) field<s32>(node, 0xC) = (s32)parent->mChildrenOwner;
        }
    }
    return (nw::gfx::SceneNode*)node;
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::SceneNode::getRuntimeTypeInfo()
{
    return &sSceneNodeTypeInfo;
}

sead::Matrix34f* nw::gfx::SceneNode::getWorldMtx()
{
    nw::gfx::SceneNode* parent = mParent;
    if (parent) return parent->getWorldMtx();
    return nn::math::MTX34Identity();
}
