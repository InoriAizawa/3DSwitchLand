#pragma once

#include "Library/Scene/SceneTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoBase;
class DemoScene;
class PlayerActor;
struct S_C_003D4944_38;
struct S_C_003D4944_38_0;
struct S_C_003D4944_3C;
struct S_C_003D4944_3C_0;
namespace al { class SimpleLayoutAppearWaitEnd; }
namespace sead { class Camera; }
namespace sead { class Projection; }

// 0x4 bytes, as far as is known
struct S_C_003D4944_38
{
    S_C_003D4944_38_0* unk0; // 0
};

// 0x64 bytes, as far as is known
struct S_C_003D4944_38_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x4 bytes, as far as is known
struct S_C_003D4944_3C
{
    S_C_003D4944_3C_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_C_003D4944_3C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// Plays the stage of an opening or ending demo, with the player as an actor and a frame for the cinema format.
// 0x48 bytes
class DemoScene : public al::Scene
{
public:
    DemoScene(sead::SafeString* stageName); // 00255A68
    ~DemoScene(); // 0031B360
    virtual void appear(); // 0031B338 v0C
    virtual void kill(); // 0031B310 v10
    virtual void init(); // 0031AFC8 v14
    virtual void control(); // 0031B33C v1C
    virtual void drawTopScreen(sead::Camera* camera, sead::Projection* projection, bool isLeftEye); // 0031AED8 v40
    virtual void drawCachedModel(); // 0031AF74 v44

    sead::SafeString* mStageName; // 34
    PlayerActor* mPlayer; // 38
    DemoBase* mDemo; // 3C
    al::SimpleLayoutAppearWaitEnd* mCinemaFrame; // 40
    al::SimpleLayoutAppearWaitEnd* mBlackBack; // 44
};

namespace rp { void* findDemoCreator(const char* stageName); } // 0019C0AC
