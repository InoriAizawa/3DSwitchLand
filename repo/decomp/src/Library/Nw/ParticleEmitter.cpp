#include "Library/Nw/ParticleEmitter.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::gfx::ParticleEmitter::~ParticleEmitter()
{
    s32 firstCopy = field<s32>(this, 0x180);
    if (firstCopy != 0) {
        nw::os::IAllocator* allocator = mAllocator;
        vcall<void>(allocator, 0xC, firstCopy);
    }
    s32 secondCopy = field<s32>(this, 0x184);
    if (secondCopy != 0) {
        nw::os::IAllocator* allocator2 = mAllocator;
        vcall<void>(allocator2, 0xC, secondCopy);
    }
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::ParticleEmitter::getRuntimeTypeInfo()
{
    return &sParticleEmitterTypeInfo;
}
