#pragma once

#include "Library/Sound/SoundListenerPoserFront.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class SoundListenerPoserFrontFovy; }
namespace al { class SoundListenerTarget; }

// 0x14 bytes
class al::SoundListenerPoserFrontFovy : public al::SoundListenerPoserFront
{
public:
    SoundListenerPoserFrontFovy(const sead::SafeString& name); // 001E8578
    virtual void calcPose(sead::Matrix34f* matrix, sead::Vector3f* center, al::SoundListenerTarget* target); // 001E8470 v08

    f32 mFovyDegree; // 10
};
