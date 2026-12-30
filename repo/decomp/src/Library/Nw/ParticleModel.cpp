#include "Library/Nw/ParticleModel.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/MaterialBufferOption.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/ParticleCollection.hpp"
#include "Library/Nw/ParticleSet.hpp"
#include "Library/Nw/ParticleShape.hpp"
#include "Library/Nw/ParticleStream.hpp"
#include "Library/Nw/ParticleVertexStream.hpp"
#include "Library/Nw/PlayPolicyLoop.hpp"
#include "Library/Nw/ResLightingLookupTable.hpp"
#include "Library/Nw/ResParticleModel.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

extern f32 sDefaultParticleParameterOne[4];
extern u8 data_003D8154[];
extern u8 data_003D8188[];
extern u8 data_003D8384[];

// Takes two buffers, one to write while the other is drawn, from the given memory and clears them.
nw::gfx::ParticleVertexStream* nw::gfx::ParticleShape::addParticleStream(s32 usage, s32 format, s32 dimension, s32 capacity, u8** buffer)
{
    s32 componentSize = 1;
    void* streamBuffer = (void*)((s32)&(*buffer)[31] & ~0x1F);
    if (format - 0x1400 == 6) componentSize = 4;
    s32 bufferSize = (capacity + 8) * dimension * componentSize;
    *buffer = (u8*)((u8*)streamBuffer + bufferSize * 2);
    __aeabi_memclr(streamBuffer, bufferSize);
    __aeabi_memclr((u8*)streamBuffer + bufferSize, bufferSize);
    mVertexStreams[mVertexStreamNum].mUsage = usage;
    mVertexStreams[mVertexStreamNum].mFormat = format;
    mVertexStreams[mVertexStreamNum].mDimension = dimension;
    mVertexStreams[mVertexStreamNum].mIsPerParticle = true;
    mVertexStreams[mVertexStreamNum].mBuffers[0] = streamBuffer;
    mVertexStreams[mVertexStreamNum].mBuffers[1] = (u8*)streamBuffer + bufferSize;
    mVertexStreams[mVertexStreamNum].mCommands[0] = NULL;
    mVertexStreams[mVertexStreamNum].mCommands[1] = NULL;
    s32 newStreamNum = mVertexStreamNum + 1;
    mVertexStreamNum = newStreamNum;
    return (nw::gfx::ParticleVertexStream*)((u8*)this + newStreamNum * 28 + 0x1C);
}

// Copies the value that all particles share into the given memory.
nw::gfx::ParticleVertexStream* nw::gfx::ParticleShape::addParameter(s32 usage, s32 format, s32 dimension, void* value, u8** buffer)
{
    s32 valueSize = dimension * (format - 0x1400 == 6 ? 4 : 1);
    void* valueBuffer = (void*)((s32)&(*buffer)[31] & ~0x1F);
    *buffer = (u8*)((u8*)valueBuffer + valueSize);
    memcpy(valueBuffer, value, valueSize);
    mVertexStreams[mVertexStreamNum].mUsage = usage;
    mVertexStreams[mVertexStreamNum].mFormat = format;
    mVertexStreams[mVertexStreamNum].mDimension = dimension;
    mVertexStreams[mVertexStreamNum].mIsPerParticle = false;
    mVertexStreams[mVertexStreamNum].mBuffers[0] = valueBuffer;
    mVertexStreams[mVertexStreamNum].mBuffers[1] = NULL;
    mVertexStreams[mVertexStreamNum].mCommands[0] = NULL;
    mVertexStreams[mVertexStreamNum].mCommands[1] = NULL;
    s32 newStreamNum = mVertexStreamNum + 1;
    mVertexStreamNum = newStreamNum;
    return (nw::gfx::ParticleVertexStream*)((u8*)this + newStreamNum * 28 + 0x1C);
}

s32 nw::gfx::ParticleShape::addParticleStreamSize(s32 format, s32 dimension, s32 capacity, s32 size)
{
    s32 bufferSize = (capacity + 8) * dimension * (format - 0x1400 == 6 ? 4 : 1);
    return bufferSize + (((size + 0x1F & ~0x1F) + bufferSize + 0x1F & ~0x1F) + bufferSize);
}

s32 nw::gfx::ParticleShape::addParameterSize(s32 format, s32 dimension, s32 size)
{
    return dimension * (format - 0x1400 == 6 ? 4 : 1) + (size + 0x1F & ~0x1F);
}

void nw::gfx::ParticleSet::getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleSet* resource, nw::gfx::ParticleSetDescription* description)
{
    nw::gfx::ResParticleUpdater* resUpdater;
    s32 nodeDescriptionFlags[1];
    nw::gfx::ResParticleInitializer* resInitializer;
    s32 nodeDescription[1];
    s32 entry;
    s32 isUpdatersEnd;
    s32 newSize;
    s32 isInitializersEnd;
    s32 maxInitializerNum = description->mMaxInitializerNum;
    s32 initializerNum = resource->mInitializerNum;
    s32 updaterNum = resource->mUpdaterNum;
    s32 alignment = calculator->mAlignment;
    if (initializerNum > maxInitializerNum) maxInitializerNum = initializerNum;
    s32 maxUpdaterNum = description->mMaxUpdaterNum;
    calculator->mAlignment = 4;
    if (updaterNum > maxUpdaterNum) maxUpdaterNum = updaterNum;
    s32 maxAlignment = calculator->mMaxAlignment;
    s32 initializerWordPairNum = maxInitializerNum * 3;
    s32 updaterWordNum = maxUpdaterNum * 7;
    if ((u32)maxAlignment < 4) maxAlignment = 4;
    calculator->mMaxAlignment = maxAlignment;
    u32 size = calculator->mSize;
    calculator->mAlignment = alignment;
    calculator->mSize = (s32)((s32)size + 3 & ~3) + 0x90;
    s32 maxAlignment2 = calculator->mMaxAlignment;
    if ((u32)maxAlignment2 < (u32)alignment) maxAlignment2 = alignment;
    calculator->mMaxAlignment = maxAlignment2;
    s32 alignment2 = calculator->mAlignment;
    calculator->mAlignment = 4;
    s32 maxAlignment3 = calculator->mMaxAlignment;
    if ((u32)maxAlignment3 < 4) maxAlignment3 = 4;
    calculator->mMaxAlignment = maxAlignment3;
    u32 size2 = calculator->mSize;
    calculator->mAlignment = alignment2;
    calculator->mSize = (initializerWordPairNum << 3) + ((s32)size2 + 3 & ~3);
    s32 maxAlignment4 = calculator->mMaxAlignment;
    if ((u32)maxAlignment4 < (u32)alignment2) maxAlignment4 = alignment2;
    calculator->mMaxAlignment = maxAlignment4;
    s32 alignment3 = calculator->mAlignment;
    calculator->mAlignment = 4;
    s32 maxAlignment5 = calculator->mMaxAlignment;
    if ((u32)maxAlignment5 < 4) maxAlignment5 = 4;
    calculator->mMaxAlignment = maxAlignment5;
    u32 size3 = calculator->mSize;
    calculator->mAlignment = alignment3;
    calculator->mSize = (updaterWordNum << 2) + ((s32)size3 + 3 & ~3);
    s32 maxAlignment6 = calculator->mMaxAlignment;
    if ((u32)maxAlignment6 < (u32)alignment3) maxAlignment6 = alignment3;
    calculator->mMaxAlignment = maxAlignment6;
    s32 initializersOffset = resource->mInitializersOffset;
    if (initializersOffset != 0) entry = (s32)((u8*)resource + initializersOffset + 0x38);
    s32 initializerNum2 = resource->mInitializerNum;
    if (initializersOffset == 0) entry = 0;
    s32 initializersEnd = entry + (initializerNum2 << 2);
    s32 isInitializersEmpty = entry != initializersEnd ? 0 : 1;
    if ((isInitializersEmpty ^ 1) != 0) {
        do {
            s32 initializerEntry = entry;
            entry += 4;
            s32 initializerOffset = field<s32>(initializerEntry, 0x0);
            s32 nextInitializerEntry = entry;
            s32 initializer = initializerOffset == 0 ? 0 : initializerOffset + initializerEntry;
            resInitializer = (nw::gfx::ResParticleInitializer*)initializer;
            s32 isInitializerDynamic = field<u8>(initializer, 0x4);
            if (isInitializerDynamic != 0) isInitializerDynamic = 1;
            if (isInitializerDynamic != 0) nw::gfx::addParticleInitializerMemorySize(calculator, &resInitializer);
            isInitializersEnd = nextInitializerEntry != initializersEnd ? 0 : 1;
        } while ((isInitializersEnd ^ 1) != 0);
    }
    s32 updatersOffset = resource->mUpdatersOffset;
    if (updatersOffset != 0) entry = (s32)((u8*)resource + updatersOffset + 0x40);
    s32 updaterNum2 = resource->mUpdaterNum;
    if (updatersOffset == 0) entry = 0;
    s32 updatersEnd = entry + (updaterNum2 << 2);
    s32 isUpdatersEmpty = entry != updatersEnd ? 0 : 1;
    if ((isUpdatersEmpty ^ 1) != 0) {
        do {
            s32 updaterEntry = entry;
            entry += 4;
            s32 updaterOffset = field<s32>(updaterEntry, 0x0);
            s32 nextUpdaterEntry = entry;
            s32 updater = updaterOffset == 0 ? 0 : updaterOffset + updaterEntry;
            resUpdater = (nw::gfx::ResParticleUpdater*)updater;
            s32 isUpdaterDynamic = field<u8>(updater, 0x4);
            if (isUpdaterDynamic != 0) isUpdaterDynamic = 1;
            if (isUpdaterDynamic != 0) nw::gfx::addParticleUpdaterMemorySize(calculator, &resUpdater);
            isUpdatersEnd = nextUpdaterEntry != updatersEnd ? 0 : 1;
        } while ((isUpdatersEnd ^ 1) != 0);
    }
    field<u8>(nodeDescription, 0x0) = description->mIsFixedSizeMemory;
    field<u8>(nodeDescription, 0x1) = description->mIsAnimationEnabled;
    s32 maxCallbackNum = description->mMaxCallbackNum;
    s32 maxChildNum = description->mMaxChildNum;
    s32 maxAnimObjectNumPerGroup = description->mMaxAnimObjectNumPerGroup;
    field<s32>(nodeDescriptionFlags, 0x0) = field<s32>(nodeDescription, 0x0);
    s32 alignment4 = calculator->mAlignment;
    calculator->mAlignment = 32;
    s32 maxAlignment7 = calculator->mMaxAlignment;
    if ((u32)maxAlignment7 < 32) maxAlignment7 = 32;
    calculator->mMaxAlignment = maxAlignment7;
    u32 size4 = calculator->mSize;
    calculator->mAlignment = alignment4;
    calculator->mSize = ((s32)size4 + 0x1F & ~0x1F) + (maxChildNum << 2);
    s32 maxAlignment8 = calculator->mMaxAlignment;
    if ((u32)maxAlignment8 < (u32)alignment4) maxAlignment8 = alignment4;
    calculator->mMaxAlignment = maxAlignment8;
    if (maxCallbackNum != 0) {
        s32 alignment5 = calculator->mAlignment;
        s32 sizeWithCallbackArray = (s32)((s32)(calculator->mSize + alignment5) - 1 & ~(alignment5 - 1)) + 0x14;
        calculator->mSize = sizeWithCallbackArray;
        newSize = (sizeWithCallbackArray + calculator->mAlignment - 1 & ~(alignment5 - 1)) + (maxCallbackNum << 2);
    } else {
        s32 alignment6 = calculator->mAlignment;
        newSize = (s32)((s32)(calculator->mSize + alignment6) - 1 & ~(alignment6 - 1)) + 0x14;
    }
    calculator->mSize = newSize;
    if (field<u8>(nodeDescriptionFlags, 0x1) != 0 && resource) {
        s32 animGroupNum = resource->mAnimGroupNum;
        if (animGroupNum != 0) {
            s32 alignment7 = calculator->mAlignment;
            s32 alignment8 = calculator->mAlignment;
            s32 alignment9 = calculator->mAlignment;
            calculator->mSize = ((s32)(((s32)(((s32)(calculator->mSize + alignment7) - 1 & ~(alignment7 - 1)) + alignment8) + 0x2B & ~(alignment8 - 1)) + (animGroupNum << 2) + alignment9) - 1 & ~(alignment9 - 1)) + (animGroupNum * maxAnimObjectNumPerGroup << 2);
        }
    }
    s32 particleCollectionOffset = resource->mParticleCollectionOffset;
    nw::gfx::ParticleCollection::getMemorySize(calculator, particleCollectionOffset != 0 ? (nw::gfx::ResParticleCollection*)((u8*)resource + particleCollectionOffset + 0x30) : NULL);
}

