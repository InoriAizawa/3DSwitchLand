#include "Library/Nw/ResFogUpdater.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Fog/ViewUpdater.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/Fog.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Library/Nw/ShapeSetup.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern const f32 data_003C2AC0[];
extern const f32 data_003C2AD0[];
extern const f32 data_003C2AE0[];

bool nw::gfx::isNearlyEqual(f32 a, f32 b)
{
    f32 x = a - b;
    f32 x2 = a;
    if (x < 0.0f) x = -x;
    if (x2 < 0.0f) a = -a;
    if (!(a * 1.1920929e-7f >= x)) {
        if (b < 0.0f) b = -b;
        if (!(b * 1.1920929e-7f >= x)) return false;
    }
    return true;
}

// A result too large for a float. The product is made at run time, because it depends on how the processor rounds.
static f32 overflowF()
{
    volatile f32 huge = 1.5845633e29f;
    return huge * huge;
}

f32 expF(f32 x)
{
    s32 raw = bits(x);
    u32 size = raw << 1;                                                 // without the sign
    bool isExtreme = false;
    if (size < 0x67000000 || size > 0x85500000) {
        if (size >= 0xFF000000) return raw == (s32)0xFF800000 ? 0.0f : x + x;
        if (size < 0x67000000) return 1.0f;
        if (size > 0x85A00000) {
            setErrno(2);
            return raw < 0 ? underflowF() : overflowF();
        }
        isExtreme = true;
    }

    // x is a number of quarters of log 2 and a small rest.
    s32 quarters = toInt((raw < 0 ? -0.5f : 0.5f) + x * 5.77078f);
    f32 rest = x - (f32)quarters * 0.17327881f - (f32)quarters * 7.986546e-6f;
    f32 series = (0.99999994f + rest * (0.49999997f + rest * (0.16672924f + rest * 0.04168231f))) * rest;
    s32 index = quarters & 3;
    f32 result = data_003C2AD0[index] + data_003C2AE0[index] * series + data_003C2AC0[index];
    s32 exponent = quarters >> 2;
    if (!isExtreme) return flt(toUInt(1065353216.0f + (f32)exponent * 8388608.0f)) * result;

    // In two steps, because the power of two alone may be out of a float's range.
    s32 half = exponent / 2;
    result = flt((exponent - half) * 0x800000 + 0x3F800000) * (flt(half * 0x800000 + 0x3F800000) * result);
    if (bits(result) == 0) {
        setErrno(2);
        return underflowF();
    }
    if (bits(result) == 0x7F800000) {
        setErrno(2);
        return overflowF();
    }
    if (classifyFloat(bits(result)) == 4) underflowF();
    return result;
}

void nw::gfx::destroyResFog(nw::os::IAllocator* allocator, nw::gfx::ResFog* resource)
{
    s32 nameOffset = resource->mNameOffset;
    if (nameOffset != 0) {
        s32 ownName = (s32)((u8*)resource + nameOffset + 0xC);
        if ((s32)((u8*)resource + nameOffset + 0xC) != 0) {
            if (nameOffset == 0) ownName = 0;
            vcall<void>(allocator, 0xC, ownName);
        }
    }
    s32 updaterOffset = resource->mUpdaterOffset;
    if (updaterOffset != 0) {
        s32 updater = (s32)((u8*)resource + updaterOffset + 0xC8);
        if ((s32)((u8*)resource + updaterOffset + 0xC8) != 0) {
            if (updaterOffset == 0) updater = 0;
            vcall<void>(allocator, 0xC, updater);
        }
    }
    s32 lookupTableOffset = resource->mLookupTableOffset;
    if (lookupTableOffset != 0) {
        s32 lookupTable = (s32)((u8*)resource + lookupTableOffset + 0xC4);
        if ((s32)((u8*)resource + lookupTableOffset + 0xC4) != 0) {
            if (lookupTableOffset == 0) lookupTable = 0;
            s32 v8 = field<s32>(lookupTable, 0x10);
            s32 v9 = lookupTable + 16;
            if (v8 != 0) {
                s32 commands = v8 + v9;
                if (v8 + v9 != 0) {
                    if (v8 == 0) commands = 0;
                    vcall<void>(allocator, 0xC, commands);
                }
            }
            s32 lookupTableOffset2 = resource->mLookupTableOffset;
            s32* lookupTableMemory = &resource->mLookupTableOffset;
            if (lookupTableOffset2 != 0) lookupTableMemory = (s32*)((u8*)lookupTableMemory + lookupTableOffset2);
            if (lookupTableOffset2 == 0) lookupTableMemory = NULL;
            vcall<void>(allocator, 0xC, (s32)lookupTableMemory);
        }
    }
    vcall<void>(allocator, 0xC, (s32)resource);
}

