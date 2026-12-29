#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00241670;
namespace al { class SoundListenerPoser; }
namespace al { class SoundListenerTarget; }

// 0x8 bytes, as far as is known
struct S_00241670
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// Puts the listener for 3D sound where the camera, or something else, is. Its table's first two places are empty: they were for destructors that nothing calls.
// 0xc bytes, as far as is known
class al::SoundListenerPoser
{
public:
    SoundListenerPoser(const sead::SafeString& name); // 00241670
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void calcPose(sead::Matrix34f* matrix, sead::Vector3f* center, al::SoundListenerTarget* target) = 0; // v08
    virtual const sead::SafeString& getName(); // 0033465C v0C

    sead::SafeString mName; // 4
};
