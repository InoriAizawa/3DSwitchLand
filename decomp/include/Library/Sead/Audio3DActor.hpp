#pragma once

#include "Library/Nw/SoundStartResult.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class Sound3DParam; } }
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class SoundStartInfo; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }
namespace sead { class Audio3DActor; }
namespace sead { class Audio3DMgr; }

// Plays sounds at a place; from 4 on it is an nw::snd::Sound3DActor.
// 0x98 bytes, as far as is known
class sead::Audio3DActor
{
public:
    virtual SoundStartResult setupSoundWithInfo(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::SoundStartInfo* startInfo, bool* isHold); // v00
    virtual void updateAmbientArg(nw::snd::Sound3DParam* param, nw::snd::internal::BasicSound* sound); // v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void initialize(sead::Audio3DMgr* mgr); // 002DDAF8 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void setPosition(const sead::Vector3f& position); // 002BA97C v14
    virtual void resetPosition(); // 002BA9E0 v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual void stopAll(s32 fadeFrames); // 002B9BF0 v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual bool startSound(nw::snd::SoundHandle* handle, u32 soundId, void* startInfo); // 001E7BA8 v3C
    virtual s32 vf40() { return 0; } // never called: not in the game, v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48
    sead::Audio3DActor* destroyFromDisposer(sead::IDisposer* disposer); // 0037602C

    u8 unk4[0x68];
    sead::Vector3f mPosition; // 6C
    sead::Vector3f mVelocity; // 78
    bool mIsReset; // 84
    u8 unk85[0x3];
    sead::IDisposer mDisposer; // 88
};
