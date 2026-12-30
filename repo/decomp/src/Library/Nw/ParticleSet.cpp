#include "Library/Nw/ParticleSet.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/ParticleCollection.hpp"
#include "Library/Nw/ParticleModel.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::gfx::ParticleSet::ParticleSet(nw::os::IAllocator* allocator, nw::gfx::ResParticleSet* resource, nw::gfx::ParticleSetDescription* description)
{
    mAllocator = allocator;
    mResource = (nw::gfx::ResTransformNode*)resource;
    mChildrenAllocator = NULL;
    mChildrenBegin = NULL;
    mChildrenEnd = NULL;
    mChildrenCapacity = 0;
    mAnimBinding = NULL;
    mIsAnimBindingOwner = true;
    mIsVisible = true;
    field<s32>(this, 0x38) = 3;
    field<s32>(this, 0x34) = 0;
    copy<4>(&mDescription, description);
    mParent = NULL;
    if (resource) mIsVisible = resource->mFlags & 1;
    mParticleCollection = NULL;
    unk50 = 0;
    mInitializerAllocator = NULL;
    mInitializersBegin = NULL;
    mInitializersEnd = NULL;
    mInitializerCapacity = 0;
    mUpdaterAllocator = NULL;
    mUpdatersBegin = NULL;
    mUpdatersEnd = NULL;
    mUpdaterCapacity = 0;
    unk74 = 1.0f;
    unk78 = 1.0f;
    unk7C = 1.0f;
    unk80 = 0.0f;
    unk84 = 0.0f;
    unk88 = 0.0f;
    unk8C = 0;
}

nw::gfx::ParticleSet::~ParticleSet()
{
    s32 v10;
    s32 v14;
    nw::gfx::ParticleInitializer* initializer = mInitializersBegin;
    nw::gfx::ParticleInitializer* initializersEnd = mInitializersEnd;
    while (initializer != initializersEnd) {
        if (initializer->mIsResourceOwner) {
            nw::os::IAllocator* allocator = mAllocator;
            vcall<void>(allocator, 0xC, (s32)initializer->mResource);
            initializer->mResource = NULL;
        }
        initializer = (nw::gfx::ParticleInitializer*)((u8*)initializer + 0x18);
    }
    nw::gfx::ParticleUpdater* updater = mUpdatersBegin;
    nw::gfx::ParticleUpdater* updatersEnd = mUpdatersEnd;
    while (updater != updatersEnd) {
        if (updater->mIsResourceOwner) {
            nw::os::IAllocator* allocator2 = mAllocator;
            vcall<void>(allocator2, 0xC, (s32)updater->mResource);
            updater->mResource = NULL;
        }
        updater = (nw::gfx::ParticleUpdater*)((u8*)updater + 0x1C);
    }
    nw::gfx::ParticleCollection* particleCollection = mParticleCollection;
    if (particleCollection) {
        vcall<void>(particleCollection, 0x0);
        nw::os::IAllocator* allocator3 = particleCollection->mAllocator;
        vcall<void>(allocator3, 0xC, (s32)particleCollection);
        mParticleCollection = NULL;
    }
    nw::gfx::ParticleUpdater* updatersBegin2 = mUpdatersBegin;
    nw::gfx::ParticleUpdater* updatersEnd2 = mUpdatersEnd;
    s32 v9 = (s32)((join(0, (s32)((u8*)updatersEnd2 + -(s32)updatersBegin2)) + (s64)(s32)(s32)0x92492493 * (s32)((u8*)updatersEnd2 + -(s32)updatersBegin2)) >> 32);
    s32 i = 1;
    if ((v9 >> 4) - (v9 >> 0x1F) + 1 > 1) {
        do {
            v10 = (s32)((join(0, (s32)((u8*)updatersEnd2 + -(s32)updatersBegin2)) + (s64)(s32)(s32)0x92492493 * (s32)((u8*)updatersEnd2 + -(s32)updatersBegin2)) >> 32);
            i++;
        } while ((v10 >> 4) - (v10 >> 0x1F) + 1 > i);
    }
    mUpdatersEnd = updatersBegin2;
    nw::os::IAllocator* updaterAllocator = mUpdaterAllocator;
    if (updaterAllocator && updatersBegin2) vcall<void>(updaterAllocator, 0xC, (s32)updatersBegin2);
    nw::gfx::ParticleInitializer* initializersBegin2 = mInitializersBegin;
    nw::gfx::ParticleInitializer* initializersEnd2 = mInitializersEnd;
    s32 j = 1;
    s32 v13 = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)initializersEnd2 + -(s32)initializersBegin2)) >> 32);
    if ((v13 >> 2) - (v13 >> 0x1F) + 1 > 1) {
        do {
            j++;
            v14 = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)initializersEnd2 + -(s32)initializersBegin2)) >> 32);
        } while ((v14 >> 2) - (v14 >> 0x1F) + 1 > j);
    }
    mInitializersEnd = initializersBegin2;
    nw::os::IAllocator* initializerAllocator = mInitializerAllocator;
    if (initializerAllocator && initializersBegin2) vcall<void>(initializerAllocator, 0xC, (s32)initializersBegin2);
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::ParticleSet::getRuntimeTypeInfo()
{
    return &sParticleSetTypeInfo;
}
