#include "Library/Nw/ResAimTargetViewUpdater.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AimTargetViewUpdater.hpp"
#include "Library/Nw/MathTransform.hpp"
#include "Library/Nw/ViewUpdaterKind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003D83A8[];

nw::gfx::ResAimTargetViewUpdater* nw::gfx::AimTargetViewUpdater::getResource()
{
    return mResource;
}

nw::gfx::AimTargetViewUpdater* nw::gfx::AimTargetViewUpdater::create(nw::os::IAllocator* allocator, nw::gfx::ResAimTargetViewUpdater* resource)
{
    s32 updater = vcall<s32>(allocator, 0x8, 16, 4);
    if (updater != 0) {
        field<s32>(updater, 0x4) = (s32)allocator;
        field<u8>(updater, 0x8) = 0;
        field<s32>(updater, 0x0) = (s32)data_003D83A8;
        field<s32>(updater, 0xC) = (s32)resource;
    }
    return (nw::gfx::AimTargetViewUpdater*)updater;
}

void nw::gfx::AimTargetViewUpdater::update(sead::Matrix34f* viewMatrix, sead::Matrix34f* parentMatrix, sead::Vector3f* position)
{
    sead::Vector3f target;
    sead::Vector3f upward;
    f32 cosValue;
    f32 sinValue;
    nn::math::MTX33 parentRotation;
    f32 y;
    nw::gfx::ResAimTargetViewUpdater* resource = mResource;
    sead::Vector3f* targetPosition = &resource->mTargetPosition;
    u32 flags = resource->mFlags;
    if ((s32)(flags & 3) != 0) {
        f32 offsetX = position->x - resource->mTargetPosition.x;
        f32 offsetY = position->y - targetPosition->y;
        f32 offsetZ = position->z - targetPosition->z;
        if (offsetX != 0.0f || offsetZ != 0.0f) {
            nw::math::MTX34ToMTX33(&parentRotation, parentMatrix);
            f32 inverseLength = 1.0f / __builtin_sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ);
            f32 inverseSideLength = 1.0f / __builtin_sqrtf(offsetZ * offsetZ + 0.0f * 0.0f + -offsetX * -offsetX);
            f32 sideY = 0.0f * inverseSideLength;
            f32 sideZ = -offsetX * inverseSideLength;
            nw::math::SinCosFIdx(&sinValue, &cosValue, mResource->mTwist * 40.743664f);
            f32 twistCos = cosValue;
            f32 twistSin = sinValue;
            upward.x = (offsetY * inverseLength * sideZ - offsetZ * inverseLength * sideY) * twistCos - twistSin * (offsetZ * inverseSideLength);
            upward.y = (offsetZ * inverseLength * (offsetZ * inverseSideLength) - offsetX * inverseLength * sideZ) * twistCos;
            upward.z = (offsetX * inverseLength * sideY - offsetY * inverseLength * (offsetZ * inverseSideLength)) * twistCos - twistSin * sideZ;
            target = mResource->mTargetPosition;
            s32 v2 = (u8)1 & ~flags;
            if (v2 == 0) {
                nw::math::VEC3Transform(&target, &parentRotation, &target);
                nw::math::VEC3Transform(&upward, &parentRotation, &upward);
            }
            if ((s32)((u8)2 & ~flags) == 0) {
                target.x += position->x;
                target.y += position->y;
                target.z += position->z;
            }
            f32 positionX = position->x;
            y = position->y;
            f32 backX = positionX - target.x;
            f32 positionZ = position->z;
            f32 backY = y - target.y;
            f32 upwardY = upward.y;
            f32 upwardZ = upward.z;
            f32 backZ = positionZ - target.z;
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
            viewMatrix->m[0][3] = -(positionZ * (rightZ * inverseRightLength) + (positionX * (rightX * inverseRightLength) + y * (rightY * inverseRightLength)));
            viewMatrix->m[1][3] = -(positionZ * upZ + (positionX * upX + y * upY));
            viewMatrix->m[2][3] = -(positionZ * (backZ * inverseBackLength) + (positionX * (backX * inverseBackLength) + y * (backY * inverseBackLength)));
            return;
        }
        targetPosition = &resource->mTargetPosition;
    }
    nw::math::MTX34LookAt(viewMatrix, position, targetPosition, resource->mTwist);
}