s32 nw::gfx::Fog::initialize(nw::os::IAllocator* allocator)
{
    s32 tableValuesHandle[2];
    s32 originalValue;
    s32 result = nw::gfx::TransformNode::initialize(allocator) | 0;
    s32 v3 = result;
    if ((result & (s32)0x80000000) >= 0) {
        s32 v4 = vcall<s32>(allocator, 0x8, 16, 4);
        s32 tableValues = v4;
        s32 i = 16;
        do {
            i--;
            field<u8>(v4, 0x0) = 0;
            v4++;
        } while (i != 0);
        if (tableValues == 0) {
            v3 |= (s32)0x80000000;
        } else {
            field<s32>(tableValuesHandle, 0x0) = tableValues;
            field<s32>(tableValuesHandle, 0x4) = (s32)allocator;
            if ((u32)(s32)&mTableValues != (u32)(s32)tableValuesHandle) {
                field<s32>(tableValuesHandle, 0x0) = (s32)mTableValues;
                field<s32>(tableValuesHandle, 0x4) = (s32)mTableValuesAllocator;
                mTableValues = (nw::gfx::ResFogUpdater*)tableValues;
                mTableValuesAllocator = allocator;
            }
            s32 v7 = field<s32>(tableValuesHandle, 0x0);
            if (v7 != 0) {
                s32 v8 = field<s32>(tableValuesHandle, 0x4);
                vcall<void>(v8, 0xC, v7);
            }
        }
        result = v3;
        if ((v3 & (s32)0x80000000) >= 0) {
            s32 v12 = vcall<s32>(allocator, 0x8, 0xCC, 4);
            if (v12 == 0) {
                originalValue = 0;
            } else {
                nw::gfx::ResTransformNode* resource = mResource;
                copy<7>((void*)v12, resource);
                copy<5>((void*)(v12 + 0x1C), &resource->unk1C);
                originalValue = v12;
                copy<5>((void*)(originalValue + 0x30), &resource->mScale);
                copy<4>((void*)(originalValue + 0x44), &resource->mRotate.z);
                nn::math::MTX34Copy((sead::Matrix34f*)(originalValue + 0x54), &resource->mLocalMtx);
                nn::math::MTX34Copy((sead::Matrix34f*)(originalValue + 0x84), &resource->mWorldMtx);
                copy<4>((void*)(originalValue + 0xB4), (u8*)resource + 0xB4);
                field<s32>(originalValue, 0xC4) = field<s32>(resource, 0xC4);
                field<s32>(originalValue, 0xC8) = field<s32>(resource, 0xC8);
            }
            result = v3;
            mOriginalValue = (nw::gfx::ResFog*)originalValue;
            if ((v3 & (s32)0x80000000) >= 0) result = createAnimGroup(allocator) | v3;
        }
    }
    return result;
}