nw::gfx::ParticleSet* nw::gfx::ParticleSet::create(nw::gfx::TransformNode* parent, nw::gfx::ResParticleSet* resource, nw::gfx::ParticleSetDescription* description, nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator, nw::gfx::ParticleShape* shape)
{
    s32 isUpdaterOwned[1];
    nw::gfx::ResParticleInitializer* dynamicInitializer;
    nw::gfx::ResParticleUpdater* dynamicUpdater;
    s32 work[12];
    s32 v70;
    s32 v74;
    nw::gfx::SceneNode* childrenBegin2;
    nw::gfx::SceneNode** childrenEnd2;
    s32 v24;
    s32 ownerFlag;
    nw::gfx::ResParticleInitializer* usedInitializer;
    nw::gfx::ParticleInitializer* newInitializer;
    s32 isInitializersEnd;
    s32 v62;
    nw::gfx::ResParticleUpdater* usedUpdater;
    s32 isUpdaterAddable;
    nw::gfx::ParticleUpdater* newUpdater;
    s32 isUpdatersEnd;
    void* streamBuffers2;
    void* streamBuffers;
    void* streamBuffers4;
    void* streamBuffers3;
    nw::gfx::ResParticleSet* resParticleSet = resource;
    if (!resParticleSet || (0x40000001 & ~resParticleSet->mTypeInfo) != 0) resParticleSet = NULL;
    field<s32>(work, 0x18) = (s32)resParticleSet;
    nw::gfx::ResParticleSet* resSet = resParticleSet;
    s32 maxInitializerNum = description->mMaxInitializerNum;
    s32 initializerNum = resParticleSet->mInitializerNum;
    s32 maxUpdaterNum = description->mMaxUpdaterNum;
    if (initializerNum > maxInitializerNum) maxInitializerNum = initializerNum;
    field<s32>(work, 0x14) = maxUpdaterNum;
    s32 updaterNum = resSet->mUpdaterNum;
    if (updaterNum > maxUpdaterNum) field<s32>(work, 0x14) = updaterNum;
    s32 initializerWordPairNum = maxInitializerNum * 3;
    field<s32>(work, 0x2C) = initializerWordPairNum;
    nw::gfx::ParticleSet* particleSet = (nw::gfx::ParticleSet*)vcall<s32>(allocator, 0x8, ((initializerWordPairNum << 3) + 0x93 & ~3) + (field<s32>(work, 0x14) * 7 << 2), 4);
    if (particleSet) {
        new (particleSet) nw::gfx::ParticleSet(allocator, (nw::gfx::ResParticleSet*)field<s32>(work, 0x18), description);
        field<s32>(work, 0x10) = (s32)((u8*)particleSet + 0x90);
        s32 initializeResult = particleSet->initialize(allocator);
        if ((initializeResult >> 0x1F) + 1 != 0) {
            if (parent) {
                nw::gfx::SceneNode* grandParent = parent->mParent;
                if ((!grandParent || (grandParent != particleSet && !grandParent->isDescendantOf(particleSet))) && !particleSet->mParent) {
                    u32 childrenCapacity = parent->mChildrenCapacity;
                    s32 isAttachable = 1;
                    if ((s32)(childrenCapacity & 0x3FFFFFFF) <= (s32)((u8*)parent->mChildrenEnd + -(s32)parent->mChildrenBegin) >> 2) {
                        s32 newChildCapacity = (s32)(childrenCapacity & 0x3FFFFFFF) != 0 ? (s32)((childrenCapacity & 0x3FFFFFFF) << 1) : 1;
                        if ((s32)(childrenCapacity & 0x3FFFFFFF) >= newChildCapacity) {
                            isAttachable = 1;
                        } else if (parent->mChildrenAllocator && (s32)(childrenCapacity >> 0x1E) == 1) {
                            nw::os::IAllocator* childrenAllocator = parent->mChildrenAllocator;
                            s32 newMemory = vcall<s32>(childrenAllocator, 0x8, newChildCapacity << 2, 32);
                            nw::gfx::SceneNode** childrenBegin = parent->mChildrenBegin;
                            nw::gfx::SceneNode** childrenEnd = parent->mChildrenEnd;
                            s32 newChildren = newMemory;
                            s32 oldChildNum = 0;
                            if (childrenBegin != childrenEnd) {
                                s32 childDest = newChildren;
                                do {
                                    s32 v13 = childDest;
                                    if (v13 != 0) childrenBegin2 = *childrenBegin;
                                    childrenBegin = &childrenBegin[1];
                                    if (v13 != 0) field<s32>(childDest, 0x0) = (s32)childrenBegin2;
                                    childDest += 4;
                                } while (childrenBegin != childrenEnd);
                                childrenBegin = parent->mChildrenBegin;
                                oldChildNum = (s32)((u8*)parent->mChildrenEnd + -(s32)childrenBegin) >> 2;
                            }
                            if (childrenBegin) {
                                nw::os::IAllocator* childrenAllocator2 = parent->mChildrenAllocator;
                                vcall<void>(childrenAllocator2, 0xC, (s32)childrenBegin);
                            }
                            parent->mChildrenBegin = (nw::gfx::SceneNode**)newChildren;
                            parent->mChildrenEnd = (nw::gfx::SceneNode**)(newChildren + (oldChildNum << 2));
                            parent->mChildrenCapacity = parent->mChildrenCapacity & (s32)0xC0000000 | newChildCapacity;
                            isAttachable = 1;
                        } else {
                            isAttachable = 0;
                        }
                        if (isAttachable == 0) goto L98;
                    }
                    childrenEnd2 = parent->mChildrenEnd;
                    if (childrenEnd2) *childrenEnd2 = particleSet;
                    parent->mChildrenEnd = &parent->mChildrenEnd[1];
                L98:;
                    if (isAttachable != 0) particleSet->mParent = parent->mChildrenOwner;
                }
            }
            s32 initializerBuffer = field<s32>(work, 0x10) + 3 & ~3;
            s32 initializerArrayCapacity = (field<s32>(work, 0xC) & (s32)0xC0000000 | maxInitializerNum) & 0x3FFFFFFF;
            s32 isSuccess = 1;
            field<s32>(work, 0x4) = initializerBuffer;
            field<s32>(work, 0x0) = 0;
            field<s32>(work, 0x8) = initializerBuffer;
            field<s32>(work, 0xC) = initializerArrayCapacity;
            if ((u32)(s32)&particleSet->mInitializerAllocator != (u32)(s32)work) {
                s32 v19 = field<s32>(work, 0x4);
                s32 v20 = field<s32>(work, 0xC);
                field<s32>(work, 0x4) = (s32)particleSet->mInitializersBegin;
                field<s32>(work, 0x8) = (s32)particleSet->mInitializersEnd;
                field<s32>(work, 0xC) = particleSet->mInitializerCapacity;
                field<s32>(work, 0x0) = (s32)particleSet->mInitializerAllocator;
                particleSet->mInitializersBegin = (nw::gfx::ParticleInitializer*)v19;
                particleSet->mInitializersEnd = (nw::gfx::ParticleInitializer*)initializerBuffer;
                particleSet->mInitializerCapacity = v20;
                particleSet->mInitializerAllocator = NULL;
            }
            s32 v21 = field<s32>(work, 0x4);
            s32 i = 1;
            s32 v22 = field<s32>(work, 0x8) - v21;
            s32 v23 = (s32)(((s64)0x2AAAAAAB * v22) >> 32);
            if ((v23 >> 2) - (v23 >> 0x1F) + 1 > 1) {
                do {
                    v24 = (s32)(((s64)0x2AAAAAAB * v22) >> 32);
                    i++;
                } while ((v24 >> 2) - (v24 >> 0x1F) + 1 > i);
            }
            s32 v25 = field<s32>(work, 0x0);
            field<s32>(work, 0x8) = v21;
            if (v25 != 0) {
                s32 v26 = field<s32>(work, 0x4);
                if (v26 != 0) {
                    s32 v27 = field<s32>(work, 0x0);
                    vcall<void>(v27, 0xC, v26);
                }
            }
            s32 v30 = field<s32>(work, 0x18);
            field<s32>(work, 0x10) = initializerBuffer + (field<s32>(work, 0x2C) << 3);
            s32 v31 = field<s32>(v30, 0x38);
            s32 initializerEntries = v31 == 0 ? 0 : v30 + v31 + 0x38;
            s32 initializerEntriesEnd = initializerEntries + (field<s32>(v30, 0x34) << 2);
            s32 initializerEntry = initializerEntries;
            s32 v35 = initializerEntries != initializerEntriesEnd ? 0 : 1;
            field<s32>(work, 0x28) = initializerEntriesEnd;
            if ((v35 ^ 1) != 0) {
                do {
                    s32 currentInitializerEntry = initializerEntry;
                    initializerEntry = currentInitializerEntry + 4;
                    field<s32>(work, 0x24) = currentInitializerEntry + 4;
                    s32 initializerOffset = field<s32>(currentInitializerEntry, 0x0);
                    s32 resInitializer = initializerOffset == 0 ? 0 : currentInitializerEntry + initializerOffset;
                    dynamicInitializer = (nw::gfx::ResParticleInitializer*)resInitializer;
                    s32 isInitializerDynamic = field<u8>(resInitializer, 0x4);
                    if (isInitializerDynamic != 0) isInitializerDynamic = 1;
                    if (isInitializerDynamic == 0) {
                        ownerFlag = initializerEntriesEnd & ~0xFF;
                        usedInitializer = (nw::gfx::ResParticleInitializer*)resInitializer;
                    } else {
                        ownerFlag = initializerEntriesEnd & ~0xFF | 1;
                        nw::gfx::ResParticleInitializer* clonedInitializer = nw::gfx::cloneParticleInitializer(&dynamicInitializer, allocator);
                        if (!clonedInitializer) isSuccess = 0;
                        usedInitializer = clonedInitializer;
                    }
                    s32 isInitializerAddable = 0;
                    v74 = isInitializerAddable;
                    u32 initializerCapacity = particleSet->mInitializerCapacity;
                    v70 = dynamicInitializer->mTypeInfo;
                    s32 v43 = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)particleSet->mInitializersEnd + -(s32)particleSet->mInitializersBegin)) >> 32);
                    if ((s32)(initializerCapacity & 0x3FFFFFFF) <= (v43 >> 2) - (v43 >> 0x1F)) {
                        s32 newInitializerCapacity = (s32)(initializerCapacity & 0x3FFFFFFF) != 0 ? (s32)((initializerCapacity & 0x3FFFFFFF) << 1) : 1;
                        if ((s32)(initializerCapacity & 0x3FFFFFFF) >= newInitializerCapacity) {
                            isInitializerAddable = 1;
                        } else if (particleSet->mInitializerAllocator && (s32)(particleSet->mInitializerCapacity >> 0x1E) == 1) {
                            nw::os::IAllocator* initializerAllocator = particleSet->mInitializerAllocator;
                            s32 newInitializerMemory = vcall<s32>(initializerAllocator, 0x8, newInitializerCapacity * 0x18, 32);
                            nw::gfx::ParticleInitializer* initializersBegin = particleSet->mInitializersBegin;
                            nw::gfx::ParticleInitializer* initializersEnd = particleSet->mInitializersEnd;
                            s32 newInitializers = newInitializerMemory;
                            s32 oldInitializerNum = 0;
                            if (initializersBegin != initializersEnd) {
                                s32 initializerDest = newInitializers;
                                do {
                                    if (initializerDest != 0) {
                                        void** p = &initializersBegin->mTargetBuffers[0];
                                        copy<4>((void*)initializerDest, initializersBegin);
                                        initializersBegin = (nw::gfx::ParticleInitializer*)&p[-4];
                                        copy<2>((void*)(initializerDest + 16), p);
                                    }
                                    initializersBegin = (nw::gfx::ParticleInitializer*)((u8*)initializersBegin + 0x18);
                                    initializerDest += 0x18;
                                } while (initializersBegin != initializersEnd);
                                s32 v50 = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)particleSet->mInitializersEnd + -(s32)particleSet->mInitializersBegin)) >> 32);
                                oldInitializerNum = (v50 >> 2) - (v50 >> 0x1F);
                            }
                            nw::gfx::ParticleInitializer* initializersBegin2 = particleSet->mInitializersBegin;
                            if (initializersBegin2) {
                                nw::os::IAllocator* initializerAllocator2 = particleSet->mInitializerAllocator;
                                vcall<void>(initializerAllocator2, 0xC, (s32)initializersBegin2);
                            }
                            particleSet->mInitializersBegin = (nw::gfx::ParticleInitializer*)newInitializers;
                            particleSet->mInitializersEnd = (nw::gfx::ParticleInitializer*)(newInitializers + oldInitializerNum * 0x18);
                            isInitializerAddable = 1;
                            particleSet->mInitializerCapacity = particleSet->mInitializerCapacity & (s32)0xC0000000 | newInitializerCapacity;
                        }
                        if (isInitializerAddable == 0) goto L161;
                    }
                    newInitializer = particleSet->mInitializersEnd;
                    if (newInitializer) {
                        newInitializer->mTargetBuffers[1] = particleSet;
                        newInitializer->mTargetBuffers[0] = particleSet;
                        newInitializer->mResourceType = v70;
                        field<s32>(newInitializer, 0x8) = v74;
                        newInitializer->mResource = usedInitializer;
                        field<s32>(newInitializer, 0x0) = ownerFlag;
                    }
                    particleSet->mInitializersEnd = (nw::gfx::ParticleInitializer*)((u8*)particleSet->mInitializersEnd + 0x18);
                L161:;
                    initializerEntriesEnd = field<s32>(work, 0x24);
                    isInitializersEnd = initializerEntriesEnd != field<s32>(work, 0x28) ? 0 : 1;
                } while ((isInitializersEnd ^ 1) != 0);
            }
            s32 v54 = field<s32>(work, 0x10);
            field<s32>(work, 0x0) = 0;
            s32 updaterBuffer = v54 + 3 & ~3;
            field<s32>(work, 0x4) = updaterBuffer;
            field<s32>(work, 0x8) = updaterBuffer;
            field<s32>(work, 0xC) = (field<s32>(work, 0x14) | field<s32>(work, 0xC) & (s32)0xC0000000) & 0x3FFFFFFF;
            if ((u32)(s32)&particleSet->mUpdaterAllocator != (u32)(s32)work) {
                s32 v56 = field<s32>(work, 0x4);
                s32 v57 = field<s32>(work, 0x8);
                field<s32>(work, 0x4) = (s32)particleSet->mUpdatersBegin;
                s32 v58 = field<s32>(work, 0xC);
                field<s32>(work, 0x8) = (s32)particleSet->mUpdatersEnd;
                field<s32>(work, 0xC) = particleSet->mUpdaterCapacity;
                field<s32>(work, 0x0) = (s32)particleSet->mUpdaterAllocator;
                particleSet->mUpdaterAllocator = NULL;
                particleSet->mUpdatersBegin = (nw::gfx::ParticleUpdater*)v56;
                particleSet->mUpdatersEnd = (nw::gfx::ParticleUpdater*)v57;
                particleSet->mUpdaterCapacity = v58;
            }
            s32 v59 = field<s32>(work, 0x4);
            s32 j = 1;
            s32 v60 = field<s32>(work, 0x8) - v59;
            s32 v61 = (s32)((join(0, v60) + (s64)(s32)(s32)0x92492493 * v60) >> 32);
            if ((v61 >> 4) - (v61 >> 0x1F) + 1 > 1) {
                do {
                    v62 = (s32)((join(0, v60) + (s64)(s32)(s32)0x92492493 * v60) >> 32);
                    j++;
                } while ((v62 >> 4) - (v62 >> 0x1F) + 1 > j);
            }
            s32 v63 = field<s32>(work, 0x0);
            field<s32>(work, 0x8) = v59;
            if (v63 != 0) {
                s32 v64 = field<s32>(work, 0x4);
                if (v64 != 0) {
                    s32 v65 = field<s32>(work, 0x0);
                    vcall<void>(v65, 0xC, v64);
                }
            }
            s32 v68 = field<s32>(work, 0x18);
            s32 v69 = field<s32>(v68, 0x40);
            s32 updaterEntry = v69 != 0 ? v69 + v68 + 64 : v69;
            s32 updaterEntriesEnd = updaterEntry + (field<s32>(v68, 0x3C) << 2);
            field<s32>(work, 0x20) = updaterEntriesEnd;
            s32 v73 = updaterEntry != updaterEntriesEnd ? 0 : 1;
            if ((v73 ^ 1) != 0) {
                do {
                    s32 currentUpdaterEntry = updaterEntry;
                    updaterEntry += 4;
                    field<s32>(work, 0x1C) = updaterEntry;
                    s32 updaterOffset = field<s32>(currentUpdaterEntry, 0x0);
                    s32 resUpdater = updaterOffset == 0 ? 0 : currentUpdaterEntry + updaterOffset;
                    dynamicUpdater = (nw::gfx::ResParticleUpdater*)resUpdater;
                    s32 isUpdaterDynamic = field<u8>(resUpdater, 0x4);
                    if (isUpdaterDynamic != 0) isUpdaterDynamic = 1;
                    if (isUpdaterDynamic == 0) {
                        field<u8>(isUpdaterOwned, 0x0) = isUpdaterDynamic;
                        usedUpdater = (nw::gfx::ResParticleUpdater*)resUpdater;
                    } else {
                        field<u8>(isUpdaterOwned, 0x0) = 1;
                        nw::gfx::ResParticleUpdater* clonedUpdater = nw::gfx::cloneParticleUpdater(&dynamicUpdater, allocator);
                        if (!clonedUpdater) isSuccess = 0;
                        usedUpdater = clonedUpdater;
                    }
                    s32 dynamicUpdater2 = (s32)dynamicUpdater;
                    s32 hasCurveTable = 0;
                    s32 updaterTypeInfo = field<s32>(dynamicUpdater2, 0x0);
                    s32 v82 = updaterTypeInfo + (s32)(s32)0xFF800000;
                    s32 v83 = 2;
                    if (v82 != v83) {
                        v82 = updaterTypeInfo + (s32)(s32)0xFF800000;
                        v83 = 1;
                        if (v82 != v83) {
                            v82 = updaterTypeInfo + (s32)(s32)0xFF800000;
                            v83 = 4;
                        }
                    }
                    if (v82 == v83) {
                        s32 v84 = field<s32>(dynamicUpdater2, 0xC);
                        s32 curve = v84 == 0 ? 0 : dynamicUpdater2 + v84 + 0xC;
                        s32 v86 = curve == 0 ? curve : 1;
                        if (v86 != 0) {
                            s32 v87 = field<s32>(curve, 0x20);
                            s32 curveTable = v87 == 0 ? 0 : curve + v87 + 32;
                            if (curveTable != 0) hasCurveTable = 1;
                        }
                    }
                    if (updaterTypeInfo == 0x80000 && (u8)field<s32>(dynamicUpdater2, 0x10) == 1) particleSet->unk8C = 1;
                    u32 updaterCapacity = particleSet->mUpdaterCapacity;
                    s32 v89 = (s32)((u8*)particleSet->mUpdatersEnd + -(s32)particleSet->mUpdatersBegin);
                    s32 v90 = (s32)((join(0, v89) + (s64)(s32)(s32)0x92492493 * v89) >> 32);
                    if ((s32)(updaterCapacity & 0x3FFFFFFF) <= (v90 >> 4) - (v90 >> 0x1F)) {
                        s32 newUpdaterCapacity = (s32)(updaterCapacity & 0x3FFFFFFF) != 0 ? (s32)((updaterCapacity & 0x3FFFFFFF) << 1) : 1;
                        if ((s32)(updaterCapacity & 0x3FFFFFFF) >= newUpdaterCapacity) {
                            isUpdaterAddable = 1;
                        } else if (particleSet->mUpdaterAllocator && (s32)(updaterCapacity >> 0x1E) == 1) {
                            nw::os::IAllocator* updaterAllocator = particleSet->mUpdaterAllocator;
                            s32 newUpdaters = vcall<s32>(updaterAllocator, 0x8, newUpdaterCapacity * 7 << 2, 32);
                            nw::gfx::ParticleUpdater* updatersEnd = particleSet->mUpdatersEnd;
                            nw::gfx::ParticleUpdater* updatersBegin = particleSet->mUpdatersBegin;
                            s32 oldUpdaterNum = 0;
                            if (updatersBegin != updatersEnd) {
                                s32 updaterDest = newUpdaters;
                                do {
                                    if (updaterDest != 0) {
                                        void** p2 = &updatersBegin->mTargetBuffers[0];
                                        copy<4>((void*)updaterDest, updatersBegin);
                                        updatersBegin = (nw::gfx::ParticleUpdater*)&p2[-4];
                                        copy<3>((void*)(updaterDest + 16), p2);
                                    }
                                    updatersBegin = (nw::gfx::ParticleUpdater*)((u8*)updatersBegin + 0x1C);
                                    updaterDest += 0x1C;
                                } while (updatersBegin != updatersEnd);
                                s32 v97 = (s32)((u8*)particleSet->mUpdatersEnd + -(s32)particleSet->mUpdatersBegin);
                                s32 v98 = (s32)((join(0, v97) + (s64)(s32)(s32)0x92492493 * v97) >> 32);
                                oldUpdaterNum = (v98 >> 4) - (v98 >> 0x1F);
                            }
                            nw::gfx::ParticleUpdater* updatersBegin2 = particleSet->mUpdatersBegin;
                            if (updatersBegin2) {
                                nw::os::IAllocator* updaterAllocator2 = particleSet->mUpdaterAllocator;
                                vcall<void>(updaterAllocator2, 0xC, (s32)updatersBegin2);
                            }
                            particleSet->mUpdatersBegin = (nw::gfx::ParticleUpdater*)newUpdaters;
                            particleSet->mUpdatersEnd = (nw::gfx::ParticleUpdater*)(newUpdaters + (oldUpdaterNum * 7 << 2));
                            particleSet->mUpdaterCapacity = particleSet->mUpdaterCapacity & (s32)0xC0000000 | newUpdaterCapacity;
                            isUpdaterAddable = 1;
                        } else {
                            isUpdaterAddable = 0;
                        }
                        if (isUpdaterAddable == 0) goto L248;
                    }
                    newUpdater = particleSet->mUpdatersEnd;
                    if (newUpdater) {
                        field<s32>(newUpdater, 0x0) = field<s32>(isUpdaterOwned, 0x0);
                        newUpdater->mResource = usedUpdater;
                        newUpdater->unk8 = 0;
                        newUpdater->mResourceType = updaterTypeInfo;
                        newUpdater->mTargetBuffers[0] = (void*)v74;
                        newUpdater->mTargetBuffers[1] = (void*)v70;
                        field<s32>(newUpdater, 0x18) = hasCurveTable;
                    }
                    particleSet->mUpdatersEnd = (nw::gfx::ParticleUpdater*)((u8*)particleSet->mUpdatersEnd + 0x1C);
                L248:;
                    isUpdatersEnd = field<s32>(work, 0x1C) != field<s32>(work, 0x20) ? 0 : 1;
                } while ((isUpdatersEnd ^ 1) != 0);
            }
            if (isSuccess != 0) {
                s32 v102 = field<s32>(work, 0x18);
                nw::gfx::ResParticleCollection* resParticleCollection = (nw::gfx::ResParticleCollection*)field<s32>(v102, 0x30);
                if (resParticleCollection) resParticleCollection = (nw::gfx::ResParticleCollection*)((u8*)resParticleCollection + v102 + 0x30);
                nw::gfx::ParticleCollection* particleCollection = nw::gfx::ParticleCollection::create(particleSet, resParticleCollection, allocator, deviceAllocator, shape);
                if (particleCollection) {
                    shape->setupCommands(particleSet);
                    nw::gfx::ParticleInitializer* initializerIter = particleSet->mInitializersBegin;
                    nw::gfx::ParticleInitializer* initializerIterEnd = particleSet->mInitializersEnd;
                    while (initializerIter != initializerIterEnd) {
                        nw::gfx::ParticleInitializer* particleInitializer = initializerIter;
                        initializerIter = (nw::gfx::ParticleInitializer*)((u8*)initializerIter + 0x18);
                        s32 targetUsage = particleInitializer->mResource->mTargetUsage;
                        if (targetUsage < 0) {
                            particleInitializer->mTargetBuffers[0] = NULL;
                            particleInitializer->mTargetBuffers[1] = NULL;
                        } else {
                            void* targetBuffer = (void*)particleCollection->mIsPerParticle[targetUsage];
                            if (!particleCollection->mIsBufferSwapped) {
                                if (targetBuffer) targetBuffer = particleCollection->mStreamBuffers[targetUsage * 2];
                                particleInitializer->mTargetBuffers[0] = targetBuffer;
                                s32 bufferIndex = 1;
                                if (!particleCollection->mIsPerParticle[targetUsage]) {
                                    streamBuffers = NULL;
                                } else {
                                    if (particleCollection->mIsBufferSwapped) bufferIndex = 0;
                                    streamBuffers = particleCollection->mStreamBuffers[targetUsage * 2 + bufferIndex];
                                }
                                particleInitializer->mTargetBuffers[1] = streamBuffers;
                            } else {
                                if (targetBuffer) targetBuffer = particleCollection->mStreamBuffers[targetUsage * 2 + 1];
                                particleInitializer->mTargetBuffers[1] = targetBuffer;
                                s32 bufferIndex2 = 1;
                                if (!particleCollection->mIsPerParticle[targetUsage]) {
                                    streamBuffers2 = NULL;
                                } else {
                                    if (particleCollection->mIsBufferSwapped) bufferIndex2 = 0;
                                    streamBuffers2 = particleCollection->mStreamBuffers[targetUsage * 2 + bufferIndex2];
                                }
                                particleInitializer->mTargetBuffers[0] = streamBuffers2;
                            }
                        }
                    }
                    nw::gfx::ParticleUpdater* updaterIter = particleSet->mUpdatersBegin;
                    nw::gfx::ParticleUpdater* updaterIterEnd = particleSet->mUpdatersEnd;
                    while (updaterIter != updaterIterEnd) {
                        nw::gfx::ParticleUpdater* particleUpdater = updaterIter;
                        updaterIter = (nw::gfx::ParticleUpdater*)((u8*)updaterIter + 0x1C);
                        s32 targetUsage2 = particleUpdater->mResource->mTargetUsage;
                        if (targetUsage2 < 0) {
                            particleUpdater->mTargetBuffers[0] = NULL;
                            particleUpdater->mTargetBuffers[1] = NULL;
                        } else {
                            void* targetBuffer2 = (void*)particleCollection->mIsPerParticle[targetUsage2];
                            if (!particleCollection->mIsBufferSwapped) {
                                if (targetBuffer2) targetBuffer2 = particleCollection->mStreamBuffers[targetUsage2 * 2];
                                particleUpdater->mTargetBuffers[0] = targetBuffer2;
                                s32 bufferIndex3 = 1;
                                if (!particleCollection->mIsPerParticle[targetUsage2]) {
                                    streamBuffers3 = NULL;
                                } else {
                                    if (particleCollection->mIsBufferSwapped) bufferIndex3 = 0;
                                    streamBuffers3 = particleCollection->mStreamBuffers[targetUsage2 * 2 + bufferIndex3];
                                }
                                particleUpdater->mTargetBuffers[1] = streamBuffers3;
                            } else {
                                if (targetBuffer2) targetBuffer2 = particleCollection->mStreamBuffers[targetUsage2 * 2 + 1];
                                particleUpdater->mTargetBuffers[1] = targetBuffer2;
                                s32 bufferIndex4 = 1;
                                if (!particleCollection->mIsPerParticle[targetUsage2]) {
                                    streamBuffers4 = NULL;
                                } else {
                                    if (particleCollection->mIsBufferSwapped) bufferIndex4 = 0;
                                    streamBuffers4 = particleCollection->mStreamBuffers[targetUsage2 * 2 + bufferIndex4];
                                }
                                particleUpdater->mTargetBuffers[0] = streamBuffers4;
                            }
                        }
                    }
                    return particleSet;
                }
                if (!particleSet) return NULL;
            } else if (!particleSet) {
                return NULL;
            }
        } else if (!particleSet) {
            return NULL;
        }
        vcall<void>(particleSet, 0x0);
        nw::os::IAllocator* allocator2 = particleSet->mAllocator;
        vcall<void>(allocator2, 0xC, (s32)particleSet);
    }
    return NULL;
}

