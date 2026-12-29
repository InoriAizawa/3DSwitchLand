#include "Library/Nw/ResLookAtTargetViewUpdater.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/LookAtTargetViewUpdater.hpp"
#include "Library/Nw/MathTransform.hpp"
#include "Library/Nw/ViewUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

extern u8 data_003D8450[];

nw::gfx::ResLookAtTargetViewUpdater* nw::gfx::LookAtTargetViewUpdater::getResource()
{
    return mResource;
}

nw::gfx::LookAtTargetViewUpdater* nw::gfx::LookAtTargetViewUpdater::createDynamic(nw::os::IAllocator* allocator)
{
    s32 updater = vcall<s32>(allocator, 0x8, 16, 4);
    s32 clearedByte = vcall<s32>(allocator, 0x8, 32, 4);
    s32 resource = clearedByte;
    s32 i = 32;
    do {
        i--;
        field<u8>(clearedByte, 0x0) = 0;
        clearedByte++;
    } while (i != 0);
    s32 v6 = resource;
    if (v6 != 0) {
        field<s32>(resource, 0x0) = 0;
        field<s32>(resource, 0x4) = 0;
        field<s32>(resource, 0x8) = 0;
        field<s32>(resource, 0xC) = 0;
        field<s32>(resource, 0x10) = 0;
        field<s32>(resource, 0x14) = 0;
        field<s32>(resource, 0x18) = 0;
        field<s32>(resource, 0x1C) = 0;
    }
    field<s32>(resource, 0x0) = 0x40000000;
    copy<3>((void*)(resource + 8), (void*)&sDefaultLookAtTarget);
    copy<3>((void*)(resource + 0x14), (void*)&sDefaultLookAtUpward);
    field<s32>(resource, 0x4) = 0;
    if (updater != 0) {
        field<s32>(updater, 0x4) = (s32)allocator;
        field<u8>(updater, 0x8) = 1;
        field<s32>(updater, 0x0) = (s32)data_003D8450;
        field<s32>(updater, 0xC) = resource;
    }
    return (nw::gfx::LookAtTargetViewUpdater*)updater;
}

nw::gfx::LookAtTargetViewUpdater* nw::gfx::LookAtTargetViewUpdater::create(nw::os::IAllocator* allocator, nw::gfx::ResLookAtTargetViewUpdater* resource)
{
    s32 updater = vcall<s32>(allocator, 0x8, 16, 4);
    if (updater != 0) {
        field<s32>(updater, 0x4) = (s32)allocator;
        field<u8>(updater, 0x8) = 0;
        field<s32>(updater, 0x0) = (s32)data_003D8450;
        field<s32>(updater, 0xC) = (s32)resource;
    }
    return (nw::gfx::LookAtTargetViewUpdater*)updater;
}

void nw::gfx::LookAtTargetViewUpdater::update(sead::Matrix34f* viewMatrix, sead::Matrix34f* parentMatrix, sead::Vector3f* position)
{
    nn::math::MTX33 parentRotation;
    sead::Vector3f upward;
    sead::Vector3f target;
    nw::gfx::ResLookAtTargetViewUpdater* resource = mResource;
    u32 flags = resource->mFlags;
    target = resource->mTargetPosition;
    upward = mResource->mUpwardVector;
    if ((s32)(flags & 7) != 0) {
        nw::math::MTX34ToMTX33(&parentRotation, parentMatrix);
        s32 v = (u8)1 & ~flags;
        if (v == 0) nw::math::VEC3Transform(&upward, &parentRotation, &upward);
        s32 v2 = (u8)2 & ~flags;
        if (v2 == 0) nw::math::VEC3Transform(&target, &parentRotation, &target);
        if ((s32)((u8)4 & ~flags) == 0) {
            target.x += position->x;
            target.y += position->y;
            target.z += position->z;
        }
    }
    f32 positionX = position->x;
    f32 positionY = position->y;
    f32 backX = positionX - target.x;
    f32 positionZ = position->z;
    f32 backY = positionY - target.y;
    f32 upwardY = upward.y;
    f32 backZ = positionZ - target.z;
    f32 upwardZ = upward.z;
    f32 upwardX = upward.x;
    f32 inverseBackLength = 1.0f / __builtin_sqrtf(backX * backX + backY * backY + backZ * backZ);
    f32 rightX = upwardY * (backZ * inverseBackLength) - upwardZ * (backY * inverseBackLength);
    f32 rightY = upwardZ * (backX * inverseBackLength) - upwardX * (backZ * inverseBackLength);
    f32 rightZ = upwardX * (backY * inverseBackLength) - upwardY * (backX * inverseBackLength);
    f32 inverseRightLength = 1.0f / __builtin_sqrtf(rightX * rightX + rightY * rightY + rightZ * rightZ);
    viewMatrix->m[0][0] = rightX * inverseRightLength;
    viewMatrix->m[0][1] = rightY * inverseRightLength;
    viewMatrix->m[0][2] = rightZ * inverseRightLength;
    f32 upX = backY * inverseBackLength * (rightZ * inverseRightLength) - backZ * inverseBackLength * (rightY * inverseRightLength);
    f32 upY = backZ * inverseBackLength * (rightX * inverseRightLength) - backX * inverseBackLength * (rightZ * inverseRightLength);
    f32 upZ = backX * inverseBackLength * (rightY * inverseRightLength) - backY * inverseBackLength * (rightX * inverseRightLength);
    viewMatrix->m[1][0] = upX;
    viewMatrix->m[1][1] = upY;
    viewMatrix->m[1][2] = upZ;
    viewMatrix->m[2][0] = backX * inverseBackLength;
    viewMatrix->m[2][1] = backY * inverseBackLength;
    viewMatrix->m[2][2] = backZ * inverseBackLength;
    viewMatrix->m[0][3] = -(positionZ * (rightZ * inverseRightLength) + (positionX * (rightX * inverseRightLength) + positionY * (rightY * inverseRightLength)));
    viewMatrix->m[1][3] = -(positionZ * upZ + (positionX * upX + positionY * upY));
    viewMatrix->m[2][3] = -(positionZ * (backZ * inverseBackLength) + (positionX * (backX * inverseBackLength) + positionY * (backY * inverseBackLength)));
}

nw::gfx::LookAtTargetViewUpdater::~LookAtTargetViewUpdater()
{
    if (mIsResourceOwner) {
        nw::gfx::ResLookAtTargetViewUpdater* resource = mResource;
        if (resource) {
            nw::os::IAllocator* allocator = mAllocator;
            vcall<void>(allocator, 0xC, (s32)resource);
        }
    }
}

nw::gfx::ResLookAtTargetViewUpdater* nw::gfx::LookAtTargetViewUpdater::getConstResource()
{
    return mResource;
}

ViewUpdaterKind nw::gfx::LookAtTargetViewUpdater::getKind()
{
    return cViewUpdaterKind_LookAtTarget;
}