nw::gfx::ResFog* nw::gfx::createResFog(nw::os::IAllocator* allocator, const char* name)
{
    u32 nameLength;
    s32 m;
    void* ownName;
    s32 v = vcall<s32>(allocator, 0x8, 0xCC, 4);
    s32 resource = v;
    s32 i = 0xCC;
    do {
        i--;
        field<u8>(v, 0x0) = 0;
        v++;
    } while (i != 0);
    field<s32>(resource, 0x0) = 0x40000042;
    field<s32>(resource, 0x8) = 0x6000000;
    field<s32>(resource, 0x4) = 0x474F4643;
    field<s32>(resource, 0x10) = 0;
    field<s32>(resource, 0x14) = 0;
    if (!name) {
        ownName = NULL;
    } else {
        u32 v4 = strlen(name);
        if (v4 < 0x100) nameLength = v4;
        if (v4 >= 0x100) nameLength = 0x100;
        void* nameBuffer = (void*)vcall<s32>(allocator, 0x8, (s32)nameLength + 1, 4);
        memcpy(nameBuffer, (void*)name, nameLength);
        ownName = nameBuffer;
        field<u8>(nameBuffer, nameLength) = 0;
    }
    if (ownName) {
        field<s32>(resource, 0xC) = (s32)((u8*)ownName + -resource - 0xC);
    } else {
        field<s32>(resource, 0xC) = 0;
    }
    field<s32>(resource, 0x20) = 0;
    field<s32>(resource, 0x24) = 0;
    field<s32>(resource, 0x28) = 0;
    field<s32>(resource, 0x2C) = 0;
    field<s32>(resource, 0x30) = 0x3F800000;
    field<s32>(resource, 0x34) = 0x3F800000;
    field<s32>(resource, 0x38) = 0x3F800000;
    field<s32>(resource, 0x3C) = 0;
    field<s32>(resource, 0x40) = 0;
    field<s32>(resource, 0x44) = 0;
    field<s32>(resource, 0x48) = 0;
    field<s32>(resource, 0x4C) = 0;
    field<s32>(resource, 0x50) = 0;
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
    copy<8>((void*)(resource + 0x84), (void*)&sIdentityMtx34);
    copy<4>((void*)(resource + 0xA4), (void*)data_00430C88);
    field<s32>(resource, 0x18) |= 1;
    s32 v10 = vcall<s32>(allocator, 0x8, 0x14, 4);
    s32 lookupTable = v10;
    s32 j = 0x14;
    do {
        j--;
        field<u8>(v10, 0x0) = 0;
        v10++;
    } while (j != 0);
    s32 v13 = vcall<s32>(allocator, 0x8, 16, 4);
    s32 updater = v13;
    s32 k = 16;
    do {
        k--;
        field<u8>(v13, 0x0) = 0;
        v13++;
    } while (k != 0);
    if (updater != 0) {
        field<s32>(resource, 0xC8) = updater - (resource + 0xC8);
    } else {
        field<s32>(resource, 0xC8) = 0;
    }
    if (lookupTable != 0) {
        field<s32>(resource, 0xC4) = lookupTable - (resource + 0xC4);
    } else {
        field<s32>(resource, 0xC4) = 0;
    }
    field<s32>(lookupTable, 0x0) = (s32)(s32)0x80000000;
    s32 commands = vcall<s32>(allocator, 0x8, 0x210, 4);
    if (commands != 0) {
        s32 v18 = commands - 4;
        m = 0x42;
        do {
            field<s32>(v18, 0x4) = 0;
            m--;
            field<s32>(v18, 0x8) = 0;
            v18 += 8;
        } while (m != 0);
    }
    field<s32>(lookupTable, 0xC) = 0x210;
    if (commands != 0) {
        field<s32>(lookupTable, 0x10) = commands - (lookupTable + 16);
    } else {
        field<s32>(lookupTable, 0x10) = 0;
    }
    return (nw::gfx::ResFog*)resource;
}

