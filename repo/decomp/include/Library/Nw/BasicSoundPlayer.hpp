#pragma once

#include "Library/Nn/DspComponent.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Types.hpp"

class Application;
class RootTask;
namespace al { class EffectDataTable; }
namespace al { class LiveActor; }
namespace al { class LiveActorKit; }
namespace al { class Scene; }
namespace al { class SceneObjHolder; }
namespace al { class SystemKit; }
namespace nw { namespace snd { namespace internal { class PlayerHeapDataManager; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class BasicSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class PlayerCallback; } } } }
namespace sead { class Color4f; }
namespace sead { class GameFrameworkCtrStereo; }

// The whole program: makes the kit of systems and the framework, then runs the root task.
// 0x60 bytes, as far as is known
class Application
{
public:
    void run(); // 00100318
    void init(); // 00100354
    RootTask* getRootTask(); // 0028E670
    bool isExistRootTask(); // 00106198
    void clearSceneInfo(); // 00129764
    void setClearColor(const sead::Color4f& color); // 0012977C

    s32 unk0; // 0
    u8 unk4[0xc];
    nn::os::LightEvent* mAwakeEvent; // 10
    sead::GameFrameworkCtrStereo* mFramework; // 14
    al::SystemKit* mSystemKit; // 18
    sead::Viewport mUpperViewport; // 1C
    sead::Viewport mLowerViewport; // 34
    al::Scene* mCurrentScene; // 4C
    al::SceneObjHolder* mSceneObjHolder; // 50
    al::LiveActorKit* mLiveActorKit; // 54
    al::EffectDataTable* mEffectDataTable; // 58
    al::LiveActor* mPlayer; // 5C
};

// 0xc bytes, as far as is known
class nw::snd::internal::driver::PlayerCallback
{
public:
    u8 unk0[0x4];
    nw::ut::internal::LinkListNode mCallbackLink; // 4
};

// What the players of waves, sequences and streams share: whether one runs and how it is to sound.
// 0x40 bytes, as far as is known
class nw::snd::internal::driver::BasicSoundPlayer
{
public:
    BasicSoundPlayer(); // 00228F44
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void initialize(); // 00228FF4 v08
    virtual void finalize(); // 00291530 v0C
    virtual void start() = 0; // v10
    virtual void stop() = 0; // v14
    virtual void pause(bool isPaused) = 0; // v18
    f32 getFxSend(s32 auxBus); // 00229368
    void setBiquadFilter(s32 type, f32 value); // 002C42F4
    void setFxSend(s32 auxBus, f32 send); // 002C4300

    nn::os::LightEvent mFinalizedEvent; // 4
    bool mIsActive; // 8
    bool mIsStarted; // 9
    bool mIsPaused; // A
    bool mIsFinished; // B
    u8 unkC; // C
    u8 unkD[0x3];
    f32 mVolume; // 10
    f32 mPitch; // 14
    f32 mPan; // 18
    f32 mSurroundPan; // 1C
    f32 mLpfFreq; // 20
    f32 mBiquadFilterValue; // 24
    u8 mBiquadFilterType; // 28
    u8 unk29[0x1];
    bool mIsFrontBypass; // 2A
    u8 unk2B[0x1];
    f32 mMainSend; // 2C
    u8 mPanMode; // 30
    u8 mPanCurve; // 31
    u8 unk32[0x2];
    f32 mFxSend[2]; // 34
    nw::snd::internal::PlayerHeapDataManager* mPlayerHeapDataManager; // 3C
};

bool isExistGameDataHolder(); // 001038C4
void updateGameDataDate(); // 00291508
