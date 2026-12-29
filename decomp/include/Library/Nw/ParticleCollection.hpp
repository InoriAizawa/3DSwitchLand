#pragma once

#include "Library/Nw/ParticleStream.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ParticleCollection; } }
namespace nw { namespace gfx { class ParticleSet; } }
namespace nw { namespace gfx { class ParticleShape; } }
namespace nw { namespace gfx { class ResParticleCollection; } }
namespace nw { namespace gfx { class ResParticleSet; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }

// The particles themselves: for each of 16 usages a buffer with a value for every particle or one value for all. Usage 13 holds the indices of the living particles, usage 14 the free ones.
// 0x1c0 bytes, as far as is known
class nw::gfx::ParticleCollection
{
public:
    virtual ~ParticleCollection(); // 002A5000 v00
    static void getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleCollection* resource); // 002A3FF0
    static void getDeviceMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResParticleSet* resParticleSet); // 002A42C0
    void clear(); // 002A442C
    static nw::gfx::ParticleCollection* create(nw::gfx::ParticleSet* particleSet, nw::gfx::ResParticleCollection* resource, nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator, nw::gfx::ParticleShape* shape); // 002A4514

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::ParticleStream mStreams[16]; // 8
    s32 mCapacity; // C8
    s32 mParticleNum; // CC
    bool mIsBufferSwapped; // D0
    bool mIsPerParticle[16]; // D1
    u8 unkE1[0x3];
    void* mStreamBuffers[32]; // E4
    s32 mStreamStrides[16]; // 164
    u16 mMinIndex; // 1A4
    u16 mMaxIndex; // 1A6
    nw::gfx::ResParticleCollection* mResource; // 1A8
    nw::gfx::ParticleShape* mShape; // 1AC
    nw::gfx::ParticleSet* mParticleSet; // 1B0
    nw::os::IAllocator* mDeviceAllocator; // 1B4
    void* mDeviceBuffer; // 1B8
    u8 unk1BC[0x4];
};