s32 nw::gfx::Fog::createAnimGroup(nw::os::IAllocator* allocator)
{
    s32 b1c[1];
    s32 resGroup;
    nw::gfx::AnimGroup* newAnimGroup;
    s32 member;
    s32 v = 0;
    nw::gfx::AnimBinding* animBinding = mAnimBinding;
    s32 result = v;
    if (animBinding) {
        nw::gfx::ResTransformNode* resource = mResource;
        s32 animGroupsOffset = resource->mAnimGroupsOffset;
        s32 resAnimGroups = (s32)(animGroupsOffset == 0 ? (u8*)(void*)v : (u8*)resource + animGroupsOffset + 0x2C);
        if (resAnimGroups == 0) {
            resGroup = 0;
        } else {
            s32 v5 = field<s32>(resAnimGroups, 0x28);
            resGroup = v5 == 0 ? v : v5 + resAnimGroups + 0x28;
        }
        s32 v6 = v;
        nw::anim::ResAnimGroup* resAnimGroup = (nw::anim::ResAnimGroup*)resGroup;
        field<u8>(b1c, 0x0) = 1;
        nw::gfx::AnimGroup* animGroup = (nw::gfx::AnimGroup*)vcall<s32>(allocator, 0x8, 0x68, 4);
        if (animGroup) {
            new (animGroup) nw::gfx::AnimGroup(resAnimGroup, this, allocator);
            newAnimGroup = animGroup;
            s32 v9 = animGroup->initialize(field<s8>(b1c, 0x0));
            if ((v9 >> 0x1F) + 1 != 0) goto L38;
            if (newAnimGroup) {
                vcall<void>(newAnimGroup, 0x0);
                nw::os::IAllocator* allocator2 = newAnimGroup->mAllocator;
                vcall<void>(allocator2, 0xC, (s32)newAnimGroup);
            }
        }
        newAnimGroup = (nw::gfx::AnimGroup*)v6;
    L38:;
        if (!newAnimGroup) result = (s32)(s32)0x80000000;
        v = result;
        if ((result & (s32)0x80000000) >= 0) {
            s32 memberNum = newAnimGroup->mResAnimGroup->mMemberNum;
            for (s32 i = 0; i < memberNum; i++) {
                nw::anim::ResAnimGroup* resAnimGroup2 = newAnimGroup->mResAnimGroup;
                s32 membersOffset = resAnimGroup2->mMembersOffset;
                s32 members = (s32)(membersOffset == 0 ? (u8*)(void*)v6 : (u8*)resAnimGroup2 + membersOffset + 0x14);
                if (members == 0) {
                    member = 0;
                } else {
                    s32 v17 = members + (i << 4);
                    s32 v18 = field<s32>(v17, 0x28);
                    member = v18 == 0 ? v6 : v18 + v17 + 0x28;
                }
                if (field<s32>(member, 0x10) == 0x11) {
                    nw::gfx::ResTransformNode* resource2 = mResource;
                    newAnimGroup->mTargetObjectsBegin[i] = resource2;
                    newAnimGroup->mTargetsBegin[i] = (u8*)resource2 + field<s32>(member, 0x8);
                    newAnimGroup->mOriginalValues[i] = (u8*)mOriginalValue + field<s32>(member, 0x8);
                }
                newAnimGroup->mTargetIndicesBegin[i] = v6;
            }
            *animBinding->mAnimGroupsBegin = newAnimGroup;
            mAnimGroup = newAnimGroup;
        }
    }
    return v;
}

void nw::gfx::Fog::makeLookupTable(nw::gfx::ResImageLookupTable* table, nw::gfx::ResFogUpdater* updater, sead::Matrix44f* inverseProjectionMatrix)
{
    f32 value;
    s32 valueBits;
    f32 exponent;
    s32 entryNum = 0;
    s32 commandsOffset = table->mCommandsOffset;
    f32 prevValue = 0.0f;
    field<s32>(commandsOffset == 0 ? NULL : (u8*)table + commandsOffset + 0x10, 0x0) = 0;
    s32 commandsOffset2 = table->mCommandsOffset;
    field<s32>(commandsOffset2 == 0 ? NULL : (u8*)table + commandsOffset2 + 0x10, 0x4) = 0xF00E6;
    s32 commandsOffset3 = table->mCommandsOffset;
    s32 step = entryNum;
    field<s32>(commandsOffset3 == 0 ? NULL : (u8*)table + commandsOffset3 + 0x10, 0xC) = 0x7FF00E8;
    do {
        if (mWScale != 0.0f) {
            f32 near = mNear;
            value = near + (f32)step * 0.0078125f * (mFar - near);
        } else {
            f32 depthRate = (f32)step * -0.0078125f;
            value = -(inverseProjectionMatrix->m[11] + inverseProjectionMatrix->m[10] * depthRate) / (inverseProjectionMatrix->m[15] + inverseProjectionMatrix->m[14] * depthRate);
        }
        f32 minDepth = updater->mMinDepth;
        if (value <= minDepth) {
            value = 1.0f;
        } else {
            f32 maxDepth = updater->mMaxDepth;
            if (value > maxDepth) {
                value = 0.0f;
            } else {
                u32 type = updater->mType;
                if ((u8)type != 1) {
                    if ((u8)type != 2) {
                        if ((u8)type != 3) goto L66;
                        f32 x4 = (value - minDepth) * updater->mDensity / (maxDepth - minDepth);
                        exponent = -x4 * x4;
                    } else {
                        exponent = (value - minDepth) * -updater->mDensity / (maxDepth - minDepth);
                    }
                    value = expF(exponent);
                } else {
                    value = (maxDepth - value) / (maxDepth - minDepth);
                }
            }
        }
    L66:;
        if (step > 0) {
            f32 difference = (value - prevValue + 2.0f) * 2048.0f;
            if (difference < 0.0f) {
                difference = 0.0f;
            } else if (difference >= 8192.0f) {
                difference = 8191.0f;
            }
            s32 differenceBits = toInt(difference - 4096.0f) & 0x1FFF;
            if (!(prevValue <= 0.0f) && 0xFF != (s32)((u32)(bits(prevValue) << 1) >> 0x18)) {
                f32 x10 = prevValue * 2048.0f;
                valueBits = x10 < 2048.0f ? toUInt(x10) : 0x7FF;
            } else {
                valueBits = 0;
            }
            s32 entry = differenceBits | (valueBits & 0x7FF) << 0xD;
            s32 commandsOffset4 = table->mCommandsOffset;
            s32 commandIndex = entryNum != 0 ? entryNum + 3 : 2;
            if (commandsOffset4 != 0) commandsOffset4 = (s32)((u8*)table + commandsOffset4 + 0x10);
            entryNum++;
            field<s32>(commandsOffset4, commandIndex * 4) = entry;
        }
        prevValue = value;
        step++;
    } while ((u32)step <= 128);
}

