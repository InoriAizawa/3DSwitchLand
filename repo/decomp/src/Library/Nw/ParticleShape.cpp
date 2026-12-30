#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/ParticleShape.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

nw::gfx::ParticleShape::~ParticleShape()
{
    nw::os::IAllocator* deviceAllocator = mDeviceAllocator;
    vcall<void>(deviceAllocator, 0xC, (s32)mDeviceBuffer);
    if (mVertexCommands[0]) {
        mVertexCommands[0] = NULL;
        mVertexCommandSizes[0] = 0;
    }
    if (mVertexCommands[1]) {
        mVertexCommands[1] = NULL;
        mVertexCommandSizes[1] = 0;
    }
    if (mResetCommand) {
        mResetCommand = NULL;
        mResetCommandSize = 0;
    }
    if (mDrawCommand) {
        mDrawCommand = NULL;
        mDrawCommandSize = 0;
    }
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::ParticleShape::getRuntimeTypeInfo()
{
    return &sParticleShapeTypeInfo;
}
