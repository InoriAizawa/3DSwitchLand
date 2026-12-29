#pragma once

#include "Library/Nw/InternalPoolImpl.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class Sound3DEngine; } }
namespace nw { namespace snd { class Sound3DManager; } }
namespace nw { namespace snd { class Sound3DParam; } }
namespace nw { namespace snd { class SoundAmbientParam; } }
namespace nw { namespace snd { class SoundArchive; } }

// 0x3c bytes
class nw::snd::Sound3DManager
{
public:
    Sound3DManager(); // 002BB268
    virtual void* allocAmbientArg(u32 size); // v00
    virtual void freeAmbientArg(void* arg); // v04
    virtual void updateAmbientParam(nw::snd::Sound3DParam* param, u32 soundId, nw::snd::SoundAmbientParam* outParam); // 002BB194 v08
    virtual s32 getAmbientPriority(nw::snd::Sound3DParam* param, u32 soundId); // 002BB158 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    bool initialize(nw::snd::SoundArchive* archive, void* buffer, u32 size); // 002BB07C
    u32 getRequiredMemorySize(nw::snd::SoundArchive* archive); // 002BB114
    void finalize(); // 002BB1CC

    s32 unk4; // 4
    nw::snd::internal::PoolImpl mParamPool; // 8
    nw::ut::internal::LinkListImpl mListeners; // C
    nw::snd::Sound3DEngine* mEngine; // 18
    s32 mMaxPriorityReduction; // 1C
    f32 mPanRange; // 20
    f32 mSonicVelocity; // 24
    s32 mBiquadFilterType; // 28
    void* mBuffer; // 2C
    u32 mBufferSize; // 30
    u32 mUnusedSize; // 34
    bool mIsInitialized; // 38
    u8 unk39[0x3];
};