// The parameters after the resource are a SceneNodeDescription passed by value.
void nw::gfx::Fog::getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResTransformNode* resource, s32 flags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup)
{
    s32 b30[1];
    s32 nodeFlagsCopy[1];
    field<s32>(nodeFlagsCopy, 0x0) = flags;
    s32 alignment = calculator->mAlignment;
    calculator->mSize = (s32)((s32)(calculator->mSize + alignment) - 1 & ~(alignment - 1)) + 0x16C;
    nw::gfx::TransformNode::addInitializeMemorySize(calculator, resource, field<s32>(nodeFlagsCopy, 0x0), maxCallbackNum, maxChildNum, maxAnimObjectNumPerGroup);
    s32 alignment2 = calculator->mAlignment;
    calculator->mSize = (s32)((s32)(calculator->mSize + alignment2) - 1 & ~(alignment2 - 1)) + 16;
    if (field<u8>(nodeFlagsCopy, 0x1) != 0 && resource->mAnimGroupNum > 0) {
        nw::anim::ResAnimGroup* resAnimGroup = NULL;
        field<u8>(b30, 0x0) = (s32)resAnimGroup;
        s32 animGroupsOffset = resource->mAnimGroupsOffset;
        nw::anim::ResAnimGroup* resAnimGroup2 = animGroupsOffset == 0 ? resAnimGroup : (nw::anim::ResAnimGroup*)((u8*)resource + animGroupsOffset + 0x2C);
        if (!resAnimGroup2) {
            resAnimGroup = NULL;
        } else {
            s32 v2 = field<s32>(resAnimGroup2, 0x28);
            if (v2 != 0) resAnimGroup = (nw::anim::ResAnimGroup*)((u8*)resAnimGroup2 + v2 + 0x28);
        }
        field<u8>(b30, 0x0) = 1;
        s32 alignment3 = calculator->mAlignment;
        calculator->mSize = (s32)((s32)(calculator->mSize + alignment3) - 1 & ~(alignment3 - 1)) + 0x68;
        nw::gfx::AnimGroup::addInitializeMemorySize(calculator, resAnimGroup, field<s8>(b30, 0x0));
    }
    s32 alignment4 = calculator->mAlignment;
    calculator->mSize = (s32)((s32)(calculator->mSize + alignment4) - 1 & ~(alignment4 - 1)) + 0xCC;
}

