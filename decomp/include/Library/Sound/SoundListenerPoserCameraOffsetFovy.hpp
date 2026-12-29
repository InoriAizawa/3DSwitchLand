#pragma once

#include "Library/Sound/SoundListenerPoserCameraOffset.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class SoundListenerPoserCameraOffsetFovy; }
namespace al { class SoundListenerTarget; }

// 0x18 bytes
class al::SoundListenerPoserCameraOffsetFovy : public al::SoundListenerPoserCameraOffset
{
public:
    SoundListenerPoserCameraOffsetFovy(const sead::SafeString& name); // 001E89E0
    virtual void calcPose(sead::Matrix34f* matrix, sead::Vector3f* center, al::SoundListenerTarget* target); // 001E8950 v08

};
