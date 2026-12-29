#pragma once

#include "Library/Sound/SoundListenerPoser.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00241690;
namespace al { class SoundListenerPoserCameraOffset; }
namespace al { class SoundListenerTarget; }

// 0xc bytes, as far as is known
struct S_00241690
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x18 bytes
class al::SoundListenerPoserCameraOffset : public al::SoundListenerPoser
{
public:
    SoundListenerPoserCameraOffset(const sead::SafeString& name, const sead::Vector3f& offset); // 00241690
    virtual void calcPose(sead::Matrix34f* matrix, sead::Vector3f* center, al::SoundListenerTarget* target); // 001E7A04 v08

    sead::Vector3f mOffset; // C
};