nw::gfx::AimTargetViewUpdater::~AimTargetViewUpdater()
{
    if (mIsResourceOwner) {
        nw::gfx::ResAimTargetViewUpdater* resource = mResource;
        if (resource) {
            nw::os::IAllocator* allocator = mAllocator;
            vcall<void>(allocator, 0xC, (s32)resource);
        }
    }
}

sead::Matrix34f* nw::math::MTX34LookAt(sead::Matrix34f* out, sead::Vector3f* cameraPosition, sead::Vector3f* target, f32 twist)
{
    f32 cosValue;
    f32 sinValue;
    f32 offsetX = cameraPosition->x - target->x;
    f32 offsetY = cameraPosition->y - target->y;
    f32 offsetZ = cameraPosition->z - target->z;
    if (offsetX != 0.0f || offsetZ != 0.0f) {
        f32 inverseLength = 1.0f / __builtin_sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ);
        f32 inverseSideLength = 1.0f / __builtin_sqrtf(offsetZ * offsetZ + 0.0f * 0.0f + -offsetX * -offsetX);
        f32 sideY = 0.0f * inverseSideLength;
        f32 sideZ = -offsetX * inverseSideLength;
        f32 upY = offsetZ * inverseLength * (offsetZ * inverseSideLength) - offsetX * inverseLength * sideZ;
        f32 upZ = offsetX * inverseLength * sideY - offsetY * inverseLength * (offsetZ * inverseSideLength);
        f32 upX = offsetY * inverseLength * sideZ - offsetZ * inverseLength * sideY;
        nw::math::SinCosFIdx(&sinValue, &cosValue, twist * 40.743664f);
        f32 twistSin = sinValue;
        f32 twistCos = cosValue;
        f32 rightX = upX * twistSin + twistCos * (offsetZ * inverseSideLength);
        f32 rightZ = upZ * twistSin + twistCos * sideZ;
        f32 secondRowX = upX * twistCos - twistSin * (offsetZ * inverseSideLength);
        out->m[0][0] = rightX;
        out->m[0][1] = upY * twistSin;
        out->m[0][2] = rightZ;
        f32 secondRowZ = upZ * twistCos - twistSin * sideZ;
        out->m[0][3] = -(cameraPosition->z * rightZ + (cameraPosition->x * rightX + cameraPosition->y * (upY * twistSin)));
        out->m[1][0] = secondRowX;
        out->m[1][1] = upY * twistCos;
        out->m[1][2] = secondRowZ;
        out->m[1][3] = -(cameraPosition->z * secondRowZ + (cameraPosition->x * secondRowX + cameraPosition->y * (upY * twistCos)));
        out->m[2][0] = offsetX * inverseLength;
        out->m[2][1] = offsetY * inverseLength;
        out->m[2][2] = offsetZ * inverseLength;
        out->m[2][3] = -(cameraPosition->z * (offsetZ * inverseLength) + (cameraPosition->x * (offsetX * inverseLength) + cameraPosition->y * (offsetY * inverseLength)));
    } else {
        out->m[0][0] = 1.0f;
        out->m[0][1] = 0.0f;
        out->m[0][2] = 0.0f;
        out->m[0][3] = -cameraPosition->x;
        out->m[1][0] = 0.0f;
        out->m[1][1] = 0.0f;
        out->m[2][0] = 0.0f;
        out->m[2][2] = 0.0f;
        if (!(offsetY <= 0.0f)) {
            out->m[1][2] = -1.0f;
            out->m[1][3] = cameraPosition->z;
            out->m[2][1] = 1.0f;
            out->m[2][3] = -cameraPosition->y;
        } else {
            out->m[1][2] = 1.0f;
            out->m[1][3] = -cameraPosition->z;
            out->m[2][1] = -1.0f;
            out->m[2][3] = cameraPosition->y;
        }
    }
    return out;
}

nw::gfx::ResAimTargetViewUpdater* nw::gfx::AimTargetViewUpdater::getConstResource()
{
    return mResource;
}

ViewUpdaterKind nw::gfx::AimTargetViewUpdater::getKind()
{
    return cViewUpdaterKind_AimTarget;
}
