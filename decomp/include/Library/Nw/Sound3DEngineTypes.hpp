#pragma once

#include "Library/Nw/Sound3DEngine.hpp"
#include "Types.hpp"

struct S_C_003D8B58_0;
namespace nw { namespace snd { class Sound3DEngine; } }
namespace nw { namespace snd { class Sound3DManager; } }
namespace nw { namespace snd { class Sound3DParam; } }
namespace nw { namespace snd { class SoundAmbientParam; } }

// 0x14 bytes, as far as is known
struct S_C_003D8B58_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// Works out volume, pitch, pan, filter and priority of a 3D sound from where it is to the listeners.
// 0x14 bytes, as far as is known
class nw::snd::Sound3DEngine
{
public:
    Sound3DEngine(); // 002BB038
    virtual void vf00(); // 002BB078 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void updateAmbientParam(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId, nw::snd::SoundAmbientParam* outParam); // 002BADBC v08
    virtual s32 getAmbientPriority(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId); // 002BAD38 v0C
    virtual void calcAmbientParam(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId, u32 updateFlags, nw::snd::SoundAmbientParam* outParam); // 002BAE2C v10

    nw::snd::internal::CalcPanParam mPanParam; // 4
};
