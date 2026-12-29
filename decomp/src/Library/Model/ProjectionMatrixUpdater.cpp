#include "Library/Model/IAllocator.hpp"

#include "Library/Model/ProjectionMatrixUpdater.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ProjectionUpdaterKind.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/Projection.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003DA6F4[];

void* al::ProjectionMatrixUpdater::getResource()
{
    return &mTypeInfo;
}

al::ProjectionMatrixUpdater* al::ProjectionMatrixUpdater::create(nw::os::IAllocator* allocator, sead::Projection* projection)
{
    s32 updater = vcall<s32>(allocator, 0x8, 0x2C, 4);
    if (updater != 0) {
        field<s32>(updater, 0x4) = (s32)allocator;
        field<u8>(updater, 0x8) = 0;
        field<u8>(updater, 0x9) = 0;
        field<f32>(updater, 0xC) = 0.5f;
        field<f32>(updater, 0x10) = 0.5f;
        field<f32>(updater, 0x14) = 0.5f;
        field<f32>(updater, 0x18) = 0.5f;
        field<s32>(updater, 0x20) = (s32)(s32)0x80000000;
        field<s32>(updater, 0x0) = (s32)data_003DA6F4;
        field<s32>(updater, 0x1C) = (s32)projection;
    }
    return (al::ProjectionMatrixUpdater*)updater;
}

void al::ProjectionMatrixUpdater::update(sead::Matrix44f* projectionMatrix, sead::Matrix34f* textureProjectionMatrix)
{
    nn::math::MTX44Copy(projectionMatrix, mProjection->getDeviceProjectionMatrix());
    nn::math::MTX34Copy(textureProjectionMatrix, (sead::Matrix34f*)mProjection->getDeviceProjectionMatrix());
}

void al::ProjectionMatrixUpdater::vf00()
{

}

void* al::ProjectionMatrixUpdater::getConstResource()
{
    return &mTypeInfo;
}

ProjectionUpdaterKind al::ProjectionMatrixUpdater::getKind()
{
    sead::Projection* projection = mProjection;
    s32 kind = projection->getProjectionType();
    if (kind != 0 && kind != 1) kind = 0;
    return (ProjectionUpdaterKind)kind;
}