// Copies the resource with all its curves, so that the set can change it.
nw::gfx::ResParticleUpdater* nw::gfx::cloneParticleUpdater(nw::gfx::ResParticleUpdater** resource, nw::os::IAllocator* allocator)
{
    s32 resourceSize = 0;
    nw::gfx::ResParticleUpdater* resource2 = *resource;
    s32 nameSize = resourceSize;
    s32 firstValueSize = resourceSize;
    s32 typeInfo = resource2->mTypeInfo;
    s32 secondValueSize = resourceSize;
    s32 zero_ = resourceSize;
    if (typeInfo != 0x800001) {
        if (typeInfo > 0x800001) {
            if (typeInfo + (s32)(s32)0xFF7FFFFF == 0x37FFFFF) {
                resourceSize = 32;
                nw::gfx::ResParticleUpdater* resParticleUpdater = resource2 && (resource2->mTypeInfo & 0x4000000) != 0 ? resource2 : (nw::gfx::ResParticleUpdater*)zero_;
                s32 nameOffset = resParticleUpdater->mNameOffset;
                nameSize = (s32)strlen(nameOffset == 0 ? (const char*)zero_ : (const char*)((u8*)resParticleUpdater + nameOffset + 0x10)) + 1;
                s32 firstValueOffset = resParticleUpdater->unk14;
                s32 firstValue = (s32)(firstValueOffset == 0 ? (u8*)(void*)zero_ : (u8*)resParticleUpdater + firstValueOffset + 0x14);
                s32 secondValueOffset = resParticleUpdater->unk18;
                s32 secondValue = (s32)(secondValueOffset == 0 ? (u8*)(void*)zero_ : (u8*)resParticleUpdater + secondValueOffset + 0x18);
                if (firstValue != 0) {
                    s32 firstValueType = field<s32>(firstValue, 0x0);
                    if (firstValueType == 0x8000000) {
                        firstValueSize = 0x18;
                    } else {
                        if (firstValueType > 0x8000000) {
                            if (firstValueType != 0x10000000) {
                                if (firstValueType == 0x20000000) {
                                    firstValueSize = 0x24;
                                    goto L77;
                                }
                                if (firstValueType != 0x40000000) goto L77;
                                goto L76;
                            }
                        } else {
                            if (firstValueType == (s32)(s32)0x80000000) {
                                firstValueSize = 0x1C;
                                goto L77;
                            }
                            if (firstValueType != 0) {
                                if (firstValueType != 0x4000000) goto L77;
                                goto L76;
                            }
                        }
                        firstValueSize = 8;
                        goto L77;
                    L76:;
                        firstValueSize = 0x28;
                    }
                }
            L77:;
                if (secondValue == 0) goto L86;
                s32 secondValueType = field<s32>(secondValue, 0x0);
                if (secondValueType != (s32)(s32)0x80000000) {
                    if (secondValueType == 0x20000000) {
                        secondValueSize = 16;
                        goto L86;
                    }
                    if (secondValueType != 0x40000000) goto L86;
                }
                secondValueSize = 4;
                goto L86;
            }
            if (typeInfo + (s32)(s32)0xFF7FFFFF <= 0x37FFFFF) {
                if (typeInfo + (s32)(s32)0xFF7FFFFF == 1 || typeInfo + (s32)(s32)0xFF7FFFFF == 3) goto L85;
                if (typeInfo + (s32)(s32)0xFF000000 == 0) {
                    resourceSize = 0x18;
                    goto L86;
                }
                if (typeInfo + (s32)(s32)0xFF000000 != 0x1000000) goto L86;
                goto L39;
            }
            if (typeInfo + (s32)(s32)0xFC000000 == 0x4000000 || typeInfo + (s32)(s32)0xFC000000 == 0xC000000 || typeInfo + (s32)(s32)0xFC000000 == 0x1C000000) {
                resourceSize = 32;
                goto L86;
            }
            if (typeInfo + (s32)(s32)0xFC000000 != 0x3C000000) goto L86;
        } else {
            if (typeInfo == 0x100000) {
                resourceSize = 0x54;
                goto L86;
            }
            if (typeInfo > 0x100000) {
                if (typeInfo == 0x200000) {
                    resourceSize = 0x2C;
                    goto L86;
                }
                if (typeInfo == (s32)data_00400000 || typeInfo - (s32)data_00400000 == 1) goto L39;
                if (typeInfo + (s32)(s32)0xFF800000 != 0) goto L86;
                goto L85;
            }
            if (typeInfo == (s32)(s32)0x80000000) goto L39;
            if (typeInfo != 0) {
                if (typeInfo == 0x40000) goto L85;
                if (typeInfo != 0x80000) goto L86;
                goto L39;
            }
        }
        resourceSize = 16;
        goto L86;
    L39:;
        resourceSize = 0x14;
        goto L86;
    }
L85:;
    resourceSize = 0x1C;
L86:;
    s32 curveValueSize = 0;
    s32 curveSize = 0;
    s32 curveByteNum = 0;
    s32 curveTableSize = 0;
    nw::gfx::ResParticleUpdater* resource3 = *resource;
    s32 curveOffset = resource3->mCurveOffset;
    s32 curve = (s32)(curveOffset == 0 ? (u8*)(void*)zero_ : (u8*)resource3 + curveOffset + 0xC);
    if (curve != 0) {
        s32 curveEntryNum = field<s32>(curve, 0x14);
        curveByteNum = curveEntryNum;
        s32 curveTableNum = field<s32>(curve, 0x1C);
        curveTableSize = curveTableNum << 2;
        s32 curveValueOffset = field<s32>(curve, 0x4);
        s32 curveValue = curveValueOffset == 0 ? zero_ : curve + curveValueOffset + 4;
        if (curveValue != 0) {
            s32 curveValueType = field<s32>(curveValue, 0x0);
            if (curveValueType == (s32)(s32)0x80000000 || curveValueType == 0 || curveValueType == 0x20000000) {
                curveValueSize = 8;
            } else if (curveValueType == 0x40000000) {
                curveValueSize = 16;
            }
        }
        curveSize = (curveEntryNum << 2) + (curveTableNum << 2) + 0x24;
    }
    s32 alignedResourceSize = resourceSize + 3 & ~3;
    s32 paddedCurveSize = curveSize + 3 & ~3;
    s32 paddedCurveByteNum = curveByteNum + 3 & ~3;
    s32 alignedCurveTableSize = curveTableSize + 3 & ~3;
    s32 alignedCurveValueSize = curveValueSize + 3 & ~3;
    s32 alignedNameSize = nameSize + 3 & ~3;
    s32 alignedFirstValueSize = firstValueSize + 3 & ~3;
    void* p = (void*)vcall<s32>(allocator, 0x8, (secondValueSize + 3 & ~3) + (alignedFirstValueSize + (paddedCurveSize + alignedResourceSize + paddedCurveByteNum + alignedCurveTableSize + alignedCurveValueSize + alignedNameSize)), 4);
    void* newResource = p;
    if (p) {
        void* p3 = p;
        memcpy(p, *resource, resourceSize);
        void* dest = (u8*)p + alignedResourceSize;
        if (curveSize != 0) {
            nw::gfx::ResParticleUpdater* resource4 = *resource;
            void* newCurve = dest;
            s32 sourceCurveOffset = resource4->mCurveOffset;
            void* sourceCurve = sourceCurveOffset == 0 ? (void*)zero_ : (u8*)resource4 + sourceCurveOffset + 0xC;
            memcpy(dest, sourceCurve, curveSize);
            if (dest) {
                field<s32>(p3, 0xC) = (s32)((u8*)dest + -(s32)p3 - 0xC);
            } else {
                field<s32>(p3, 0xC) = zero_;
            }
            dest = (u8*)dest + paddedCurveSize;
            if (curveByteNum > 0) {
                s32 curveBytesOffset = field<s32>(sourceCurve, 0x18);
                memcpy(dest, curveBytesOffset != 0 ? (u8*)sourceCurve + curveBytesOffset + 0x18 : (void*)zero_, curveByteNum);
                if (dest) {
                    field<s32>(newCurve, 0x18) = (s32)((u8*)dest + -(s32)newCurve - 0x18);
                } else {
                    field<s32>(newCurve, 0x18) = zero_;
                }
                dest = (u8*)dest + paddedCurveByteNum;
            }
            if (curveTableSize > 0) {
                s32 curveTableOffset = field<s32>(sourceCurve, 0x20);
                memcpy(dest, curveTableOffset != 0 ? (u8*)sourceCurve + curveTableOffset + 0x20 : (void*)zero_, curveTableSize);
                if (dest) {
                    field<s32>(newCurve, 0x20) = (s32)((u8*)dest + -(s32)newCurve - 0x20);
                } else {
                    field<s32>(newCurve, 0x20) = zero_;
                }
                dest = (u8*)dest + alignedCurveTableSize;
            }
            if (curveValueSize != 0) {
                s32 sourceCurveValueOffset = field<s32>(sourceCurve, 0x4);
                memcpy(dest, sourceCurveValueOffset != 0 ? (u8*)sourceCurve + sourceCurveValueOffset + 0x4 : (void*)zero_, curveValueSize);
                if (dest) {
                    field<s32>(newCurve, 0x4) = (s32)((u8*)dest + -(s32)newCurve - 0x4);
                } else {
                    field<s32>(newCurve, 0x4) = zero_;
                }
                dest = (u8*)dest + alignedCurveValueSize;
            }
        }
        nw::gfx::ResParticleUpdater* resource5 = *resource;
        if (resource5->mTypeInfo == 0x4000000) {
            if (!resource5) resource5 = (nw::gfx::ResParticleUpdater*)zero_;
            nw::gfx::ResParticleUpdater* resParticleUpdater2 = resource5;
            if (nameSize > 0) {
                s32 nameOffset2 = resource5->mNameOffset;
                memcpy(dest, nameOffset2 != 0 ? (u8*)resource5 + nameOffset2 + 0x10 : (void*)zero_, nameSize);
                if (dest) {
                    field<s32>(newResource, 0x10) = (s32)((u8*)dest + -(s32)newResource - 0x10);
                } else {
                    field<s32>(newResource, 0x10) = zero_;
                }
                dest = (u8*)dest + alignedNameSize;
            }
            if (firstValueSize > 0) {
                s32 sourceFirstValueOffset = resParticleUpdater2->unk14;
                memcpy(dest, sourceFirstValueOffset != 0 ? (u8*)resParticleUpdater2 + sourceFirstValueOffset + 0x14 : (void*)zero_, firstValueSize);
                if (dest) {
                    field<s32>(newResource, 0x14) = (s32)((u8*)dest + -(s32)newResource - 0x14);
                } else {
                    field<s32>(newResource, 0x14) = zero_;
                }
                dest = (u8*)dest + alignedFirstValueSize;
            }
            if (secondValueSize > 0) {
                s32 sourceSecondValueOffset = resParticleUpdater2->unk18;
                memcpy(dest, sourceSecondValueOffset != 0 ? (u8*)resParticleUpdater2 + sourceSecondValueOffset + 0x18 : (void*)zero_, secondValueSize);
                if (dest) {
                    field<s32>(newResource, 0x18) = (s32)((u8*)dest + -(s32)newResource - 0x18);
                } else {
                    field<s32>(newResource, 0x18) = zero_;
                }
            }
        }
        p = newResource;
    }
    return (nw::gfx::ResParticleUpdater*)p;
}

// Copies the resource, so that the set can change it.
nw::gfx::ResParticleInitializer* nw::gfx::cloneParticleInitializer(nw::gfx::ResParticleInitializer** resource, nw::os::IAllocator* allocator)
{
    s32 resourceSize = 0;
    s32 typeInfo = (*resource)->mTypeInfo;
    if (typeInfo != 0x1000000) {
        if (typeInfo <= 0x1000000) {
            if (typeInfo == 0x100000) {
                resourceSize = 0x24;
                goto L34;
            }
            if (typeInfo > 0x100000) {
                if (typeInfo != 0x200000) {
                    if (typeInfo == (s32)data_00400000) goto L33;
                    if (typeInfo != 0x800000) goto L34;
                    goto L31;
                }
            } else if (typeInfo != (s32)(s32)0x80000000) {
                if (typeInfo == 0) {
                    resourceSize = 0xC;
                    goto L34;
                }
                if (typeInfo != 0x80000) goto L34;
                goto L31;
            }
            resourceSize = 0x1C;
            goto L34;
        }
        if (typeInfo != 0x10000000) {
            if (typeInfo > 0x10000000) {
                if (typeInfo != 0x20000000) {
                    if (typeInfo != 0x40000000) goto L34;
                    resourceSize = 32;
                    goto L34;
                }
            } else {
                if (typeInfo == 0x2000000) goto L33;
                if (typeInfo == 0x4000000) {
                    resourceSize = 0x18;
                    goto L34;
                }
                if (typeInfo != 0x8000000) goto L34;
            }
        }
    L31:;
        resourceSize = 16;
        goto L34;
    }
L33:;
    resourceSize = 0x14;
L34:;
    void* result = (void*)vcall<s32>(allocator, 0x8, resourceSize + 3 & ~3, 4);
    void* newResource = result;
    if (newResource) {
        memcpy(newResource, *resource, resourceSize);
        result = newResource;
    }
    return (nw::gfx::ResParticleInitializer*)result;
}

