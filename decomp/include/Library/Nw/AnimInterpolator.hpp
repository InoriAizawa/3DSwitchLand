#pragma once

#include "Library/Nw/AnimBlender.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class AnimInterpolator; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x44 bytes, as far as is known
class nw::gfx::AnimInterpolator : public nw::gfx::AnimBlender
{
public:
    ~AnimInterpolator(); // 002A27FC
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 00339570 v08
    virtual void* getResult(void* out, s32 memberIndex); // 0033957C v18

    nw::os::IAllocator* mWeightAllocator; // 20
    f32* mWeightsBegin; // 24
    f32* mWeightsEnd; // 28
    u32 mWeightCapacity; // 2C
    nw::os::IAllocator* mNormalizedWeightAllocator; // 30
    f32* mNormalizedWeightsBegin; // 34
    f32* mNormalizedWeightsEnd; // 38
    u32 mNormalizedWeightCapacity; // 3C
    bool mIsWeightNormalizedPerMember; // 40
    bool mIsWeightDirty; // 41
    bool mIsNormalizationEnabled; // 42
    u8 unk43[0x1];
};
