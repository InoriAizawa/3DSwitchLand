#pragma once

#include "Library/Sound/SoundListenerPoser.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_003351D8;
namespace al { class SoundListenerPoserFront; }
namespace al { class SoundListenerTarget; }

// 0x210 bytes, as far as is known
struct S_003351D8
{
    sead::Vector3f unk0; // 0
    sead::Matrix34f unkC; // C
    u8 unk3C[0x1d4];
};

// Puts the listener in front of the camera, mDistanceRate of the way to what it looks at.
// 0x10 bytes, as far as is known
class al::SoundListenerPoserFront : public al::SoundListenerPoser
{
public:
    SoundListenerPoserFront(const sead::SafeString& name); // 001E59FC
    virtual void calcPose(sead::Matrix34f* matrix, sead::Vector3f* center, al::SoundListenerTarget* target); // 001E57F4 v08

    f32 mDistanceRate; // C
};

namespace al { bool makeViewMtx(sead::Matrix34f* mtx, const sead::Vector3f& position, const sead::Vector3f& target, const sead::Vector3f& up); } // 001D7BF4
