#pragma once

#include "Library/Nw/AmbientArgUpdateCallback.hpp"
#include "Library/Nw/SoundActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class Sound3DActor; } }
namespace nw { namespace snd { class Sound3DManager; } }
namespace nw { namespace snd { class Sound3DParam; } }
namespace nw { namespace snd { class SoundArchivePlayer; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }

// Plays sounds at a place: each sound gets a copy of the actor's position and velocity every frame.
// 0x84 bytes, as far as is known
class nw::snd::Sound3DActor : public nw::snd::SoundActor, public nw::snd::AmbientArgUpdateCallback
{
public:
    Sound3DActor(); // 002BAAE8
    ~Sound3DActor(); // 002BAB54
    virtual void updateAmbientArg(nw::snd::Sound3DParam* param, nw::snd::internal::BasicSound* sound) {} // never called: not in the game, v18
    void finalize(); // 002BAA34

    nw::snd::Sound3DManager* mManager; // 5C
    nw::snd::SoundArchivePlayer* mArchivePlayer; // 60
    s32 mUserParam; // 64
    sead::Vector3f mPosition; // 68
    sead::Vector3f mVelocity; // 74
    bool mIsReset; // 80
    bool mIsSound3DInitialized; // 81
    bool mIsSound3DFinalized; // 82
    u8 unk83[0x1];
};
