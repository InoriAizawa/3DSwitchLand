#include "Library/Model/ViewMatrixUpdaterParts.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Model/ViewMatrixUpdater.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ViewUpdaterKind.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003DA424[];

void* al::ViewMatrixUpdater::getResource()
{
    return &mTypeInfo;
}

al::ViewMatrixUpdater* al::ViewMatrixUpdater::create(nw::os::IAllocator* allocator, sead::Camera* camera)
{
    s32 updater = vcall<s32>(allocator, 0x8, 0x14, 4);
    if (updater != 0) {
        field<s32>(updater, 0x4) = (s32)allocator;
        field<u8>(updater, 0x8) = 0;
        field<s32>(updater, 0x10) = 0x40000000;
        field<s32>(updater, 0x0) = (s32)data_003DA424;
        field<s32>(updater, 0xC) = (s32)camera;
    }
    return (al::ViewMatrixUpdater*)updater;
}

void al::ViewMatrixUpdater::update(sead::Matrix34f* viewMatrix)
{
    nn::math::MTX34Copy(viewMatrix, &mCamera->mMatrix);
}

void al::ViewMatrixUpdater::vf00()
{

}

void* al::ViewMatrixUpdater::getConstResource()
{
    return &mTypeInfo;
}

ViewUpdaterKind al::ViewMatrixUpdater::getKind()
{
    return cViewUpdaterKind_LookAtTarget;
}
