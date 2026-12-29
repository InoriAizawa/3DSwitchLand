#pragma once

#include "Library/Nw/ParticleVertexStream.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ParticleSet; } }
namespace nw { namespace gfx { class ParticleShape; } }
namespace nw { namespace gfx { class ResParticleShape; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// How the particles of a set are drawn: the vertex attributes, the indices and the graphics commands for them, twice, as the CPU writes one while the GPU reads the other.
// 0x210 bytes, as far as is known
class nw::gfx::ParticleShape
{
public:
    virtual ~ParticleShape(); // 0029EF0C v00
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 00338C04 v08
    nw::gfx::ParticleVertexStream* addParticleStream(s32 usage, s32 format, s32 dimension, s32 capacity, u8** buffer); // 0022F354
    nw::gfx::ParticleVertexStream* addParameter(s32 usage, s32 format, s32 dimension, void* value, u8** buffer); // 0022F460
    static s32 addParticleStreamSize(s32 format, s32 dimension, s32 capacity, s32 size); // 0022F54C
    static s32 addParameterSize(s32 format, s32 dimension, s32 size); // 0022F588
    void setupCommands(nw::gfx::ParticleSet* particleSet); // 0029E618
    static void getMemorySize(nw::os::MemorySizeCalculator* calculator); // 0029EC98
    static void getDeviceMemorySize(nw::os::MemorySizeCalculator* calculator, s32 capacity); // 0029ECE0
    static nw::gfx::ParticleShape* create(nw::gfx::ResParticleShape* resource, s32 capacity, nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator); // 0029ED54

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::ResParticleShape* mResource; // 8
    void* mVertexCommands[2]; // C
    s32 mVertexCommandSizes[2]; // 14
    void* mResetCommand; // 1C
    s32 mResetCommandSize; // 20
    void* mDrawCommand; // 24
    s32 mDrawCommandSize; // 28
    s32 mCapacity; // 2C
    bool mIsBufferSwapped; // 30
    u8 unk31[0x3];
    s32 mVertexStreamNum; // 34
    nw::gfx::ParticleVertexStream mVertexStreams[16]; // 38
    u16* mIndices[2]; // 1F8
    s32 mIndexVramOffsets[2]; // 200
    nw::os::IAllocator* mDeviceAllocator; // 208
    void* mDeviceBuffer; // 20C
};
