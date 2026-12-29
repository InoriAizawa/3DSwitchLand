#pragma once

#include "Library/Sound/SoundListenerPoser.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001E4268;
struct S_001E4268__0;
namespace al { class SoundListenerPoserCamera; }
namespace al { class SoundListenerTarget; }

// What the listener of the sounds follows: the camera and the place that it looks at.
// 0x4 bytes, as far as is known
class al::SoundListenerTarget
{
public:
    virtual sead::Vector3f& getCameraPos() = 0; // v00
    virtual sead::Matrix34f* getCameraViewMtx() = 0; // v04
    virtual f32 getCameraFovyDegree() = 0; // v08
    virtual sead::Vector3f& getTargetPos() = 0; // v0C
    void getCameraUpDir(sead::Vector3f* upDir); // 003351B4
    void getCameraFrontDir(sead::Vector3f* frontDir); // 003351D8

};

// 0x8 bytes, as far as is known
struct S_001E4268__0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_001E4268
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes
class al::SoundListenerPoserCamera : public al::SoundListenerPoser
{
public:
    SoundListenerPoserCamera(const sead::SafeString& name); // 001E42C0
    virtual void calcPose(sead::Matrix34f* matrix, sead::Vector3f* center, al::SoundListenerTarget* target); // 001E4268 v08

};
