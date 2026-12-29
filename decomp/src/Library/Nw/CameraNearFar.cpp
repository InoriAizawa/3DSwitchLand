#include "Library/Fog/ViewUpdater.hpp"
#include "Library/Nw/Camera.hpp"
#include "Raw.hpp"
#include "Types.hpp"

f32 nw::gfx::Camera::getFar()
{
    nw::gfx::ProjectionUpdater* projectionUpdater = mProjectionUpdater;
    s32 v = vcall<s32>(projectionUpdater, 0x14);
    return field<f32>(v, 0x8);
}

f32 nw::gfx::Camera::getNear()
{
    nw::gfx::ProjectionUpdater* projectionUpdater = mProjectionUpdater;
    s32 v = vcall<s32>(projectionUpdater, 0x14);
    return field<f32>(v, 0x4);
}