void nw::gfx::addParticleUpdaterMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleUpdater** resource)
{
    s32 resourceSize = 0;
    nw::gfx::ResParticleUpdater* resource2 = *resource;
    s32 nameSize = resourceSize;
    s32 typeInfo = resource2->mTypeInfo;
    s32 firstValueSize = resourceSize;
    s32 secondValueSize = resourceSize;
    s32 curveValue = resourceSize;
    if (typeInfo != 0x800001) {
        if (typeInfo > 0x800001) {
            if (typeInfo + (s32)(s32)0xFF7FFFFF == 0x37FFFFF) {
                resourceSize = 32;
                nw::gfx::ResParticleUpdater* resParticleUpdater = resource2 && (resource2->mTypeInfo & 0x4000000) != 0 ? resource2 : (nw::gfx::ResParticleUpdater*)curveValue;
                s32 nameOffset = resParticleUpdater->mNameOffset;
                nameSize = (s32)strlen(nameOffset == 0 ? (const char*)curveValue : (const char*)((u8*)resParticleUpdater + nameOffset + 0x10)) + 1;
                s32 firstValueOffset = resParticleUpdater->unk14;
                s32 firstValue = (s32)(firstValueOffset == 0 ? (u8*)(void*)curveValue : (u8*)resParticleUpdater + firstValueOffset + 0x14);
                s32 secondValueOffset = resParticleUpdater->unk18;
                s32 secondValue = (s32)(secondValueOffset == 0 ? (u8*)(void*)curveValue : (u8*)resParticleUpdater + secondValueOffset + 0x18);
                if (firstValue != 0) {
                    s32 firstValueType = field<s32>(firstValue, 0x0);
                    if (firstValueType == 0x8000000) {
                        firstValueSize = 0x18;
                    } else {
                        if (firstValueType > 0x8000000) {
                            if (firstValueType != 0x10000000) {
                                if (firstValueType == 0x20000000) {
                                    firstValueSize = 0x24;
                                    goto L77;
                                }
                                if (firstValueType != 0x40000000) goto L77;
                                goto L76;
                            }
                        } else {
                            if (firstValueType == (s32)(s32)0x80000000) {
                                firstValueSize = 0x1C;
                                goto L77;
                            }
                            if (firstValueType != 0) {
                                if (firstValueType != 0x4000000) goto L77;
                                goto L76;
                            }
                        }
                        firstValueSize = 8;
                        goto L77;
                    L76:;
                        firstValueSize = 0x28;
                    }
                }
            L77:;
                if (secondValue == 0) goto L86;
                s32 secondValueType = field<s32>(secondValue, 0x0);
                if (secondValueType != (s32)(s32)0x80000000) {
                    if (secondValueType == 0x20000000) {
                        secondValueSize = 16;
                        goto L86;
                    }
                    if (secondValueType != 0x40000000) goto L86;
                }
                secondValueSize = 4;
                goto L86;
            }
            if (typeInfo + (s32)(s32)0xFF7FFFFF <= 0x37FFFFF) {
                if (typeInfo + (s32)(s32)0xFF7FFFFF == 1 || typeInfo + (s32)(s32)0xFF7FFFFF == 3) goto L85;
                if (typeInfo + (s32)(s32)0xFF000000 == 0) {
                    resourceSize = 0x18;
                    goto L86;
                }
                if (typeInfo + (s32)(s32)0xFF000000 != 0x1000000) goto L86;
                goto L39;
            }
            if (typeInfo + (s32)(s32)0xFC000000 == 0x4000000 || typeInfo + (s32)(s32)0xFC000000 == 0xC000000 || typeInfo + (s32)(s32)0xFC000000 == 0x1C000000) {
                resourceSize = 32;
                goto L86;
            }
            if (typeInfo + (s32)(s32)0xFC000000 != 0x3C000000) goto L86;
        } else {
            if (typeInfo == 0x100000) {
                resourceSize = 0x54;
                goto L86;
            }
            if (typeInfo > 0x100000) {
                if (typeInfo == 0x200000) {
                    resourceSize = 0x2C;
                    goto L86;
                }
                if (typeInfo == (s32)data_00400000 || typeInfo - (s32)data_00400000 == 1) goto L39;
                if (typeInfo + (s32)(s32)0xFF800000 != 0) goto L86;
                goto L85;
            }
            if (typeInfo == (s32)(s32)0x80000000) goto L39;
            if (typeInfo != 0) {
                if (typeInfo == 0x40000) goto L85;
                if (typeInfo != 0x80000) goto L86;
                goto L39;
            }
        }
        resourceSize = 16;
        goto L86;
    L39:;
        resourceSize = 0x14;
        goto L86;
    }
L85:;
    resourceSize = 0x1C;
L86:;
    nw::gfx::ResParticleUpdater* resource3 = *resource;
    s32 curveSize = 0;
    s32 curveByteNum = curveSize;
    s32 curveTableSize = curveSize;
    s32 curveOffset = resource3->mCurveOffset;
    s32 curveValueSize = curveSize;
    s32 curve = (s32)(curveOffset == 0 ? (u8*)(void*)curveValue : (u8*)resource3 + curveOffset + 0xC);
    if (curve != 0) {
        s32 curveTableNum = field<s32>(curve, 0x1C);
        s32 curveValueOffset = field<s32>(curve, 0x4);
        curveByteNum = field<s32>(curve, 0x14);
        if (curveValueOffset != 0) curveValue = curveValueOffset + curve + 4;
        curveTableSize = curveTableNum << 2;
        if (curveValue != 0) {
            s32 curveValueType = field<s32>(curveValue, 0x0);
            if (curveValueType == (s32)(s32)0x80000000 || curveValueType == 0 || curveValueType == 0x20000000) {
                curveValueSize = 8;
            } else if (curveValueType == 0x40000000) {
                curveValueSize = 16;
            }
        }
        curveSize = (curveByteNum << 2) + (curveTableNum << 2) + 0x24;
    }
    s32 alignment = calculator->mAlignment;
    calculator->mAlignment = 4;
    s32 maxAlignment = calculator->mMaxAlignment;
    if ((u32)maxAlignment < 4) maxAlignment = 4;
    calculator->mMaxAlignment = maxAlignment;
    calculator->mSize = ((s32)calculator->mSize + 3 & ~3) + resourceSize;
    calculator->mAlignment = alignment;
    s32 maxAlignment2 = calculator->mMaxAlignment;
    if ((u32)maxAlignment2 < (u32)alignment) maxAlignment2 = alignment;
    calculator->mMaxAlignment = maxAlignment2;
    s32 v21 = alignment;
    calculator->mAlignment = 4;
    s32 maxAlignment3 = calculator->mMaxAlignment;
    if ((u32)maxAlignment3 < 4) maxAlignment3 = 4;
    calculator->mMaxAlignment = maxAlignment3;
    u32 size = calculator->mSize;
    calculator->mAlignment = v21;
    calculator->mSize = ((s32)size + 3 & ~3) + curveSize;
    s32 maxAlignment4 = calculator->mMaxAlignment;
    if ((u32)maxAlignment4 >= (u32)v21) v21 = maxAlignment4;
    calculator->mMaxAlignment = v21;
    s32 alignment2 = calculator->mAlignment;
    calculator->mAlignment = 4;
    s32 maxAlignment5 = calculator->mMaxAlignment;
    if ((u32)maxAlignment5 < 4) maxAlignment5 = 4;
    calculator->mMaxAlignment = maxAlignment5;
    u32 size2 = calculator->mSize;
    calculator->mAlignment = alignment2;
    calculator->mSize = ((s32)size2 + 3 & ~3) + curveByteNum;
    s32 maxAlignment6 = calculator->mMaxAlignment;
    if ((u32)maxAlignment6 >= (u32)alignment2) alignment2 = maxAlignment6;
    calculator->mMaxAlignment = alignment2;
    s32 alignment3 = calculator->mAlignment;
    calculator->mAlignment = 4;
    s32 maxAlignment7 = calculator->mMaxAlignment;
    if ((u32)maxAlignment7 < 4) maxAlignment7 = 4;
    calculator->mMaxAlignment = maxAlignment7;
    u32 size3 = calculator->mSize;
    calculator->mAlignment = alignment3;
    calculator->mSize = ((s32)size3 + 3 & ~3) + curveTableSize;
    s32 maxAlignment8 = calculator->mMaxAlignment;
    if ((u32)maxAlignment8 >= (u32)alignment3) alignment3 = maxAlignment8;
    calculator->mMaxAlignment = alignment3;
    s32 alignment4 = calculator->mAlignment;
    calculator->mAlignment = 4;
    s32 maxAlignment9 = calculator->mMaxAlignment;
    if ((u32)maxAlignment9 < 4) maxAlignment9 = 4;
    calculator->mMaxAlignment = maxAlignment9;
    calculator->mSize = curveValueSize + ((s32)calculator->mSize + 3 & ~3);
    calculator->mAlignment = alignment4;
    s32 maxAlignment10 = calculator->mMaxAlignment;
    if ((u32)maxAlignment10 < (u32)alignment4) maxAlignment10 = alignment4;
    calculator->mMaxAlignment = maxAlignment10;
    s32 v22 = alignment4;
    calculator->mAlignment = 4;
    s32 maxAlignment11 = calculator->mMaxAlignment;
    if ((u32)maxAlignment11 < 4) maxAlignment11 = 4;
    calculator->mMaxAlignment = maxAlignment11;
    u32 size4 = calculator->mSize;
    calculator->mAlignment = v22;
    calculator->mSize = ((s32)size4 + 3 & ~3) + nameSize;
    s32 maxAlignment12 = calculator->mMaxAlignment;
    if ((u32)maxAlignment12 >= (u32)v22) v22 = maxAlignment12;
    calculator->mMaxAlignment = v22;
    s32 alignment5 = calculator->mAlignment;
    calculator->mAlignment = 4;
    s32 maxAlignment13 = calculator->mMaxAlignment;
    if ((u32)maxAlignment13 < 4) maxAlignment13 = 4;
    calculator->mMaxAlignment = maxAlignment13;
    u32 size5 = calculator->mSize;
    calculator->mAlignment = alignment5;
    calculator->mSize = ((s32)size5 + 3 & ~3) + firstValueSize;
    s32 maxAlignment14 = calculator->mMaxAlignment;
    if ((u32)maxAlignment14 >= (u32)alignment5) alignment5 = maxAlignment14;
    calculator->mMaxAlignment = alignment5;
    s32 alignment6 = calculator->mAlignment;
    calculator->mAlignment = 4;
    s32 maxAlignment15 = calculator->mMaxAlignment;
    if ((u32)maxAlignment15 < 4) maxAlignment15 = 4;
    calculator->mMaxAlignment = maxAlignment15;
    u32 size6 = calculator->mSize;
    calculator->mAlignment = alignment6;
    calculator->mSize = ((s32)size6 + 3 & ~3) + secondValueSize;
    s32 maxAlignment16 = calculator->mMaxAlignment;
    if ((u32)maxAlignment16 >= (u32)alignment6) alignment6 = maxAlignment16;
    calculator->mMaxAlignment = alignment6;
}

void nw::gfx::addParticleInitializerMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleInitializer** resource)
{
    s32 resourceSize = 0;
    s32 typeInfo = (*resource)->mTypeInfo;
    if (typeInfo != 0x1000000) {
        if (typeInfo <= 0x1000000) {
            if (typeInfo == 0x100000) {
                resourceSize = 0x24;
                goto L31;
            }
            if (typeInfo > 0x100000) {
                if (typeInfo != 0x200000) {
                    if (typeInfo == (s32)data_00400000) goto L30;
                    if (typeInfo != 0x800000) goto L31;
                    goto L2E;
                }
            } else if (typeInfo != (s32)(s32)0x80000000) {
                if (typeInfo == 0) {
                    resourceSize = 0xC;
                    goto L31;
                }
                if (typeInfo != 0x80000) goto L31;
                goto L2E;
            }
            resourceSize = 0x1C;
            goto L31;
        }
        if (typeInfo != 0x10000000) {
            if (typeInfo > 0x10000000) {
                if (typeInfo != 0x20000000) {
                    if (typeInfo != 0x40000000) goto L31;
                    resourceSize = 32;
                    goto L31;
                }
            } else {
                if (typeInfo == 0x2000000) goto L30;
                if (typeInfo == 0x4000000) {
                    resourceSize = 0x18;
                    goto L31;
                }
                if (typeInfo != 0x8000000) goto L31;
            }
        }
    L2E:;
        resourceSize = 16;
        goto L31;
    }
L30:;
    resourceSize = 0x14;
L31:;
    s32 alignment = calculator->mAlignment;
    calculator->mAlignment = 4;
    s32 maxAlignment = calculator->mMaxAlignment;
    if ((u32)maxAlignment < 4) maxAlignment = 4;
    calculator->mMaxAlignment = maxAlignment;
    u32 size = calculator->mSize;
    calculator->mAlignment = alignment;
    calculator->mSize = resourceSize + ((s32)size + 3 & ~3);
    s32 maxAlignment2 = calculator->mMaxAlignment;
    if ((u32)maxAlignment2 >= (u32)alignment) alignment = maxAlignment2;
    calculator->mMaxAlignment = alignment;
}

s32 nw::gfx::ParticleModel::initialize(nw::os::IAllocator* allocator)
{
    s32 newArray[4];
    nw::gfx::ParticleSet** newSetsEnd;
    nw::gfx::ParticleShape** newShapesEnd;
    nw::gfx::ParticleShape* movedShape;
    nw::gfx::ParticleSet* movedSet;
    s32 result = nw::gfx::Model::initialize(allocator) | 0;
    s32 resultFlags = result;
    if ((result & (s32)0x80000000) >= 0) {
        s32 maxParticleSetNum = mMaxParticleSetNum;
        if (maxParticleSetNum != 0) {
            s32 setMemory = vcall<s32>(allocator, 0x8, maxParticleSetNum << 2, 4);
            if (setMemory == 0) resultFlags |= (s32)0x80000000;
            if ((resultFlags & (s32)0x80000000) >= 0) {
                s32 maxParticleSetNum2 = mMaxParticleSetNum;
                field<s32>(newArray, 0x4) = setMemory;
                field<s32>(newArray, 0x8) = setMemory;
                s32 setArrayCapacity = (field<s32>(newArray, 0xC) & (s32)0xC0000000 | maxParticleSetNum2) & 0x3FFFFFFF;
                field<s32>(newArray, 0x0) = (s32)allocator;
                field<s32>(newArray, 0xC) = setArrayCapacity;
                if ((u32)(s32)&mParticleSetAllocator != (u32)(s32)newArray) {
                    s32 v7 = field<s32>(newArray, 0x4);
                    s32 v8 = field<s32>(newArray, 0x8);
                    s32 v9 = field<s32>(newArray, 0xC);
                    field<s32>(newArray, 0x4) = (s32)mParticleSetsBegin;
                    field<s32>(newArray, 0x8) = (s32)mParticleSetsEnd;
                    field<s32>(newArray, 0xC) = mParticleSetCapacity;
                    field<s32>(newArray, 0x0) = (s32)mParticleSetAllocator;
                    mParticleSetsBegin = (nw::gfx::ParticleSet**)v7;
                    mParticleSetsEnd = (nw::gfx::ParticleSet**)v8;
                    mParticleSetCapacity = v9;
                    mParticleSetAllocator = allocator;
                }
                field<s32>(newArray, 0x8) = field<s32>(newArray, 0x4);
                if (field<s32>(newArray, 0x0) != 0) {
                    s32 v10 = field<s32>(newArray, 0x4);
                    if (v10 != 0) {
                        s32 v11 = field<s32>(newArray, 0x0);
                        vcall<void>(v11, 0xC, v10);
                    }
                }
                nw::gfx::ParticleSet** particleSetsBegin = mParticleSetsBegin;
                s32 maxParticleSetNum3 = mMaxParticleSetNum;
                if (maxParticleSetNum3 >= (s32)((u8*)mParticleSetsEnd + -(s32)particleSetsBegin) >> 2) {
                    if ((s32)(mParticleSetCapacity & 0x3FFFFFFF) < maxParticleSetNum3) {
                        if (mParticleSetAllocator && (s32)(mParticleSetCapacity >> 0x1E) == 1) {
                            nw::os::IAllocator* particleSetAllocator = mParticleSetAllocator;
                            s32 newSets = vcall<s32>(particleSetAllocator, 0x8, maxParticleSetNum3 << 2, 32);
                            nw::gfx::ParticleSet** particleSetsEnd = mParticleSetsEnd;
                            nw::gfx::ParticleSet** particleSetsBegin2 = mParticleSetsBegin;
                            s32 oldSetNum = 0;
                            if (particleSetsBegin2 != particleSetsEnd) {
                                s32 setDest = newSets;
                                do {
                                    s32 v18 = setDest;
                                    if (v18 != 0) movedSet = *particleSetsBegin2;
                                    particleSetsBegin2 = &particleSetsBegin2[1];
                                    if (v18 != 0) field<s32>(setDest, 0x0) = (s32)movedSet;
                                    setDest += 4;
                                } while (particleSetsBegin2 != particleSetsEnd);
                                particleSetsBegin2 = mParticleSetsBegin;
                                oldSetNum = (s32)((u8*)mParticleSetsEnd + -(s32)particleSetsBegin2) >> 2;
                            }
                            if (particleSetsBegin2) {
                                nw::os::IAllocator* particleSetAllocator2 = mParticleSetAllocator;
                                vcall<void>(particleSetAllocator2, 0xC, (s32)particleSetsBegin2);
                            }
                            mParticleSetsBegin = (nw::gfx::ParticleSet**)newSets;
                            mParticleSetsEnd = (nw::gfx::ParticleSet**)(newSets + (oldSetNum << 2));
                            mParticleSetCapacity = mParticleSetCapacity & (s32)0xC0000000 | maxParticleSetNum3;
                        } else {
                            maxParticleSetNum3 = mParticleSetCapacity & 0x3FFFFFFF;
                        }
                    }
                    newSetsEnd = &mParticleSetsBegin[maxParticleSetNum3];
                    mParticleSetsEnd = newSetsEnd;
                } else {
                    if (maxParticleSetNum3 < 0) maxParticleSetNum3 = 0;
                    newSetsEnd = &particleSetsBegin[maxParticleSetNum3];
                    mParticleSetsEnd = newSetsEnd;
                }
                s32 i = 0;
                if (i < (s32)((u8*)newSetsEnd + -(s32)mParticleSetsBegin) >> 2) {
                    do {
                        mParticleSetsBegin[i] = NULL;
                        i++;
                    } while (i < (s32)((u8*)mParticleSetsEnd + -(s32)mParticleSetsBegin) >> 2);
                }
                s32 maxParticleSetNum4 = mMaxParticleSetNum;
                if (maxParticleSetNum4 != 0) {
                    s32 shapeMemory = vcall<s32>(allocator, 0x8, maxParticleSetNum4 << 2, 4);
                    if (shapeMemory == 0) resultFlags |= (s32)0x80000000;
                    if ((resultFlags & (s32)0x80000000) >= 0) {
                        s32 maxParticleSetNum5 = mMaxParticleSetNum;
                        field<s32>(newArray, 0x4) = shapeMemory;
                        field<s32>(newArray, 0x8) = shapeMemory;
                        s32 shapeArrayCapacity = (field<s32>(newArray, 0xC) & (s32)0xC0000000 | maxParticleSetNum5) & 0x3FFFFFFF;
                        field<s32>(newArray, 0x0) = (s32)allocator;
                        field<s32>(newArray, 0xC) = shapeArrayCapacity;
                        if ((u32)(s32)&mParticleShapeAllocator != (u32)(s32)newArray) {
                            s32 v24 = field<s32>(newArray, 0x4);
                            s32 v25 = field<s32>(newArray, 0x8);
                            field<s32>(newArray, 0x4) = (s32)mParticleShapesBegin;
                            s32 v26 = field<s32>(newArray, 0xC);
                            field<s32>(newArray, 0x8) = (s32)mParticleShapesEnd;
                            field<s32>(newArray, 0xC) = mParticleShapeCapacity;
                            field<s32>(newArray, 0x0) = (s32)mParticleShapeAllocator;
                            mParticleShapesEnd = (nw::gfx::ParticleShape**)v25;
                            mParticleShapeCapacity = v26;
                            mParticleShapesBegin = (nw::gfx::ParticleShape**)v24;
                            mParticleShapeAllocator = allocator;
                        }
                        field<s32>(newArray, 0x8) = field<s32>(newArray, 0x4);
                        if (field<s32>(newArray, 0x0) != 0) {
                            s32 v27 = field<s32>(newArray, 0x4);
                            if (v27 != 0) {
                                s32 v28 = field<s32>(newArray, 0x0);
                                vcall<void>(v28, 0xC, v27);
                            }
                        }
                        nw::gfx::ParticleShape** particleShapesBegin = mParticleShapesBegin;
                        s32 maxParticleSetNum6 = mMaxParticleSetNum;
                        if (maxParticleSetNum6 >= (s32)((u8*)mParticleShapesEnd + -(s32)particleShapesBegin) >> 2) {
                            if ((s32)(mParticleShapeCapacity & 0x3FFFFFFF) < maxParticleSetNum6) {
                                if (mParticleShapeAllocator && (s32)(mParticleShapeCapacity >> 0x1E) == 1) {
                                    nw::os::IAllocator* particleShapeAllocator = mParticleShapeAllocator;
                                    s32 newShapeMemory = vcall<s32>(particleShapeAllocator, 0x8, maxParticleSetNum6 << 2, 32);
                                    nw::gfx::ParticleShape** particleShapesBegin2 = mParticleShapesBegin;
                                    nw::gfx::ParticleShape** particleShapesEnd = mParticleShapesEnd;
                                    s32 newShapes = newShapeMemory;
                                    s32 oldShapeNum = 0;
                                    if (particleShapesBegin2 != particleShapesEnd) {
                                        s32 shapeDest = newShapes;
                                        do {
                                            s32 v36 = shapeDest;
                                            if (v36 != 0) movedShape = *particleShapesBegin2;
                                            particleShapesBegin2 = &particleShapesBegin2[1];
                                            if (v36 != 0) field<s32>(shapeDest, 0x0) = (s32)movedShape;
                                            shapeDest += 4;
                                        } while (particleShapesBegin2 != particleShapesEnd);
                                        particleShapesBegin2 = mParticleShapesBegin;
                                        oldShapeNum = (s32)((u8*)mParticleShapesEnd + -(s32)particleShapesBegin2) >> 2;
                                    }
                                    if (particleShapesBegin2) {
                                        nw::os::IAllocator* particleShapeAllocator2 = mParticleShapeAllocator;
                                        vcall<void>(particleShapeAllocator2, 0xC, (s32)particleShapesBegin2);
                                    }
                                    mParticleShapesBegin = (nw::gfx::ParticleShape**)newShapes;
                                    mParticleShapesEnd = (nw::gfx::ParticleShape**)(newShapes + (oldShapeNum << 2));
                                    mParticleShapeCapacity = mParticleShapeCapacity & (s32)0xC0000000 | maxParticleSetNum6;
                                } else {
                                    maxParticleSetNum6 = mParticleShapeCapacity & 0x3FFFFFFF;
                                }
                            }
                            newShapesEnd = &mParticleShapesBegin[maxParticleSetNum6];
                            mParticleShapesEnd = newShapesEnd;
                        } else {
                            if (maxParticleSetNum6 < 0) maxParticleSetNum6 = 0;
                            newShapesEnd = &particleShapesBegin[maxParticleSetNum6];
                            mParticleShapesEnd = newShapesEnd;
                        }
                        s32 j = 0;
                        if (j < (s32)((u8*)newShapesEnd + -(s32)mParticleShapesBegin) >> 2) {
                            do {
                                mParticleShapesBegin[j] = NULL;
                                j++;
                            } while (j < (s32)((u8*)mParticleShapesEnd + -(s32)mParticleShapesBegin) >> 2);
                        }
                    }
                }
            }
        }
        result = resultFlags;
    }
    return result;
}

