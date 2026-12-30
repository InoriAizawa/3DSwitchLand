#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimFrameController.hpp"
#include "Library/Nw/C_003D91E8.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ParticleEmitter; } }
namespace nw { namespace gfx { class ResParticleEmitter; } }
namespace nw { namespace gfx { class SceneNodeDescription; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x188 bytes, as far as is known
class nw::gfx::ParticleEmitter : public nw::gfx::TransformNode
{
public:
    ParticleEmitter();
    ~ParticleEmitter(); // 002A24B8
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 00338D6C v08
    static nw::gfx::ParticleEmitter* create(nw::gfx::TransformNode* parent, nw::gfx::ResParticleEmitter* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator); // 002A2014
    static void getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleEmitter* resource, const nw::gfx::SceneNodeDescription& description); // 002A1CBC

    u8 unk148[0x14];
    C_003D91E8 unk15C; // 15C
    nw::gfx::AnimFrameController mAnimFrameController; // 160
    u8 unk180[0x8];
};

extern nw::ut::internal::RuntimeTypeInfo sParticleEmitterTypeInfo;
