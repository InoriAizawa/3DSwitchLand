#include "Library/Nw/ResRotateViewUpdater.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/MathTransform.hpp"
#include "Library/Nw/RotateViewUpdater.hpp"
#include "Library/Nw/ViewUpdaterKind.hpp"
#include "Library/Sead/CtrDevice.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003D8360[];

nw::gfx::ResRotateViewUpdater* nw::gfx::RotateViewUpdater::getResource()
{
    return mResource;
}

nw::gfx::RotateViewUpdater* nw::gfx::RotateViewUpdater::create(nw::os::IAllocator* allocator, nw::gfx::ResRotateViewUpdater* resource)
{
    s32 updater = vcall<s32>(allocator, 0x8, 16, 4);
    if (updater != 0) {
        field<s32>(updater, 0x4) = (s32)allocator;
        field<u8>(updater, 0x8) = 0;
        field<s32>(updater, 0x0) = (s32)data_003D8360;
        field<s32>(updater, 0xC) = (s32)resource;
    }
    return (nw::gfx::RotateViewUpdater*)updater;
}

void nw::gfx::RotateViewUpdater::update(sead::Matrix34f* viewMatrix, sead::Matrix34f* parentMatrix, sead::Vector3f* position)
{
    s32 work[64];
    nw::gfx::ResRotateViewUpdater* resource = mResource;
    u32 flags = resource->mFlags;
    field<s32>(work, 0xFC) = 1;
    if ((s32)(field<u8>(work, 0xFC) & ~flags) != 0) {
        f32 indexY = resource->mViewRotate.y * 40.743664f;
        f32 indexZ = resource->mViewRotate.z * 40.743664f;
        nw::math::SinCosFIdx((f32*)((s32)work + 0xF8), (f32*)((s32)work + 0xEC), resource->mViewRotate.x * 40.743664f);
        nw::math::SinCosFIdx((f32*)((s32)work + 0xF4), (f32*)((s32)work + 0xE8), indexY);
        nw::math::SinCosFIdx((f32*)((s32)work + 0xF0), (f32*)((s32)work + 0xE4), indexZ);
        f32 sinX = field<f32>(work, 0xF8);
        f32 sinY = field<f32>(work, 0xF4);
        f32 cosY = field<f32>(work, 0xE8);
        f32 sinZ = field<f32>(work, 0xF0);
        f32 cosZ = field<f32>(work, 0xE4);
        f32 cosX = field<f32>(work, 0xEC);
        f32 firstRowX = sinX * sinY * sinZ + cosY * cosZ;
        f32 firstRowZ = sinX * cosY * sinZ - sinY * cosZ;
        f32 secondRowX = sinX * sinY * cosZ - cosY * sinZ;
        viewMatrix->m[0][0] = firstRowX;
        viewMatrix->m[0][1] = cosX * sinZ;
        viewMatrix->m[0][2] = firstRowZ;
        f32 secondRowZ = sinX * cosY * cosZ + sinY * sinZ;
        viewMatrix->m[0][3] = -(position->z * firstRowZ + (position->x * firstRowX + position->y * (cosX * sinZ)));
        viewMatrix->m[1][0] = secondRowX;
        viewMatrix->m[1][1] = cosX * cosZ;
        viewMatrix->m[1][2] = secondRowZ;
        viewMatrix->m[1][3] = -(position->x * secondRowX + position->y * (cosX * cosZ) + position->z * secondRowZ);
        viewMatrix->m[2][0] = cosX * sinY;
        viewMatrix->m[2][1] = -sinX;
        viewMatrix->m[2][2] = cosX * cosY;
        viewMatrix->m[2][3] = -(position->z * (cosX * cosY) + (position->x * (cosX * sinY) + position->y * -sinX));
        return;
    }
    nw::math::MTX34ToMTX33((nn::math::MTX33*)((s32)work + 0xD8), parentMatrix);
    field<f32>(work, 0xCC) = 0.0f;
    field<f32>(work, 0xD0) = 1.0f;
    field<f32>(work, 0xD4) = 0.0f;
    field<f32>(work, 0xC0) = 0.0f;
    field<f32>(work, 0xC4) = 0.0f;
    field<f32>(work, 0xC8) = -1.0f;
    nw::math::MTX34RotXYZRad((sead::Matrix34f*)((s32)work + 0x60), mResource->mViewRotate.x, 0.0f, 0.0f);
    nw::math::MTX34RotXYZRad((sead::Matrix34f*)((s32)work + 0x30), 0.0f, mResource->mViewRotate.y, 0.0f);
    nw::math::MTX34RotXYZRad((sead::Matrix34f*)work, 0.0f, 0.0f, mResource->mViewRotate.z);
    nn::math::MTX34Mult((sead::Matrix34f*)((s32)work + 0x90), (sead::Matrix34f*)((s32)work + 0x30), (sead::Matrix34f*)((s32)work + 0x60));
    nn::math::MTX34Mult((sead::Matrix34f*)((s32)work + 0x90), (sead::Matrix34f*)((s32)work + 0x90), (sead::Matrix34f*)work);
    nn::math::VEC3Transform((sead::Vector3f*)((s32)work + 0xCC), (sead::Matrix34f*)((s32)work + 0x90), (sead::Vector3f*)((s32)work + 0xCC));
    nw::math::VEC3Transform((sead::Vector3f*)((s32)work + 0xCC), (nn::math::MTX33*)((s32)work + 0xD8), (sead::Vector3f*)((s32)work + 0xCC));
    nn::math::VEC3Transform((sead::Vector3f*)((s32)work + 0xC0), (sead::Matrix34f*)((s32)work + 0x90), (sead::Vector3f*)((s32)work + 0xC0));
    nw::math::VEC3Transform((sead::Vector3f*)((s32)work + 0xC0), (nn::math::MTX33*)((s32)work + 0xD8), (sead::Vector3f*)((s32)work + 0xC0));
    f32 targetX = field<f32>(work, 0xC0) + position->x;
    field<f32>(work, 0xC0) = targetX;
    f32 targetY = field<f32>(work, 0xC4) + position->y;
    field<f32>(work, 0xC4) = targetY;
    f32 targetZ = field<f32>(work, 0xC8) + position->z;
    field<f32>(work, 0xC8) = targetZ;
    f32 positionX = position->x;
    f32 positionY = position->y;
    f32 positionZ = position->z;
    f32 upwardY = field<f32>(work, 0xD0);
    f32 upwardZ = field<f32>(work, 0xD4);
    f32 upwardX = field<f32>(work, 0xCC);
    f32 inverseBackLength = 1.0f / __builtin_sqrtf((positionX - targetX) * (positionX - targetX) + (positionY - targetY) * (positionY - targetY) + (positionZ - targetZ) * (positionZ - targetZ));
    f32 backZ = (positionZ - targetZ) * inverseBackLength;
    f32 backX = (positionX - targetX) * inverseBackLength;
    f32 backY = (positionY - targetY) * inverseBackLength;
    f32 rightX = upwardY * backZ - upwardZ * backY;
    f32 rightY = upwardZ * backX - upwardX * backZ;
    f32 rightZ = upwardX * backY - upwardY * backX;
    f32 inverseRightLength = 1.0f / __builtin_sqrtf(rightX * rightX + rightY * rightY + rightZ * rightZ);
    viewMatrix->m[0][0] = rightX * inverseRightLength;
    viewMatrix->m[0][1] = rightY * inverseRightLength;
    viewMatrix->m[0][2] = rightZ * inverseRightLength;
    f32 upX = backY * (rightZ * inverseRightLength) - backZ * (rightY * inverseRightLength);
    f32 upY = backZ * (rightX * inverseRightLength) - backX * (rightZ * inverseRightLength);
    f32 upZ = backX * (rightY * inverseRightLength) - backY * (rightX * inverseRightLength);
    viewMatrix->m[1][0] = upX;
    viewMatrix->m[1][1] = upY;
    viewMatrix->m[1][2] = upZ;
    viewMatrix->m[2][0] = backX;
    viewMatrix->m[2][1] = backY;
    viewMatrix->m[2][2] = backZ;
    viewMatrix->m[0][3] = -(positionZ * (rightZ * inverseRightLength) + (positionX * (rightX * inverseRightLength) + positionY * (rightY * inverseRightLength)));
    viewMatrix->m[1][3] = -(positionZ * upZ + (positionX * upX + positionY * upY));
    viewMatrix->m[2][3] = -(positionZ * backZ + (positionX * backX + positionY * backY));
}

nw::gfx::RotateViewUpdater::~RotateViewUpdater()
{
    if (mIsResourceOwner) {
        nw::gfx::ResRotateViewUpdater* resource = mResource;
        if (resource) {
            nw::os::IAllocator* allocator = mAllocator;
            vcall<void>(allocator, 0xC, (s32)resource);
        }
    }
}

nw::gfx::ResRotateViewUpdater* nw::gfx::RotateViewUpdater::getConstResource()
{
    return mResource;
}

ViewUpdaterKind nw::gfx::RotateViewUpdater::getKind()
{
    return cViewUpdaterKind_Rotate;
}