void nw::gfx::ParticleModel::getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleModel* resource, nw::gfx::ParticleModelDescription* description)
{
    nw::gfx::ParticleSetDescription particleSetDescription;
    nw::gfx::ResParticleSet* resParticleSet;
    s32 alignment = calculator->mAlignment;
    calculator->mSize = (s32)((s32)(calculator->mSize + alignment) - 1 & ~(alignment - 1)) + 0x270;
    nw::gfx::ParticleModel::addInitializeMemorySize(calculator, resource, description);
    s32 particleSetNum = resource->mParticleSetNum;
    for (s32 i = 0; i < particleSetNum; i++) {
        s32 particleSetsOffset = resource->mParticleSetsOffset;
        s32 sets = (s32)(particleSetsOffset == 0 ? NULL : (u8*)resource + particleSetsOffset + 0xE4);
        s32 setOffset = field<s32>(sets, i * 4);
        s32 setEntry = sets + (i << 2);
        if (setOffset != 0) resParticleSet = (nw::gfx::ResParticleSet*)(setOffset + setEntry);
        s32 shapesOffset = resource->mShapesOffset;
        if (setOffset == 0) resParticleSet = NULL;
        s32 shapes = (s32)(shapesOffset == 0 ? NULL : (u8*)resource + shapesOffset + 0xC8);
        s32 shapeOffset = field<s32>(shapes, i * 4);
        s32 shape = shapeOffset == 0 ? 0 : shapes + (i << 2) + shapeOffset;
        s32 hasShape = shape == 0 ? shape : 1;
        s32 particleCollectionOffset = resParticleSet->mParticleCollectionOffset;
        if (hasShape != 0) {
        }
        if (particleCollectionOffset == 0) {
        }
        nw::gfx::ParticleShape::getMemorySize(calculator);
        particleSetDescription.mIsFixedSizeMemory = true;
        particleSetDescription.mIsAnimationEnabled = true;
        particleSetDescription.mMaxInitializerNum = 0;
        particleSetDescription.mMaxAnimObjectNumPerGroup = 1;
        particleSetDescription.mMaxUpdaterNum = 0;
        particleSetDescription.mMaxCallbackNum = 0;
        particleSetDescription.mMaxChildNum = 0;
        nw::gfx::ParticleSet::getMemorySize(calculator, resParticleSet, &particleSetDescription);
    }
}

void nw::gfx::ParticleModel::addInitializeMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleModel* resource, nw::gfx::ParticleModelDescription* description)
{
    s32 sceneNodeFlags[1];
    s32 nodeDescriptionFlags[1];
    s32 nodeDescriptionCopy[1];
    s32 nodeDescription[1];
    s32 sizeWithSecondCallbacks;
    s32 sizeWithRenderCallbacks;
    nw::anim::ResAnimGroup* resAnimGroup;
    s32 sizeWithCallbacks;
    s32 maxCallbackNum = description->mMaxCallbackNum;
    s32 maxChildNum = description->mMaxChildNum;
    s32 maxAnimObjectNumPerGroup = description->mMaxAnimObjectNumPerGroup;
    MaterialBufferOption bufferOption = description->mBufferOption;
    nw::gfx::Model* sharedMaterialModel = description->mSharedMaterialModel;
    field<s32>(nodeDescription, 0x0) = field<s32>(description, 0x0);
    field<s32>(nodeDescriptionCopy, 0x0) = field<s32>(nodeDescription, 0x0);
    field<u8>(nodeDescriptionFlags, 0x0) = field<u8>(nodeDescriptionCopy, 0x0);
    field<u8>(nodeDescriptionFlags, 0x1) = field<u8>(nodeDescriptionCopy, 0x1);
    field<s32>(sceneNodeFlags, 0x0) = field<s32>(nodeDescriptionFlags, 0x0);
    s32 alignment = calculator->mAlignment;
    calculator->mAlignment = 32;
    s32 maxAlignment = calculator->mMaxAlignment;
    if ((u32)maxAlignment < 32) maxAlignment = 32;
    calculator->mMaxAlignment = maxAlignment;
    u32 size = calculator->mSize;
    calculator->mAlignment = alignment;
    calculator->mSize = ((s32)size + 0x1F & ~0x1F) + (maxChildNum << 2);
    s32 maxAlignment2 = calculator->mMaxAlignment;
    if ((u32)maxAlignment2 < (u32)alignment) maxAlignment2 = alignment;
    calculator->mMaxAlignment = maxAlignment2;
    if (maxCallbackNum != 0) {
        s32 alignment2 = calculator->mAlignment;
        s32 sizeWithCallbackArray = (s32)((s32)(calculator->mSize + alignment2) - 1 & ~(alignment2 - 1)) + 0x14;
        calculator->mSize = sizeWithCallbackArray;
        sizeWithCallbacks = (sizeWithCallbackArray + calculator->mAlignment - 1 & ~(alignment2 - 1)) + (maxCallbackNum << 2);
    } else {
        s32 alignment3 = calculator->mAlignment;
        sizeWithCallbacks = (s32)((s32)(calculator->mSize + alignment3) - 1 & ~(alignment3 - 1)) + 0x14;
    }
    calculator->mSize = sizeWithCallbacks;
    if (field<u8>(sceneNodeFlags, 0x1) != 0 && resource) {
        s32 animGroupNum = resource->mAnimGroupNum;
        if (animGroupNum != 0) {
            s32 alignment4 = calculator->mAlignment;
            s32 alignment5 = calculator->mAlignment;
            s32 sizeWithAnimGroups = ((s32)(((s32)(calculator->mSize + alignment4) - 1 & ~(alignment4 - 1)) + alignment5) + 0x2B & ~(alignment5 - 1)) + (animGroupNum << 2);
            calculator->mSize = sizeWithAnimGroups;
            s32 alignment6 = calculator->mAlignment;
            calculator->mSize = (sizeWithAnimGroups + alignment6 - 1 & ~(alignment6 - 1)) + (animGroupNum * maxAnimObjectNumPerGroup << 2);
        }
    }
    if (maxCallbackNum != 0) {
        s32 alignment7 = calculator->mAlignment;
        s32 sizeWithSecondCallbackArray = (s32)((s32)(calculator->mSize + alignment7) - 1 & ~(alignment7 - 1)) + 0x14;
        calculator->mSize = sizeWithSecondCallbackArray;
        s32 alignment8 = calculator->mAlignment;
        sizeWithSecondCallbacks = (sizeWithSecondCallbackArray + alignment8 - 1 & ~(alignment8 - 1)) + (maxCallbackNum << 2);
    } else {
        s32 alignment9 = calculator->mAlignment;
        sizeWithSecondCallbacks = (s32)((s32)(calculator->mSize + alignment9) - 1 & ~(alignment9 - 1)) + 0x14;
    }
    calculator->mSize = sizeWithSecondCallbacks;
    s32 alignment10 = calculator->mAlignment;
    s32 meshNum = resource->mMeshNum;
    s32 meshNodeVisibilityNum = resource->mMeshNodeVisibilityNum;
    s32 alignment11 = calculator->mAlignment;
    s32 alignment12 = calculator->mAlignment;
    s32 alignment13 = calculator->mAlignment;
    s32 alignment14 = calculator->mAlignment;
    s32 sizeWithMeshes = ((s32)(((s32)(((s32)(((s32)(((s32)(calculator->mSize + alignment10) - 1 & ~(alignment10 - 1)) + (meshNum << 2) + alignment11) - 1 & ~(alignment11 - 1)) + meshNum * 0x88 + alignment12) - 1 & ~(alignment12 - 1)) + meshNum + alignment13) - 1 & ~(alignment13 - 1)) + (meshNodeVisibilityNum << 3) + alignment14) - 1 & ~(alignment14 - 1)) + meshNodeVisibilityNum;
    calculator->mSize = sizeWithMeshes;
    if (!sharedMaterialModel) {
        s32 materialNum = resource->mMaterialNum;
        s32 i = 0;
        MaterialBufferOption mainBufferOption = bufferOption;
        s32 alignment15 = calculator->mAlignment;
        if (bufferOption != cMaterialBufferOption_None) mainBufferOption = cMaterialBufferOption_ShaderParameter;
        calculator->mSize = (sizeWithMeshes + alignment15 - 1 & ~(alignment15 - 1)) + (materialNum << 2);
        if (materialNum > 0) {
            do {
                s32 materialsOffset = resource->mMaterialsOffset;
                nw::gfx::ResMaterialData* resMaterialData = materialsOffset == 0 ? NULL : (nw::gfx::ResMaterialData*)((u8*)resource + materialsOffset + 0xC0);
                if (resMaterialData) {
                    s32 materialEntry = (s32)((u8*)resMaterialData + i * 16);
                    s32 materialOffset = field<s32>(materialEntry, 0x28);
                    resMaterialData = materialOffset == 0 ? NULL : (nw::gfx::ResMaterialData*)(materialEntry + materialOffset + 0x28);
                }
                nw::gfx::addMaterialMemorySize(calculator, resMaterialData, mainBufferOption, bufferOption);
                i++;
            } while (i < materialNum);
        }
    } else {
        s32 alignment16 = calculator->mAlignment;
        calculator->mSize = (sizeWithMeshes + alignment16 - 1 & ~(alignment16 - 1)) + ((s32)((u8*)sharedMaterialModel->mMaterialsEnd + -(s32)sharedMaterialModel->mMaterialsBegin) >> 2 << 2);
    }
    if (maxCallbackNum != 0) {
        s32 alignment17 = calculator->mAlignment;
        s32 alignment18 = calculator->mAlignment;
        s32 sizeWithPreRenderCallbacks = ((s32)(((s32)(calculator->mSize + alignment17) - 1 & ~(alignment17 - 1)) + alignment18) + 0x13 & ~(alignment18 - 1)) + (maxCallbackNum << 2);
        calculator->mSize = sizeWithPreRenderCallbacks;
        s32 alignment19 = calculator->mAlignment;
        s32 sizeWithPostRenderArray = (sizeWithPreRenderCallbacks + alignment19 - 1 & ~(alignment19 - 1)) + 0x14;
        calculator->mSize = sizeWithPostRenderArray;
        s32 alignment20 = calculator->mAlignment;
        sizeWithRenderCallbacks = (sizeWithPostRenderArray + alignment20 - 1 & ~(alignment20 - 1)) + (maxCallbackNum << 2);
    } else {
        s32 alignment21 = calculator->mAlignment;
        s32 sizeWithEmptyArray = (s32)((s32)(calculator->mSize + alignment21) - 1 & ~(alignment21 - 1)) + 0x14;
        calculator->mSize = sizeWithEmptyArray;
        s32 alignment22 = calculator->mAlignment;
        sizeWithRenderCallbacks = (sizeWithEmptyArray + alignment22 - 1 & ~(alignment22 - 1)) + 0x14;
    }
    calculator->mSize = sizeWithRenderCallbacks;
    if (field<u8>(nodeDescription, 0x1) != 0) {
        s32 animGroupNum2 = resource->mAnimGroupNum;
        for (s32 j = 0; j < animGroupNum2; j++) {
            s32 animGroupsOffset = resource->mAnimGroupsOffset;
            s32 animGroups = (s32)(animGroupsOffset == 0 ? NULL : (u8*)resource + animGroupsOffset + 0x2C);
            if (animGroups == 0) {
                resAnimGroup = NULL;
            } else {
                s32 animGroupEntry = animGroups + (j << 4);
                s32 animGroupOffset = field<s32>(animGroupEntry, 0x28);
                resAnimGroup = animGroupOffset == 0 ? NULL : (nw::anim::ResAnimGroup*)(animGroupOffset + animGroupEntry + 0x28);
            }
            s32 type = resAnimGroup->mType;
            if (type == 2 || type == 3) {
                s32 alignment23 = calculator->mAlignment;
                calculator->mSize = (s32)((s32)(calculator->mSize + alignment23) - 1 & ~(alignment23 - 1)) + 0x68;
                nw::gfx::AnimGroup::addInitializeMemorySize(calculator, resAnimGroup, true);
            }
        }
    }
    if (!sharedMaterialModel) {
        s32 alignment24 = calculator->mAlignment;
        calculator->mSize = (s32)((s32)(calculator->mSize + alignment24) - 1 & ~(alignment24 - 1)) + 8;
    }
    s32 alignment25 = calculator->mAlignment;
    s32 sizeWithParticleSets = (description->mMaxParticleSetNum << 2) + ((s32)(calculator->mSize + alignment25) - 1 & ~(alignment25 - 1));
    calculator->mSize = sizeWithParticleSets;
    calculator->mSize = (alignment25 + sizeWithParticleSets - 1 & ~(alignment25 - 1)) + (description->mMaxParticleSetNum << 2);
}

void nw::gfx::ParticleModel::getDeviceMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleModel* resource)
{
    nw::gfx::ResParticleSet* resParticleSet;
    s32 particleSetNum = resource->mParticleSetNum;
    for (s32 i = 0; i < particleSetNum; i++) {
        s32 particleSetsOffset = resource->mParticleSetsOffset;
        s32 sets = (s32)(particleSetsOffset == 0 ? NULL : (u8*)resource + particleSetsOffset + 0xE4);
        s32 setOffset = field<s32>(sets, i * 4);
        s32 setEntry = sets + (i << 2);
        if (setOffset != 0) resParticleSet = (nw::gfx::ResParticleSet*)(setOffset + setEntry);
        s32 shapesOffset = resource->mShapesOffset;
        if (setOffset == 0) resParticleSet = NULL;
        s32 shapes = (s32)(shapesOffset == 0 ? NULL : (u8*)resource + shapesOffset + 0xC8);
        s32 shapeOffset = field<s32>(shapes, i * 4);
        s32 shape = shapeOffset == 0 ? 0 : shapes + (i << 2) + shapeOffset;
        s32 hasShape = shape == 0 ? shape : 1;
        s32 particleCollectionOffset = resParticleSet->mParticleCollectionOffset;
        if (hasShape != 0) {
        }
        nw::gfx::ParticleShape::getDeviceMemorySize(calculator, field<s32>(particleCollectionOffset == 0 ? NULL : (u8*)resParticleSet + particleCollectionOffset + 0x30, 0x0));
        nw::gfx::ParticleCollection::getDeviceMemorySize(calculator, resParticleSet);
    }
}