nw::gfx::Fog* nw::gfx::Fog::create(nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator)
{
    nw::gfx::SceneNode** childrenEnd2;
    nw::gfx::SceneNode* child;
    nw::gfx::ResTransformNode* resTransformNode = resource;
    if (!resTransformNode || (0x40000042 & ~resTransformNode->mTypeInfo) != 0) resTransformNode = NULL;
    nw::gfx::ResTransformNode* resTransformNode2 = resTransformNode;
    nw::gfx::TransformNode* transformNode = (nw::gfx::TransformNode*)vcall<s32>(allocator, 0x8, 0x16C, 4);
    if (transformNode) {
        new (transformNode) nw::gfx::TransformNode(allocator, resTransformNode2, description);
        field<s32>(transformNode, 0x0) = (s32)data_003D85BC;
        field<s32>(transformNode, 0x148) = 0;
        field<s32>(transformNode, 0x14C) = 0;
        field<s32>(transformNode, 0x150) = 0;
        field<s32>(transformNode, 0x154) = 0;
        field<f32>(transformNode, 0x158) = 0.0f;
        field<f32>(transformNode, 0x15C) = 0.0f;
        field<f32>(transformNode, 0x160) = 0.0f;
        field<s32>(transformNode, 0x164) = 0;
        field<s32>(transformNode, 0x168) = 0;
    }
    nw::gfx::TransformNode* transformNode2 = transformNode;
    ((void (*)(s32, s32))field<s32>(field<s32>(transformNode, 0x0), 0x24))((s32)transformNode2, (s32)allocator);
    if (parent) {
        nw::gfx::SceneNode* parent2 = parent->mParent;
        if ((!parent2 || (parent2 != transformNode2 && !parent2->isDescendantOf(transformNode2))) && !transformNode2->mParent) {
            u32 childrenCapacity = parent->mChildrenCapacity;
            s32 isAdded = 1;
            if ((s32)(childrenCapacity & 0x3FFFFFFF) <= (s32)((u8*)parent->mChildrenEnd + -(s32)parent->mChildrenBegin) >> 2) {
                s32 newCapacity = (s32)(childrenCapacity & 0x3FFFFFFF) != 0 ? (s32)((childrenCapacity & 0x3FFFFFFF) << 1) : 1;
                if ((s32)(childrenCapacity & 0x3FFFFFFF) >= newCapacity) {
                    isAdded = 1;
                } else if (parent->mChildrenAllocator && (s32)(childrenCapacity >> 0x1E) == 1) {
                    nw::os::IAllocator* childrenAllocator = parent->mChildrenAllocator;
                    s32 v7 = vcall<s32>(childrenAllocator, 0x8, newCapacity << 2, 32);
                    nw::gfx::SceneNode** childrenBegin = parent->mChildrenBegin;
                    nw::gfx::SceneNode** childrenEnd = parent->mChildrenEnd;
                    s32 newChildren = v7;
                    s32 childNum = 0;
                    if (childrenBegin != childrenEnd) {
                        s32 v11 = newChildren;
                        do {
                            s32 v12 = v11;
                            if (v12 != 0) child = *childrenBegin;
                            childrenBegin = &childrenBegin[1];
                            if (v12 != 0) field<s32>(v11, 0x0) = (s32)child;
                            v11 += 4;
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
                    isAdded = 1;
                } else {
                    isAdded = 0;
                }
                if (isAdded == 0) goto L80;
            }
            childrenEnd2 = parent->mChildrenEnd;
            if (childrenEnd2) *childrenEnd2 = transformNode2;
            parent->mChildrenEnd = &parent->mChildrenEnd[1];
        L80:;
            if (isAdded != 0) transformNode2->mParent = parent->mChildrenOwner;
        }
    }
    return (nw::gfx::Fog*)transformNode2;
}

// The lookup table is made anew only when the camera's depth range or the fog has changed.
void nw::gfx::Fog::update(nw::gfx::Camera* camera)
{
    nw::gfx::ResFogUpdater* updater;
    nw::gfx::ResImageLookupTable* lookupTable = NULL;
    nw::gfx::ResTransformNode* resource = mResource;
    s32 v = field<s32>(resource, 0xC8);
    if (v != 0) updater = (nw::gfx::ResFogUpdater*)((u8*)resource + v + 0xC8);
    s32 v2 = field<s32>(resource, 0xC4);
    if (v == 0) updater = (nw::gfx::ResFogUpdater*)lookupTable;
    if (v2 != 0) lookupTable = (nw::gfx::ResImageLookupTable*)((u8*)resource + v2 + 0xC4);
    nw::gfx::ProjectionUpdater* projectionUpdater = camera->mProjectionUpdater;
    s32 projection = vcall<s32>(projectionUpdater, 0x14);
    f32 nearClip = field<f32>(projection, 0x4);
    nw::gfx::ResFogUpdater* tableValues = mTableValues;
    f32 farClip = field<f32>(projection, 0x8);
    f32 wScale = camera->mWScale;
    if (nw::gfx::isNearlyEqual(mNear, nearClip) && nw::gfx::isNearlyEqual(mFar, farClip) && nw::gfx::isNearlyEqual(mWScale, wScale) && nw::gfx::isNearlyEqual(tableValues->mDensity, updater->mDensity) && (u8)updater->mType == (s32)tableValues->mType && nw::gfx::isNearlyEqual(tableValues->mMaxDepth, updater->mMaxDepth) && nw::gfx::isNearlyEqual(tableValues->mMinDepth, updater->mMinDepth)) return;
    mNear = nearClip;
    mFar = farClip;
    mWScale = wScale;
    tableValues->mDensity = updater->mDensity;
    tableValues->mType = (u8)updater->mType;
    tableValues->mMaxDepth = updater->mMaxDepth;
    tableValues->mMinDepth = updater->mMinDepth;
    makeLookupTable(lookupTable, updater, &camera->mInverseProjectionMatrix);
}

nw::gfx::Fog::~Fog()
{
    nw::gfx::AnimGroup* animGroup = mAnimGroup;
    if (animGroup) {
        vcall<void>(animGroup, 0x0);
        nw::os::IAllocator* allocator = animGroup->mAllocator;
        vcall<void>(allocator, 0xC, (s32)animGroup);
        mAnimGroup = NULL;
    }
    nw::gfx::ResFog* originalValue = mOriginalValue;
    if (originalValue) {
        nw::os::IAllocator* allocator2 = mAllocator;
        vcall<void>(allocator2, 0xC, (s32)originalValue);
        mOriginalValue = NULL;
    }
    nw::gfx::ResFogUpdater* tableValues = mTableValues;
    if (tableValues) {
        nw::os::IAllocator* tableValuesAllocator = mTableValuesAllocator;
        vcall<void>(tableValuesAllocator, 0xC, (s32)tableValues);
    }
    nw::gfx::ResFog* dynamicResource = mDynamicResource;
    if (dynamicResource) nw::gfx::destroyResFog(mDynamicResourceAllocator, dynamicResource);
}

// The stream stays where the file is and is only flushed, or is copied to main or video memory of the driver.
void nw::gfx::placeVertexStream(s32 bufferObject, nw::gfx::ResVertexStream* stream, s32 memoryArea)
{
    s32 streamSize = stream->mStreamSize;
    void* sNngxAllocator2 = sNngxAllocator;
    s32 area = (u32)memoryArea >> 16 << 16;
    if (area == 0x2010000) {
        s32 streamOffset = stream->mStreamOffset;
        flushDataCache(streamOffset != 0 ? (u8*)stream + streamOffset + 0x18 : NULL, streamSize);
        return;
    }
    if (area > 0x2010000) {
        if (area + (s32)(s32)0xFDFF0000 == 0x10000 || area + (s32)(s32)0xFDFF0000 == 0x20000) {
            void* vramAddress = (void*)((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(area & 0x30000, 0x102, bufferObject, streamSize);
            s32 streamOffset2 = stream->mStreamOffset;
            nngxAddVramDmaCommand(streamOffset2 != 0 ? (u8*)stream + streamOffset2 + 0x18 : NULL, vramAddress, streamSize);
            stream->mAddress = (s32)vramAddress;
            stream->mMemoryArea = area & 0x30000;
        }
    } else if (area + (s32)(s32)0xFF000000 == 0x10000) {
        s32 v7 = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x102, bufferObject, streamSize);
        s32 streamOffset3 = stream->mStreamOffset;
        void* mainMemoryCopy = (void*)v7;
        memcpy(mainMemoryCopy, streamOffset3 != 0 ? (u8*)stream + streamOffset3 + 0x18 : NULL, streamSize);
        flushDataCache(mainMemoryCopy, streamSize);
        stream->mAddress = (s32)mainMemoryCopy;
        bufferObject = 0x10000;
        stream->mMemoryArea = bufferObject;
    }
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::Fog::getRuntimeTypeInfo()
{
    return (nw::ut::internal::RuntimeTypeInfo*)&data_003F1468;
}
