#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/Light.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

nw::gfx::Light::~Light()
{
    nw::gfx::AnimGroup* animGroup = mAnimGroup;
    if (animGroup) {
        vcall<void>(animGroup, 0x0);
        nw::os::IAllocator* allocator = animGroup->mAllocator;
        vcall<void>(allocator, 0xC, (s32)animGroup);
        mAnimGroup = NULL;
    }
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::Light::getRuntimeTypeInfo()
{
    return &sLightTypeInfo;
}