nw::gfx::ParticleModel* nw::gfx::ParticleModel::create(nw::gfx::TransformNode* parent, nw::gfx::ResParticleModel* resource, nw::gfx::ParticleModelDescription* description, nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator)
{
    s32 b58[7];
    nw::gfx::TransformNode* result;
    nw::gfx::SceneNode* childrenBegin2;
    nw::gfx::SceneNode** childSlot;
    if (!resource || (0x40000112 & ~resource->mTypeInfo) != 0) resource = NULL;
    nw::gfx::ResParticleModel* resParticleModel = resource;
    nw::gfx::TransformNode* model = (nw::gfx::TransformNode*)vcall<s32>(allocator, 0x8, 0x270, 4);
    if (model) {
        new (model) nw::gfx::TransformNode(allocator, (nw::gfx::ResTransformNode*)resParticleModel, *description);
        s32* resSet = &sIdentityMtx34Guard;
        field<s32>(model, 0x0) = (s32)data_003D862C;
        field<s32>(model, 0x148) = 0;
        field<s32>(model, 0x14C) = 0;
        field<s32>(model, 0x150) = 0;
        field<s32>(model, 0x154) = 0;
        field<s32>(model, 0x158) = 0;
        field<s32>(model, 0x15C) = 0;
        field<s32>(model, 0x160) = 0;
        field<s32>(model, 0x164) = 0;
        field<s32>(model, 0x168) = 0;
        field<s32>(model, 0x16C) = 0;
        field<s32>(model, 0x170) = 0;
        field<s32>(model, 0x174) = 0;
        field<s32>(model, 0x178) = 0;
        field<s32>(model, 0x17C) = 0;
        field<s32>(model, 0x180) = 0;
        field<s32>(model, 0x184) = 0;
        field<s32>(model, 0x188) = description->mBufferOption;
        if ((*resSet & 1) == 0 && __cxa_guard_acquire(resSet)) {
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
        nn::math::MTX34Copy((sead::Matrix34f*)((u8*)model + 0x18C), &sIdentityMtx34);
        if ((*resSet & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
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
        nn::math::MTX34Copy((sead::Matrix34f*)((u8*)model + 0x1BC), &sIdentityMtx34);
        field<s32>(model, 0x1EC) = 0;
        field<u8>(model, 0x1F0) = 1;
        field<u8>(model, 0x1F4) = 0;
        field<u8>(model, 0x1F5) = 1;
        field<u8>(model, 0x1F6) = 1;
        s32 sharedMaterialModel = (s32)description->mSharedMaterialModel;
        s32 sharedMeshNodeVisibilityModel = (s32)description->mSharedMeshNodeVisibilityModel;
        if (sharedMaterialModel != 0) sharedMaterialModel = 1;
        if (sharedMeshNodeVisibilityModel != 0) sharedMeshNodeVisibilityModel = 2;
        field<u8>(model, 0x1F7) = sharedMaterialModel | sharedMeshNodeVisibilityModel;
        field<s32>(model, 0x1F8) = 0;
        field<s32>(model, 0x1FC) = 0;
        field<s32>(model, 0x200) = 0;
        field<s32>(model, 0x204) = 0;
        field<s32>(model, 0x208) = 0;
        field<s32>(model, 0x20C) = 0;
        field<s32>(model, 0x210) = 0;
        field<s32>(model, 0x214) = 0;
        field<s32>(model, 0x218) = (s32)description;
        field<s32>(model, 0x21C) = 0;
        bool isVisible = resParticleModel->mIsVisible;
        if (isVisible) isVisible = true;
        field<u8>(model, 0x1F6) = isVisible;
        field<s32>(model, 0x0) = (s32)data_003D8154;
        field<s32>(model, 0x220) = description->mMaxParticleSetNum;
        field<s32>(model, 0x224) = 0;
        field<s32>(model, 0x228) = 0;
        field<s32>(model, 0x22C) = 0;
        field<s32>(model, 0x230) = 0;
        field<s32>(model, 0x234) = 0;
        field<s32>(model, 0x238) = 0;
        field<s32>(model, 0x23C) = 0;
        field<s32>(model, 0x240) = 0;
        field<s32>(model, 0x244) = 0;
        field<s32>(model, 0x248) = 0;
        field<s32>(model, 0x24C) = (s32)data_003D91E8;
        field<s32>(model, 0x250) = (s32)data_003D921C;
        field<f32>(model, 0x258) = 0.0f;
        field<f32>(model, 0x254) = 0.0f;
        field<f32>(model, 0x25C) = 1.0f;
        field<f32>(model, 0x260) = 0.0f;
        field<f32>(model, 0x264) = 16777215.0f;
        field<s32>(model, 0x268) = (s32)&nw::gfx::playPolicyLoop;
        field<s32>(model, 0x26C) = 0;
        s32 initializeResult = model->initialize(allocator);
        if ((initializeResult >> 0x1F) + 1 != 0) {
            field<s32>(b58, 0x18) = 1;
            s32 particleSetNum = resParticleModel->mParticleSetNum;
            s32 i = 0;
            if (particleSetNum > 0) {
                for (;;) {
                    s32 particleSetsOffset = resParticleModel->mParticleSetsOffset;
                    s32 sets = (s32)(particleSetsOffset == 0 ? NULL : (u8*)resParticleModel + particleSetsOffset + 0xE4);
                    s32 setOffset = field<s32>(sets, i * 4);
                    s32 setEntry = sets + (i << 2);
                    if (setOffset != 0) resSet = (s32*)(setOffset + setEntry);
                    s32 shapesOffset = resParticleModel->mShapesOffset;
                    if (setOffset == 0) resSet = NULL;
                    s32 shapes = (s32)(shapesOffset == 0 ? NULL : (u8*)resParticleModel + shapesOffset + 0xC8);
                    s32 shapeOffset = field<s32>(shapes, i * 4);
                    nw::gfx::ResParticleShape* resShape = shapeOffset == 0 ? NULL : (nw::gfx::ResParticleShape*)(shapes + (i << 2) + shapeOffset);
                    nw::gfx::ResParticleShape* hasShape = !resShape ? resShape : (nw::gfx::ResParticleShape*)1;
                    if (!hasShape || (0x10000002 & ~resShape->mTypeInfo) != 0) resShape = NULL;
                    s32 collectionOffset = resSet[12];
                    nw::gfx::ParticleShape* particleShape = nw::gfx::ParticleShape::create(resShape, field<s32>(collectionOffset == 0 ? NULL : (u8*)resSet + collectionOffset + 0x30, 0x0), allocator, deviceAllocator);
                    if (!particleShape) break;
                    s32 shapeArray = field<s32>(model, 0x240);
                    if (field<s32>(model, 0x238) < field<s32>(model, 0x244) - shapeArray >> 2) {
                        field<s32>(shapeArray, field<s32>(model, 0x224) * 4) = (s32)particleShape;
                        field<s32>(model, 0x238)++;
                    }
                    field<s32>(b58, 0x8) = 0;
                    field<s32>(b58, 0x10) = 0;
                    field<s32>(b58, 0xC) = 1;
                    field<u8>(b58, 0x0) = 1;
                    field<u8>(b58, 0x1) = 1;
                    field<s32>(b58, 0x14) = 0;
                    field<s32>(b58, 0x4) = 0;
                    nw::gfx::ParticleSet* particleSet = nw::gfx::ParticleSet::create(model, (nw::gfx::ResParticleSet*)resSet, (nw::gfx::ParticleSetDescription*)b58, allocator, deviceAllocator, particleShape);
                    if (!particleSet) break;
                    s32 setArray = field<s32>(model, 0x22C);
                    s32 setNum = field<s32>(model, 0x224);
                    if (setNum < field<s32>(model, 0x230) - setArray >> 2) {
                        field<s32>(setArray, setNum * 4) = (s32)particleSet;
                        field<s32>(model, 0x224)++;
                    }
                    i++;
                    if (i >= particleSetNum) {
                        if (field<s32>(b58, 0x18) != 0) goto L15C;
                        break;
                    }
                }
                for (s32 j = 0; (u32)field<s32>(model, 0x220) > (u32)j; j++) {
                    s32 setPtr = field<s32>(model, 0x22C) + (j << 2);
                    s32 createdSet = field<s32>(setPtr, 0x0);
                    if (createdSet != 0) {
                        vcall<void>(createdSet, 0x0);
                        s32 v30 = field<s32>(createdSet, 0x4);
                        vcall<void>(v30, 0xC, createdSet);
                        field<s32>(setPtr, 0x0) = 0;
                        field<s32>(field<s32>(model, 0x22C), j * 4) = 0;
                    }
                }
                if (model) goto LCB;
                goto L157;
            }
        L15C:;
            if (parent) {
                nw::gfx::SceneNode* grandParent = parent->mParent;
                if ((!grandParent || (grandParent != model && !grandParent->isDescendantOf(model))) && !model->mParent) {
                    u32 childrenCapacity = parent->mChildrenCapacity;
                    s32 isAttachable = 1;
                    if ((s32)(childrenCapacity & 0x3FFFFFFF) <= (s32)((u8*)parent->mChildrenEnd + -(s32)parent->mChildrenBegin) >> 2) {
                        s32 newChildCapacity = (s32)(childrenCapacity & 0x3FFFFFFF) != 0 ? (s32)((childrenCapacity & 0x3FFFFFFF) << 1) : 1;
                        if ((s32)(childrenCapacity & 0x3FFFFFFF) >= newChildCapacity) {
                            isAttachable = 1;
                        } else if (parent->mChildrenAllocator && (s32)(childrenCapacity >> 0x1E) == 1) {
                            nw::os::IAllocator* childrenAllocator = parent->mChildrenAllocator;
                            s32 newChildren = vcall<s32>(childrenAllocator, 0x8, newChildCapacity << 2, 32);
                            nw::gfx::SceneNode** childrenEnd = parent->mChildrenEnd;
                            nw::gfx::SceneNode** childrenBegin = parent->mChildrenBegin;
                            s32 oldChildNum = 0;
                            if (childrenBegin != childrenEnd) {
                                s32 childDest = newChildren;
                                do {
                                    s32 v23 = childDest;
                                    if (v23 != 0) childrenBegin2 = *childrenBegin;
                                    childrenBegin = &childrenBegin[1];
                                    if (v23 != 0) field<s32>(childDest, 0x0) = (s32)childrenBegin2;
                                    childDest += 4;
                                } while (childrenBegin != childrenEnd);
                                childrenBegin = parent->mChildrenBegin;
                                oldChildNum = (s32)((u8*)parent->mChildrenEnd + -(s32)childrenBegin) >> 2;
                            }
                            if (childrenBegin) {
                                nw::os::IAllocator* childrenAllocator2 = parent->mChildrenAllocator;
                                vcall<void>(childrenAllocator2, 0xC, (s32)childrenBegin);
                            }
                            parent->mChildrenBegin = (nw::gfx::SceneNode**)newChildren;
                            parent->mChildrenEnd = (nw::gfx::SceneNode**)(newChildren + (oldChildNum << 2));
                            parent->mChildrenCapacity = parent->mChildrenCapacity & (s32)0xC0000000 | newChildCapacity;
                            isAttachable = 1;
                        } else {
                            isAttachable = 0;
                        }
                        if (isAttachable == 0) goto L1B0;
                    }
                    childSlot = parent->mChildrenEnd;
                    if (childSlot) *childSlot = model;
                    parent->mChildrenEnd = &parent->mChildrenEnd[1];
                L1B0:;
                    if (isAttachable != 0) model->mParent = parent->mChildrenOwner;
                }
            }
            result = model;
            return (nw::gfx::ParticleModel*)result;
        }
    LCB:;
        vcall<void>(model, 0x0);
        nw::os::IAllocator* allocator2 = model->mAllocator;
        vcall<void>(allocator2, 0xC, (s32)model);
    }
L157:;
    result = NULL;
    return (nw::gfx::ParticleModel*)result;
}

nw::gfx::ParticleModel::~ParticleModel()
{
    s32 i = 0;
    s32 zero_ = i;
    while (i < (s32)((u8*)mParticleShapesEnd + -(s32)mParticleShapesBegin) >> 2) {
        nw::gfx::ParticleShape** shapePtr = &mParticleShapesBegin[i];
        nw::gfx::ParticleShape* shape = *shapePtr;
        if (shape) {
            vcall<void>(shape, 0x0);
            nw::os::IAllocator* allocator = shape->mAllocator;
            vcall<void>(allocator, 0xC, (s32)shape);
            *shapePtr = (nw::gfx::ParticleShape*)zero_;
        }
        i++;
    }
    mParticleShapesEnd = mParticleShapesBegin;
    nw::os::IAllocator* particleShapeAllocator = mParticleShapeAllocator;
    if (particleShapeAllocator) {
        nw::gfx::ParticleShape** particleShapesBegin = mParticleShapesBegin;
        if (particleShapesBegin) vcall<void>(particleShapeAllocator, 0xC, (s32)particleShapesBegin);
    }
    mParticleSetsEnd = mParticleSetsBegin;
    nw::os::IAllocator* particleSetAllocator = mParticleSetAllocator;
    nw::os::IAllocator* iAllocator = particleSetAllocator;
    s32 v8 = 0;
    if ((u32)(s32)iAllocator != (u32)v8) {
        nw::gfx::ParticleSet** particleSetsBegin = mParticleSetsBegin;
        iAllocator = (nw::os::IAllocator*)particleSetsBegin;
        v8 = 0;
        if ((u32)(s32)iAllocator != (u32)v8) vcall<void>(particleSetAllocator, 0xC, (s32)particleSetsBegin);
    }
}

void nw::gfx::ParticleShape::setupCommands(nw::gfx::ParticleSet* particleSet)
{
    s32 work[13];
    void* streamBuffer;
    s32 streamIndex;
    s32 isOddLength;
    s32 v20;
    s32 bufferSide = 0;
    work[10] = bufferSide;
    do {
        work[9] = (u8)bufferSide;
        work[8] = nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000));
        work[7] = mVertexStreamNum;
        s32 attributeNum = 0;
        s32 sideFields = (s32)((u8*)this + work[9] * 4);
        work[12] = sideFields;
        s32 command = field<s32>(sideFields, 0xC);
        s32 commandPos = 0xC;
        streamIndex = attributeNum;
        s32 lastAttributeIndex = work[7] - 1;
        field<s32>(command, 0x8) = lastAttributeIndex;
        field<s32>(command, 0xC) = 0x10242;
        field<s32>(command, 0x10) = 0;
        field<s32>(command, 0x14) = (s32)(s32)0x801F02BB;
        field<s32>(command, 0x4) = 0xB02B9;
        field<s32>(command, 0x0) = lastAttributeIndex | (s32)0xA0000000;
        field<s32>(command, 0x18) = 0;
        field<s32>(command, 0x1C) = 0;
        field<s32>(command, 0x20) = (u32)work[8] >> 3;
        s32 attributeNumTotal = work[7];
        field<s32>(command, 0x24) = (s32)0x80000000 | (u8)(attributeNumTotal * 3 + 2) << 0x14 | 0xF0200;
        field<s32>(command, 0x28) = 0;
        field<s32>(command, 0x2C) = (work[7] << 0x1C) + (s32)(s32)0xF0000000;
        work[6] = command + 16;
        work[5] = command + 0x28;
        work[4] = command + 0x2C;
        if (mVertexStreamNum > 0) {
            work[11] = 1 - work[9];
            do {
                s32 streamFields = (s32)((u8*)this + streamIndex * 28);
                if (field<u8>(streamFields, 0x41) != 0) {
                    s32 roundedIndex = attributeNum + ((u32)(attributeNum >> 0x1F) >> 0x1D);
                    s32 shaderInputCommand = work[6] + (roundedIndex & ~7);
                    s32 bitShift = (attributeNum - (roundedIndex & ~7)) * 4;
                    field<s32>(shaderInputCommand, 0x0) = field<s32>(shaderInputCommand, 0x0) | lsl(field<s32>(streamFields, 0x38) & 0xF, bitShift);
                    s32 format = field<s32>(streamFields, 0x3C);
                    s32 dimension = field<u8>(streamFields, 0x40);
                    s32 formatCode = 0;
                    if (format != 0x1400) {
                        if (format - 0x1400 == 1) {
                            formatCode = 1;
                        } else if (format - 0x1401 == 1) {
                            formatCode = 2;
                        } else if (format - 0x1401 == 5) {
                            formatCode = 3;
                        }
                    }
                    s32 formatCommand = work[5] + (roundedIndex >> 3 << 2);
                    field<s32>(formatCommand, 0x0) = field<s32>(formatCommand, 0x0) | lsl(formatCode + (dimension << 2) - 4, bitShift);
                    s32 bufferIndex = work[9];
                    if (field<u8>(streamFields, 0x41) == 0) {
                        streamBuffer = NULL;
                    } else {
                        if (mIsBufferSwapped) bufferIndex = (u8)work[11];
                        streamBuffer = (void*)field<s32>(streamFields, bufferIndex * 4 + 0x44);
                    }
                    s32 physicalAddr = nngxGetPhysicalAddr(streamBuffer);
                    field<s32>(streamFields, work[9] * 4 + 0x4C) = command + (commandPos << 2);
                    field<s32>(command, commandPos * 4) = physicalAddr - work[8];
                    s32 stridePos = commandPos + 2;
                    field<s32>(command, commandPos * 4 + 0x4) = attributeNum;
                    if (format != 0x1400 && format - 0x1400 != 1) dimension = format - 0x1401 == 1 ? dimension << 1 : (format - 0x1401 == 5 ? dimension << 2 : 0);
                    commandPos = stridePos + 1;
                    attributeNum++;
                    field<s32>(command, stridePos * 4) = (dimension << 16) + 0x10000000;
                }
                streamIndex++;
            } while (mVertexStreamNum > streamIndex);
        }
        s32 unusedNum = work[7] - attributeNum;
        s32 unusedWordNum = unusedNum * 3;
        if (unusedWordNum <= 0) {
            isOddLength = commandPos & 1;
            v20 = 0;
            if (isOddLength == 0) goto LA9;
        } else {
            s32 fillDest = command + (commandPos << 2) - 4;
            if ((unusedNum & 1) != 0) {
                field<s32>(fillDest, 0x4) = 0;
                fillDest += 4;
            }
            s32 fillPairNum = unusedWordNum >> 1;
            if (fillPairNum == 0) {
                commandPos += unusedWordNum;
                isOddLength = commandPos & 1;
                v20 = 0;
                if (isOddLength == 0) goto LA9;
            } else {
                do {
                    field<s32>(fillDest, 0x4) = 0;
                    fillPairNum--;
                    field<s32>(fillDest, 0x8) = 0;
                    fillDest += 8;
                } while (fillPairNum != 0);
                commandPos += unusedWordNum;
                isOddLength = commandPos & 1;
                v20 = 0;
                if (isOddLength == 0) goto LA9;
            }
        }
        field<s32>(command, commandPos * 4) = 0;
    LA9:;
        s32 vertexStreamNum = mVertexStreamNum;
        if (isOddLength != 0) commandPos++;
        s32 parameterIndex = 0;
        if (vertexStreamNum > 0) {
            do {
                s32 parameterFields = (s32)((u8*)this + parameterIndex * 28);
                if (field<u8>(parameterFields, 0x41) == 0) {
                    s32 parameterGroupBase = attributeNum + ((u32)(attributeNum >> 0x1F) >> 0x1D) & ~7;
                    s32 parameterInputCommand = work[6] + parameterGroupBase;
                    field<s32>(parameterInputCommand, 0x0) = field<s32>(parameterInputCommand, 0x0) | lsl(field<s32>(parameterFields, 0x38) & 0xF, (attributeNum - parameterGroupBase) * 4);
                    work[0] = 0;
                    work[1] = 0;
                    work[2] = 0;
                    work[3] = 0;
                    streamIndex = field<u8>(parameterFields, 0x40);
                    s32 parameterValue = field<u8>(parameterFields, 0x41) == 0 ? field<s32>(parameterFields, 0x44) : 0;
                    for (s32 component = 0; component < streamIndex; component++) {
                        s32 valueBits = field<s32>(parameterValue, component * 4);
                        s32 float24 = valueBits & (s32)0x80000000;
                        if (float24 != 0) float24 = 0x800000;
                        s32 exponent = valueBits & 0x7FFFFFFF;
                        if (exponent != 0) exponent = (s32)((u32)(valueBits << 1) >> 0x18) - 64;
                        if (exponent >= 0) float24 = exponent <= 0x7F ? (s32)(float24 | (u32)(valueBits & 0x7FFFFF) >> 7 | (exponent & 0x7F) << 16) : 0x7F0000;
                        work[component] = float24;
                    }
                    s32 parameterCommand = command + (commandPos << 2);
                    field<s32>(parameterFields, work[9] * 4 + 0x4C) = parameterCommand + 8;
                    field<s32>(command, commandPos * 4) = attributeNum;
                    field<s32>(parameterCommand, 0x4) = (s32)(s32)0x803F0232;
                    commandPos += 6;
                    field<s32>(parameterCommand, 0x8) = work[3] << 8 | (u32)work[2] >> 16;
                    field<s32>(parameterCommand, 0xC) = work[2] << 16 | (u32)work[1] >> 8;
                    field<s32>(parameterCommand, 0x10) = work[0] | work[1] << 0x18;
                    field<s32>(parameterCommand, 0x14) = 0;
                    s32 fixedAttributeBit = attributeNum + 16;
                    attributeNum++;
                    field<s32>(work[4], 0x0) |= lsl(1, fixedAttributeBit);
                }
                parameterIndex++;
            } while (mVertexStreamNum > parameterIndex);
        }
        field<s32>(command, commandPos * 4) = 0x76543210;
        s32 tailCommand = command + (commandPos << 2);
        field<s32>(tailCommand, 0x4) = (s32)(s32)0x801F028B;
        field<s32>(tailCommand, 0x8) = (s32)(s32)0xFEDCBA98;
        field<s32>(tailCommand, 0xC) = 0;
        field<s32>(work[12], 0x14) = (commandPos + 4) * 4;
        bufferSide = work[10] + 1;
        work[10] = bufferSide;
    } while (bufferSide < 2);
    s32 vertexStreamNum2 = mVertexStreamNum;
    void* resetCommand = mResetCommand;
    s32 streamNum = 0;
    s32 resetPos = streamNum;
    if (vertexStreamNum2 > 0) {
        s32 vertexStreamIndex = 0;
        do {
            if (mVertexStreams[vertexStreamIndex].mIsPerParticle) {
                field<s32>(resetCommand, resetPos * 4) = 0;
                field<s32>(resetCommand, resetPos * 4 + 0x4) = (u16)(streamNum * 3 + 0x205) | 0xF0000;
                resetPos += 2;
                streamNum++;
            }
            vertexStreamNum2--;
            vertexStreamIndex++;
        } while (vertexStreamNum2 != 0);
    }
    if (streamNum > 0) {
        s32 resetDest = (s32)((u8*)resetCommand + resetPos * 4);
        s32 resetIndex = 0;
        s32 resetLeft = streamNum;
        do {
            field<s32>(resetDest, 0x8) = 0;
            field<s32>(resetDest, 0x4) = (s32)(s32)0x803F0232;
            field<s32>(resetDest, 0x0) = resetIndex;
            field<s32>(resetDest, 0xC) = 0;
            field<s32>(resetDest, 0x10) = 0;
            field<s32>(resetDest, 0x14) = 0;
            resetLeft--;
            resetIndex++;
            resetDest += 0x18;
        } while (resetLeft != 0);
        resetPos = resetPos + streamNum * 6;
    }
    mResetCommandSize = resetPos << 2;
    nw::gfx::ResTransformNode* resource = particleSet->mResource;
    if (!resource || (0x40000001 & ~resource->mTypeInfo) != 0) resource = NULL;
    void* drawCommand = mDrawCommand;
    s32 z = bits(resource->mRotate.z);
    s32 billboardType = field<s32>(z == 0 ? NULL : (u8*)resource + z + 0x44, 0x0);
    if (billboardType == (s32)(s32)0x80000000) {
        streamIndex = 0;
    } else if (billboardType == 0x10000000) {
        streamIndex = 5;
    } else if (billboardType == 0x20000000) {
        streamIndex = 3;
    } else if (billboardType == 0x40000000) {
        streamIndex = 8;
    }
    work[10] = 0xF022F;
    s32 secondHeader = (0x10245 >> 0xF) + 0xF022F;
    work[9] = secondHeader;
    field<s32>(drawCommand, 0x8) = 0;
    field<s32>(drawCommand, 0x0) = 0x7FFF0000 | streamIndex << 1;
    field<s32>(drawCommand, 0x4) = (s32)(s32)0x804F02B0;
    field<s32>(drawCommand, 0xC) = 0;
    field<s32>(drawCommand, 0x10) = 0;
    field<s32>(drawCommand, 0x14) = 0;
    field<s32>(drawCommand, 0x18) = 0;
    field<s32>(drawCommand, 0x1C) = 0x20229;
    field<s32>(drawCommand, 0x20) = 0;
    field<s32>(drawCommand, 0x24) = 0x20253;
    field<s32>(drawCommand, 0x28) = 0x300;
    field<s32>(drawCommand, 0x30) = 1;
    field<s32>(drawCommand, 0x34) = 0xF025F;
    field<s32>(drawCommand, 0x2C) = 0x2025E;
    field<s32>(drawCommand, 0x38) = 0;
    field<s32>(drawCommand, 0x3C) = 0x10245;
    field<s32>(drawCommand, 0x40) = 1;
    s32 firstHeader = work[10];
    field<s32>(drawCommand, 0x4C) = 0x10245;
    field<s32>(drawCommand, 0x48) = 1;
    field<s32>(drawCommand, 0x44) = firstHeader;
    field<s32>(drawCommand, 0x50) = 1;
    field<s32>(drawCommand, 0x54) = work[9];
    field<s32>(drawCommand, 0x58) = 0;
    field<s32>(drawCommand, 0x5C) = 0x8025E;
    field<s32>(drawCommand, 0x60) = 0;
    field<s32>(drawCommand, 0x64) = 0x8025E;
    field<s32>(drawCommand, 0x68) = 1;
    field<s32>(drawCommand, 0x6C) = secondHeader - 0x120;
    field<s32>(drawCommand, 0x70) = 1;
    field<s32>(drawCommand, 0x74) = secondHeader - 0x120 & ~(0x10245 >> 6);
    mDrawCommandSize = 0x78;
}

void nw::gfx::ParticleShape::getMemorySize(nw::os::MemorySizeCalculator* calculator)
{
    s32 alignment = calculator->mAlignment;
    calculator->mAlignment = 32;
    s32 maxAlignment = calculator->mMaxAlignment;
    if ((u32)maxAlignment < 32) maxAlignment = 32;
    calculator->mMaxAlignment = maxAlignment;
    u32 size = calculator->mSize;
    calculator->mAlignment = alignment;
    calculator->mSize = (s32)((s32)size + 0x1F & ~0x1F) + 0x860;
    s32 maxAlignment2 = calculator->mMaxAlignment;
    if ((u32)maxAlignment2 >= (u32)alignment) alignment = maxAlignment2;
    calculator->mMaxAlignment = alignment;
}

void nw::gfx::ParticleShape::getDeviceMemorySize(nw::os::MemorySizeCalculator* calculator, s32 capacity)
{
    s32 indexBufferSize = (capacity << 1) + 16;
    s32 alignment = calculator->mAlignment;
    s32 deviceBufferSize = ((((u32)alignment < 32 ? 32 - alignment : 0) + 0x1F & ~0x1F) + indexBufferSize + 0x1F & ~0x1F) + indexBufferSize;
    calculator->mAlignment = 32;
    s32 maxAlignment = calculator->mMaxAlignment;
    if ((u32)maxAlignment < 32) maxAlignment = 32;
    calculator->mMaxAlignment = maxAlignment;
    u32 size = calculator->mSize;
    calculator->mAlignment = alignment;
    calculator->mSize = ((s32)size + 0x1F & ~0x1F) + deviceBufferSize;
    s32 maxAlignment2 = calculator->mMaxAlignment;
    if ((u32)maxAlignment2 >= (u32)alignment) alignment = maxAlignment2;
    calculator->mMaxAlignment = alignment;
}

nw::gfx::ParticleShape* nw::gfx::ParticleShape::create(nw::gfx::ResParticleShape* resource, s32 capacity, nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator)
{
    nw::gfx::ResParticleShape* resParticleShape = resource && (0x10000002 & ~resource->mTypeInfo) == 0 ? resource : NULL;
    s32 indexBufferSize = (capacity << 1) + 16;
    s32 deviceBuffer = vcall<s32>(deviceAllocator, 0x8, ((capacity << 1) + 0x2F & ~0x1F) + indexBufferSize, 32);
    s32 devicePos = deviceBuffer;
    if (devicePos != 0) {
        s32 shape = vcall<s32>(allocator, 0x8, 0x860, 32);
        if (shape != 0) {
            field<s32>(shape, 0x0) = (s32)data_003D8188;
            field<s32>(shape, 0x4) = (s32)allocator;
            field<s32>(shape, 0x8) = (s32)resParticleShape;
            s32 i = 0;
            field<s32>(shape, 0x2C) = capacity;
            field<u8>(shape, 0x30) = 0;
            field<s32>(shape, 0x34) = 0;
            field<s32>(shape, 0x208) = (s32)deviceAllocator;
            field<s32>(shape, 0x20C) = devicePos;
            field<s32>(shape, 0x1F8) = 0;
            field<s32>(shape, 0x1FC) = 0;
            field<s32>(shape, 0x200) = 0;
            field<s32>(shape, 0x204) = 0;
            do {
                s32 streamWordNum = i * 7;
                i++;
                s32 streamBase = shape + (streamWordNum << 2);
                field<s32>(streamBase, 0x44) = 0;
                field<s32>(streamBase, 0x4C) = 0;
                field<s32>(streamBase, 0x48) = 0;
                field<s32>(streamBase, 0x50) = 0;
            } while (i < 16);
            field<s32>(shape, 0xC) = 0;
            field<s32>(shape, 0x14) = 0;
            field<s32>(shape, 0x10) = 0;
            field<s32>(shape, 0x18) = 0;
            field<s32>(shape, 0x1C) = 0;
            field<s32>(shape, 0x20) = 0;
            field<s32>(shape, 0x24) = 0;
            field<s32>(shape, 0x28) = 0;
            s32 commandPos = shape + 0x210;
            s32 j = 0;
            do {
                s32 indexBuffer = devicePos + 0x1F & ~0x1F;
                s32 indexSide = shape + (j << 2);
                devicePos = indexBuffer + indexBufferSize;
                field<s32>(indexSide, 0x1F8) = indexBuffer;
                s32 vramBase = nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000));
                j++;
                field<s32>(indexSide, 0x200) = nngxGetPhysicalAddr((void*)field<s32>(indexSide, 0x1F8)) - vramBase;
            } while (j < 2);
            s32 k = 0;
            do {
                s32 commandSide = shape + (k << 2);
                s32 vertexCommand = commandPos + 0x1F & ~0x1F;
                k++;
                commandPos = vertexCommand + 0x220;
                field<s32>(commandSide, 0xC) = vertexCommand;
            } while (k < 2);
            s32 resetCommand = commandPos + 0x1F & ~0x1F;
            field<s32>(shape, 0x1C) = resetCommand;
            field<s32>(shape, 0x24) = resetCommand + 0x19F & ~0x1F;
            return (nw::gfx::ParticleShape*)shape;
        }
        vcall<void>(deviceAllocator, 0xC, devicePos);
        deviceBuffer = 0;
    }
    return (nw::gfx::ParticleShape*)deviceBuffer;
}

void nw::gfx::ParticleCollection::getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleCollection* resource)
{
    s32 isUsageSet[4];
    s32 streamEntry;
    s32 isEnd;
    s32 capacity = resource->mCapacity;
    field<s32>(isUsageSet, 0x0) = 0;
    field<s32>(isUsageSet, 0x4) = 0;
    field<s32>(isUsageSet, 0x8) = 0;
    field<s32>(isUsageSet, 0xC) = 0;
    field<u8>(isUsageSet, 0xD) = 1;
    field<u8>(isUsageSet, 0xE) = 1;
    s32 memorySize = (((capacity << 1) + 0x1DB & ~3) + 7 & ~7) + (capacity << 2) + 0x28;
    field<u8>(isUsageSet, 0xF) = 1;
    s32 streamsOffset = resource->mStreamsOffset;
    if (streamsOffset != 0) streamEntry = (s32)((u8*)resource + streamsOffset + 0x8);
    s32 streamNum = resource->mStreamNum;
    if (streamsOffset == 0) streamEntry = 0;
    s32 streamsEnd = streamEntry + (streamNum << 2);
    s32 isEmpty = streamEntry != streamsEnd ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        do {
            s32 streamOffset = field<s32>(streamEntry, 0x0);
            s32 usage = field<s32>(streamOffset == 0 ? 0 : streamOffset + streamEntry, 0x4);
            s32 sameStreamOffset = field<s32>(streamEntry, 0x0);
            s32 stream = sameStreamOffset == 0 ? 0 : sameStreamOffset + streamEntry;
            if (field<s32>(stream, 0x0) != 0x40000000) {
                switch (usage) {
                case 10: case 11:
                    memorySize = (memorySize + 7 & ~7) + (capacity << 2) + 0x28;
                    break;
                case 12:
                    memorySize = (memorySize + 7 & ~7) + capacity * 0xC + 0x68;
                    break;
                case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: default:
                    break;
                }
            } else {
                switch (usage) {
                case 0: case 1: case 2: case 3: case 8:
                    memorySize = nw::gfx::ParticleShape::addParameterSize(0x1406, 3, memorySize);
                    break;
                case 4: case 7:
                    memorySize = nw::gfx::ParticleShape::addParameterSize(0x1406, 1, memorySize);
                    break;
                case 5: case 6:
                    memorySize = nw::gfx::ParticleShape::addParameterSize(0x1406, 2, memorySize);
                    break;
                case 10: case 11:
                    memorySize = (memorySize + 3 & ~3) + 4;
                    break;
                case 9: default:
                    break;
                }
            }
            streamEntry += 4;
            isEnd = streamEntry != streamsEnd ? 0 : 1;
            field<u8>(isUsageSet, usage) = 1;
        } while ((isEnd ^ 1) != 0);
    }
    for (s32 i = 0; i < 16; i++) {
        if (field<u8>(isUsageSet, i) == 0) {
            switch (i) {
            case 0: case 1: case 2: case 3: case 8:
                memorySize = nw::gfx::ParticleShape::addParameterSize(0x1406, 3, memorySize);
                break;
            case 4: case 7:
                memorySize = nw::gfx::ParticleShape::addParameterSize(0x1406, 1, memorySize);
                break;
            case 5: case 6:
                memorySize = nw::gfx::ParticleShape::addParameterSize(0x1406, 2, memorySize);
                break;
            default:
                break;
            }
            field<u8>(isUsageSet, i) = 0;
        }
    }
    s32 alignment = calculator->mAlignment;
    calculator->mAlignment = 32;
    s32 maxAlignment = calculator->mMaxAlignment;
    if ((u32)maxAlignment < 32) maxAlignment = 32;
    calculator->mMaxAlignment = maxAlignment;
    u32 size = calculator->mSize;
    calculator->mAlignment = alignment;
    s32 newSize = memorySize + ((s32)size + 0x1F & ~0x1F);
    if ((u32)maxAlignment < (u32)alignment) maxAlignment = alignment;
    calculator->mSize = newSize;
    calculator->mMaxAlignment = maxAlignment;
}

void nw::gfx::ParticleCollection::getDeviceMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleSet* resParticleSet)
{
    s32 streamEntry;
    s32 isEnd;
    s32 particleCollectionOffset = resParticleSet->mParticleCollectionOffset;
    s32 resCollection = (s32)(particleCollectionOffset == 0 ? NULL : (u8*)resParticleSet + particleCollectionOffset + 0x30);
    s32 deviceMemorySize = 0;
    s32 streamsOffset = field<s32>(resCollection, 0x8);
    s32 zero_ = deviceMemorySize;
    s32 capacity = field<s32>(resCollection, 0x0);
    if (streamsOffset != 0) streamEntry = streamsOffset + resCollection + 8;
    s32 streamNum = field<s32>(resCollection, 0x4);
    if (streamsOffset == 0) streamEntry = zero_;
    s32 streamsEnd = streamEntry + (streamNum << 2);
    s32 isEmpty = streamEntry != streamsEnd ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        do {
            s32 streamOffset = field<s32>(streamEntry, 0x0);
            s32 usage = field<s32>(streamOffset == 0 ? zero_ : streamOffset + streamEntry, 0x4);
            s32 sameStreamOffset = field<s32>(streamEntry, 0x0);
            s32 stream = sameStreamOffset == 0 ? zero_ : sameStreamOffset + streamEntry;
            if (field<s32>(stream, 0x0) != 0x40000000) {
                switch (usage) {
                case 0: case 1: case 2: case 3: case 8:
                    deviceMemorySize = nw::gfx::ParticleShape::addParticleStreamSize(0x1406, 3, capacity, deviceMemorySize);
                    break;
                case 4: case 7:
                    deviceMemorySize = nw::gfx::ParticleShape::addParticleStreamSize(0x1406, 1, capacity, deviceMemorySize);
                    break;
                case 5: case 6:
                    deviceMemorySize = nw::gfx::ParticleShape::addParticleStreamSize(0x1406, 2, capacity, deviceMemorySize);
                    break;
                default:
                    break;
                }
            }
            streamEntry += 4;
            isEnd = streamEntry != streamsEnd ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
    s32 alignment = calculator->mAlignment;
    calculator->mAlignment = 32;
    s32 maxAlignment = calculator->mMaxAlignment;
    if ((u32)maxAlignment < 32) maxAlignment = 32;
    calculator->mMaxAlignment = maxAlignment;
    u32 size = calculator->mSize;
    calculator->mAlignment = alignment;
    s32 newSize = ((s32)size + 0x1F & ~0x1F) + deviceMemorySize;
    if ((u32)maxAlignment < (u32)alignment) maxAlignment = alignment;
    calculator->mSize = newSize;
    calculator->mMaxAlignment = maxAlignment;
}

// Puts all the particles on the list of the free ones.
void nw::gfx::ParticleCollection::clear()
{
    void* indexBuffer;
    s32 capacity = mCapacity;
    mParticleNum = 0;
    mMinIndex = -1;
    mMaxIndex = 0;
    for (s32 side = 0; side < 2; side++) {
        s32 bufferIndex = (u8)side;
        if (!mIsPerParticle[13]) {
            indexBuffer = NULL;
        } else {
            if (mIsBufferSwapped) bufferIndex = (u8)(1 - bufferIndex);
            indexBuffer = mStreamBuffers[bufferIndex + 26];
        }
        __aeabi_memset(indexBuffer, capacity << 1, 0xFF);
    }
    s32 freeList = 0;
    if (mIsPerParticle[14]) {
        if (mIsBufferSwapped) freeList = 1;
        freeList = (s32)mStreamBuffers[freeList + 28];
    }
    if (capacity > 0) {
        freeList -= 2;
        s32 writtenNum = 0;
        if ((capacity - 1 & 1) == 0) {
            writtenNum = 1;
            field<u16>(freeList, 0x2) = capacity - 1;
            freeList += 2;
        }
        s32 pairNum = capacity >> 1;
        if (pairNum != 0) {
            do {
                s32 particleIndex = capacity - writtenNum - 1;
                field<u16>(freeList, 0x2) = particleIndex;
                pairNum--;
                writtenNum += 2;
                field<u16>(freeList, 0x4) = particleIndex - 1;
                freeList += 4;
            } while (pairNum != 0);
        }
    }
}

nw::gfx::ParticleCollection* nw::gfx::ParticleCollection::create(nw::gfx::ParticleSet* particleSet, nw::gfx::ResParticleCollection* resource, nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator, nw::gfx::ParticleShape* shape)
{
    s32 ones2[4];
    s32 zeros[4];
    u8* memoryPos;
    u8* devicePos;
    s32 work[8];
    s32 isSizeEntriesEnd;
    nw::gfx::ParticleStream* particleStream;
    s32 singleValueOffset;
    s32 sameSingleValueOffset;
    s32 floatValueOffset;
    nw::gfx::ParticleVertexStream* particleVertexStream5;
    s32 vectorValueOffset;
    nw::gfx::ParticleVertexStream* particleVertexStream4;
    s32 pairValueOffset;
    nw::gfx::ParticleVertexStream* particleVertexStream6;
    s32 floatBufferSize;
    s32 floatStreamBuffers;
    s32 floatStream;
    void* floatBuffer;
    void* buffer2;
    s32 vectorBufferSize;
    void* vectorBuffer;
    nw::gfx::ParticleVertexStream* particleVertexStream2;
    s32 v37;
    nw::gfx::ParticleVertexStream* particleVertexStream;
    s32 v35;
    nw::gfx::ParticleVertexStream* particleVertexStream3;
    s32 v39;
    s32 isStreamEntriesEnd;
    nw::gfx::ParticleVertexStream* particleVertexStream9;
    nw::gfx::ParticleVertexStream* particleVertexStream12;
    nw::gfx::ParticleVertexStream* particleVertexStream7;
    nw::gfx::ParticleVertexStream* particleVertexStream8;
    nw::gfx::ParticleVertexStream* particleVertexStream10;
    nw::gfx::ParticleVertexStream* particleVertexStream11;
    s32 capacity = resource->mCapacity;
    field<s32>(work, 0x10) = 0;
    field<s32>(work, 0x0) = 0;
    field<s32>(work, 0x4) = 0;
    field<s32>(work, 0x8) = 0;
    field<s32>(work, 0xC) = 0;
    s32 freeListSize = (capacity << 1) + 0x18;
    field<s32>(work, 0x1C) = freeListSize;
    s32 floatStreamSize = (capacity << 2) + 0x28;
    field<u8>(work, 0xD) = 1;
    field<u8>(work, 0xE) = 1;
    s32 memorySize = ((freeListSize + 0x1C3 & ~3) + 7 & ~7) + floatStreamSize;
    field<s32>(work, 0x18) = floatStreamSize;
    field<u8>(work, 0xF) = 1;
    s32 streamsOffset = resource->mStreamsOffset;
    s32 sizeEntry = (s32)(streamsOffset == 0 ? NULL : (u8*)resource + streamsOffset + 0x8);
    s32 sizeEntriesEnd = sizeEntry + (resource->mStreamNum << 2);
    s32 isEmpty = sizeEntry != sizeEntriesEnd ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        do {
            s32 sizeStreamOffset = field<s32>(sizeEntry, 0x0);
            s32 sizeUsage = field<s32>(sizeStreamOffset == 0 ? 0 : sizeStreamOffset + sizeEntry, 0x4);
            s32 sameSizeStreamOffset = field<s32>(sizeEntry, 0x0);
            s32 sizeStream = sameSizeStreamOffset == 0 ? 0 : sameSizeStreamOffset + sizeEntry;
            if (field<s32>(sizeStream, 0x0) != 0x40000000) {
                switch (sizeUsage) {
                case 0: case 1: case 2: case 3: case 8:
                    field<s32>(work, 0x10) = nw::gfx::ParticleShape::addParticleStreamSize(0x1406, 3, capacity, field<s32>(work, 0x10));
                    break;
                case 4: case 7:
                    field<s32>(work, 0x10) = nw::gfx::ParticleShape::addParticleStreamSize(0x1406, 1, capacity, field<s32>(work, 0x10));
                    break;
                case 5: case 6:
                    field<s32>(work, 0x10) = nw::gfx::ParticleShape::addParticleStreamSize(0x1406, 2, capacity, field<s32>(work, 0x10));
                    break;
                case 10: case 11:
                    memorySize = (memorySize + 7 & ~7) + field<s32>(work, 0x18);
                    break;
                case 12:
                    memorySize = (memorySize + 7 & ~7) + capacity * 0xC + 0x68;
                    break;
                case 9: default:
                    break;
                }
            } else {
                switch (sizeUsage) {
                case 0: case 1: case 2: case 3: case 8:
                    memorySize = nw::gfx::ParticleShape::addParameterSize(0x1406, 3, memorySize);
                    break;
                case 4: case 7:
                    memorySize = nw::gfx::ParticleShape::addParameterSize(0x1406, 1, memorySize);
                    break;
                case 5: case 6:
                    memorySize = nw::gfx::ParticleShape::addParameterSize(0x1406, 2, memorySize);
                    break;
                case 10: case 11:
                    memorySize = (memorySize + 3 & ~3) + 4;
                    break;
                case 9: default:
                    break;
                }
            }
            sizeEntry += 4;
            isSizeEntriesEnd = sizeEntry != sizeEntriesEnd ? 0 : 1;
            field<u8>(work, sizeUsage) = 1;
        } while ((isSizeEntriesEnd ^ 1) != 0);
    }
    for (s32 i = 0; i < 16; i++) {
        if (field<u8>(work, i) == 0) {
            switch (i) {
            case 0: case 1: case 2: case 3: case 8:
                memorySize = nw::gfx::ParticleShape::addParameterSize(0x1406, 3, memorySize);
                break;
            case 4: case 7:
                memorySize = nw::gfx::ParticleShape::addParameterSize(0x1406, 1, memorySize);
                break;
            case 5: case 6:
                memorySize = nw::gfx::ParticleShape::addParameterSize(0x1406, 2, memorySize);
                break;
            default:
                break;
            }
            field<u8>(work, i) = 0;
        }
    }
    devicePos = NULL;
    if (field<s32>(work, 0x10) > 0) {
        s32 deviceMemory = vcall<s32>(deviceAllocator, 0x8, field<s32>(work, 0x10), 32);
        devicePos = (u8*)deviceMemory;
        if (deviceMemory == 0) return NULL;
    }
    nw::gfx::ParticleCollection* particleCollection = (nw::gfx::ParticleCollection*)vcall<s32>(allocator, 0x8, memorySize, 32);
    memoryPos = (u8*)particleCollection;
    if (particleCollection) {
        s32 deviceBuffer = (s32)devicePos;
        particleCollection->mAllocator = allocator;
        field<s32>(particleCollection, 0x0) = (s32)data_003D8384;
        particleCollection->mIsBufferSwapped = false;
        particleCollection->mMinIndex = 0;
        particleCollection->mMaxIndex = 0;
        particleCollection->mResource = resource;
        particleCollection->mShape = NULL;
        particleCollection->mParticleSet = NULL;
        particleCollection->mDeviceAllocator = deviceAllocator;
        particleCollection->mDeviceBuffer = (void*)deviceBuffer;
        s32 j = 0;
        field<s32>(particleCollection, 0x1BC) = 0;
        do {
            s32 streamBase = (s32)((u8*)particleCollection + j * 12);
            field<s32>(streamBase, 0x8) = -1;
            field<s32>(streamBase, 0x10) = 0;
            particleCollection->mStreamStrides[j] = 0;
            particleCollection->mIsPerParticle[j] = false;
            s32 bufferBase = (s32)((u8*)particleCollection + j * 8);
            j++;
            field<s32>(bufferBase, 0xE4) = 0;
            field<s32>(bufferBase, 0xE8) = 0;
        } while (j < 16);
        s32 dataPos = (s32)&memoryPos[451] & ~3;
        memoryPos = (u8*)dataPos;
        particleCollection->mCapacity = capacity;
        particleCollection->mShape = shape;
        particleCollection->mIsPerParticle[13] = true;
        particleCollection->mStreamBuffers[26] = shape->mIndices[(shape->mIsBufferSwapped ? 1 : 0)];
        particleCollection->mStreamStrides[13] = 2;
        particleCollection->mStreamBuffers[27] = shape->mIndices[(shape->mIsBufferSwapped ? 0 : 1)];
        s32 freeListBytes = field<s32>(work, 0x1C);
        void* freeList = (void*)(dataPos + 7 & ~7);
        field<u8>(work, 0xD) = 1;
        memoryPos = (u8*)((u8*)freeList + freeListBytes);
        __aeabi_memclr(freeList, freeListBytes);
        particleCollection->mStreams[14].mUsage = 0xE;
        particleCollection->mStreams[14].mIsPerParticle = true;
        particleCollection->mStreams[14].mBuffer = freeList;
        particleCollection->mIsPerParticle[14] = true;
        particleCollection->mStreamBuffers[28] = particleCollection->mStreams[14].mBuffer;
        particleCollection->mStreamStrides[14] = 2;
        s32 streamEntry = 0xF;
        particleCollection->mStreamBuffers[29] = particleCollection->mStreams[14].mBuffer;
        field<u8>(work, 0xE) = 1;
        s32 usage15Size = field<s32>(work, 0x18);
        void* usage15Buffer = (void*)((s32)&memoryPos[7] & ~7);
        memoryPos = (u8*)((u8*)usage15Buffer + usage15Size);
        __aeabi_memclr(usage15Buffer, usage15Size);
        particleCollection->mStreams[15].mUsage = streamEntry;
        particleCollection->mStreams[15].mIsPerParticle = true;
        particleCollection->mStreams[15].mBuffer = usage15Buffer;
        particleCollection->mIsPerParticle[15] = true;
        void* buffer = particleCollection->mStreams[15].mBuffer;
        particleCollection->mStreamStrides[15] = 2;
        particleCollection->mStreamBuffers[30] = buffer;
        particleCollection->mStreamBuffers[31] = particleCollection->mStreams[15].mBuffer;
        field<u8>(work, 0xF) = 1;
        s32 streamsOffset2 = resource->mStreamsOffset;
        if (streamsOffset2 != 0) streamEntry = (s32)((u8*)resource + streamsOffset2 + 0x8);
        s32 streamNum = resource->mStreamNum;
        if (streamsOffset2 == 0) streamEntry = 0;
        s32 streamEntriesEnd = streamEntry + (streamNum << 2);
        s32 hasNoStream = streamEntry != streamEntriesEnd ? 0 : 1;
        if ((hasNoStream ^ 1) != 0) {
            field<s32>(work, 0x14) = streamEntriesEnd;
            do {
                s32 streamOffset = field<s32>(streamEntry, 0x0);
                s32 usage = field<s32>(streamOffset == 0 ? 0 : streamOffset + streamEntry, 0x4);
                s32 sameStreamOffset = field<s32>(streamEntry, 0x0);
                s32 stream = sameStreamOffset == 0 ? 0 : sameStreamOffset + streamEntry;
                if (field<s32>(stream, 0x0) != 0x40000000) {
                    switch (usage) {
                    case 0: case 1: case 2: case 3: case 8:
                        particleVertexStream = shape->addParticleStream(usage, 0x1406, 3, capacity, &devicePos);
                        v35 = (s32)((u8*)particleCollection + usage * 8);
                        field<s32>(v35, 0xE4) = (s32)particleVertexStream->mBuffers[0];
                        field<s32>(v35, 0xE8) = (s32)particleVertexStream->mBuffers[1];
                        particleCollection->mStreamStrides[usage] = 0xC;
                        break;
                    case 4: case 7:
                        particleVertexStream2 = shape->addParticleStream(usage, 0x1406, 1, capacity, &devicePos);
                        v37 = (s32)((u8*)particleCollection + usage * 8);
                        field<s32>(v37, 0xE4) = (s32)particleVertexStream2->mBuffers[0];
                        field<s32>(v37, 0xE8) = (s32)particleVertexStream2->mBuffers[1];
                        particleCollection->mStreamStrides[usage] = 4;
                        break;
                    case 5: case 6:
                        particleVertexStream3 = shape->addParticleStream(usage, 0x1406, 2, capacity, &devicePos);
                        v39 = (s32)((u8*)particleCollection + usage * 8);
                        field<s32>(v39, 0xE4) = (s32)particleVertexStream3->mBuffers[0];
                        field<s32>(v39, 0xE8) = (s32)particleVertexStream3->mBuffers[1];
                        particleCollection->mStreamStrides[usage] = 8;
                        break;
                    case 10: case 11:
                        floatBufferSize = field<s32>(work, 0x18);
                        floatStream = (s32)((u8*)particleCollection + usage * 12);
                        floatBuffer = (void*)((s32)&memoryPos[7] & ~7);
                        memoryPos = (u8*)((u8*)floatBuffer + floatBufferSize);
                        __aeabi_memclr(floatBuffer, floatBufferSize);
                        field<s32>(floatStream, 0x8) = usage;
                        field<u8>(floatStream, 0xC) = 1;
                        floatStreamBuffers = (s32)((u8*)particleCollection + usage * 8);
                        field<s32>(floatStream, 0x10) = (s32)floatBuffer;
                        field<s32>(floatStreamBuffers, 0xE4) = (s32)floatBuffer;
                        field<s32>(floatStreamBuffers, 0xE8) = field<s32>(floatStream, 0x10);
                        particleCollection->mStreamStrides[usage] = 4;
                        break;
                    case 12:
                        vectorBufferSize = capacity * 0xC + 0x68;
                        vectorBuffer = (void*)((s32)&memoryPos[7] & ~7);
                        memoryPos = (u8*)((u8*)vectorBuffer + vectorBufferSize);
                        __aeabi_memclr(vectorBuffer, vectorBufferSize);
                        particleCollection->mStreams[12].mUsage = usage;
                        particleCollection->mStreams[12].mIsPerParticle = true;
                        particleCollection->mStreams[12].mBuffer = vectorBuffer;
                        particleCollection->mStreamBuffers[24] = vectorBuffer;
                        buffer2 = particleCollection->mStreams[12].mBuffer;
                        particleCollection->mStreamStrides[12] = 0xC;
                        particleCollection->mStreamBuffers[25] = buffer2;
                        break;
                    case 9: default:
                        break;
                    }
                    particleCollection->mIsPerParticle[usage] = true;
                    field<u8>(work, usage) = 1;
                } else {
                    s32 parameterOffset = field<s32>(streamEntry, 0x0);
                    void* parameterBuffer = NULL;
                    s32 parameter = parameterOffset == 0 ? 0 : parameterOffset + streamEntry;
                    switch (usage) {
                    case 0: case 1: case 2: case 3: case 8:
                        vectorValueOffset = field<s32>(parameter, 0x10);
                        particleVertexStream4 = shape->addParameter(usage, 0x1406, 3, vectorValueOffset != 0 ? (void*)(vectorValueOffset + parameter + 16) : NULL, &memoryPos);
                        parameterBuffer = particleVertexStream4->mBuffers[0];
                        break;
                    case 4: case 7:
                        floatValueOffset = field<s32>(parameter, 0x10);
                        particleVertexStream5 = shape->addParameter(usage, 0x1406, 1, floatValueOffset != 0 ? (void*)(floatValueOffset + parameter + 16) : NULL, &memoryPos);
                        parameterBuffer = particleVertexStream5->mBuffers[0];
                        break;
                    case 5: case 6:
                        pairValueOffset = field<s32>(parameter, 0x10);
                        particleVertexStream6 = shape->addParameter(usage, 0x1406, 2, pairValueOffset != 0 ? (void*)(pairValueOffset + parameter + 16) : NULL, &memoryPos);
                        parameterBuffer = particleVertexStream6->mBuffers[0];
                        break;
                    case 10: case 11:
                        particleStream = &particleCollection->mStreams[usage];
                        parameterBuffer = (void*)((s32)&memoryPos[3] & ~3);
                        memoryPos = (u8*)((u8*)parameterBuffer + 0x4);
                        singleValueOffset = field<s32>(parameter, 0x10);
                        memcpy(parameterBuffer, singleValueOffset != 0 ? (void*)(singleValueOffset + parameter + 16) : NULL, 4);
                        particleStream->mUsage = usage;
                        particleStream->mIsPerParticle = false;
                        particleStream->mBuffer = parameterBuffer;
                        sameSingleValueOffset = field<s32>(parameter, 0x10);
                        field<f32>(parameterBuffer, 0x0) = field<f32>(sameSingleValueOffset != 0 ? sameSingleValueOffset + parameter + 16 : 0, 0x0);
                        break;
                    case 9: default:
                        break;
                    }
                    field<u8>(work, usage) = 1;
                    particleCollection->mIsPerParticle[usage] = false;
                    s32 parameterBuffers = (s32)((u8*)particleCollection + usage * 8);
                    field<s32>(parameterBuffers, 0xE4) = (s32)parameterBuffer;
                    field<s32>(parameterBuffers, 0xE8) = (s32)parameterBuffer;
                    particleCollection->mStreamStrides[usage] = 0;
                }
                streamEntry += 4;
                isStreamEntriesEnd = streamEntry != field<s32>(work, 0x14) ? 0 : 1;
            } while ((isStreamEntriesEnd ^ 1) != 0);
        }
        for (s32 k = 0; k < 16; k++) {
            if (field<u8>(work, k) == 0) {
                field<s32>(zeros, 0x0) = 0;
                field<s32>(zeros, 0x4) = 0;
                field<s32>(zeros, 0x8) = 0;
                field<s32>(zeros, 0xC) = 0;
                copy<4>(ones2, (void*)sDefaultParticleParameterOne);
                void* defaultBuffer = NULL;
                switch (k) {
                case 0: case 2:
                    particleVertexStream7 = shape->addParameter(k, 0x1406, 3, zeros, &memoryPos);
                    defaultBuffer = particleVertexStream7->mBuffers[0];
                    break;
                case 1: case 3: case 8:
                    particleVertexStream8 = shape->addParameter(k, 0x1406, 3, ones2, &memoryPos);
                    defaultBuffer = particleVertexStream8->mBuffers[0];
                    break;
                case 4:
                    particleVertexStream9 = shape->addParameter(k, 0x1406, 1, ones2, &memoryPos);
                    defaultBuffer = particleVertexStream9->mBuffers[0];
                    break;
                case 5:
                    particleVertexStream10 = shape->addParameter(k, 0x1406, 2, zeros, &memoryPos);
                    defaultBuffer = particleVertexStream10->mBuffers[0];
                    break;
                case 6:
                    particleVertexStream11 = shape->addParameter(k, 0x1406, 2, ones2, &memoryPos);
                    defaultBuffer = particleVertexStream11->mBuffers[0];
                    break;
                case 7:
                    particleVertexStream12 = shape->addParameter(k, 0x1406, 1, zeros, &memoryPos);
                    defaultBuffer = particleVertexStream12->mBuffers[0];
                    break;
                default:
                    break;
                }
                field<u8>(work, k) = 1;
                particleCollection->mIsPerParticle[k] = false;
                s32 defaultBuffers = (s32)((u8*)particleCollection + k * 8);
                field<s32>(defaultBuffers, 0xE4) = (s32)defaultBuffer;
                field<s32>(defaultBuffers, 0xE8) = (s32)defaultBuffer;
                particleCollection->mStreamStrides[k] = 0;
            }
        }
        particleCollection->clear();
        if (particleSet) {
            if (!particleSet->mParticleCollection) particleSet->mParticleCollection = particleCollection;
            particleCollection->mParticleSet = particleSet;
        }
        return particleCollection;
    }
    s32 unusedDeviceMemory = (s32)devicePos;
    if (unusedDeviceMemory != 0) vcall<void>(deviceAllocator, 0xC, unusedDeviceMemory);
    return NULL;
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::ParticleModel::getRuntimeTypeInfo()
{
    return &sParticleModelTypeInfo;
}
