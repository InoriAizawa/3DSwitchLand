#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class MicLevelInput;
class PlayerActor;
class PlayerPuppet;
struct S_002281B4_0;
struct S_002281B4_0_A4;
struct S_002281B4_0_A4_0;
namespace al { class CameraDirector; }
namespace sead { class LookAtCamera; }
namespace sead { class PerspectiveProjection; }

// Lets a demo take the player: move it, hide it and play its actions.
// 0x8 bytes, as far as is known
class PlayerPuppet
{
public:
    void setVelocity(const sead::Vector3f& velocity); // 00118C84
    bool start(); // 00118CB0
    void end(); // 00118D54
    void stopAnim(); // 00118CEC
    void show(); // 00118D3C
    void hide(); // 002281B4
    void setTrans(const sead::Vector3f& trans); // 00118D74
    void setRotate(const sead::Vector3f& rotate); // 00118DA4
    void startAction(const char* actionName); // 00225C48
    bool isActionEnd(); // 00326184

    PlayerActor* mPlayer; // 0
    bool mIsActive; // 4
    u8 unk5[0x3];
};

// 0xa8 bytes, as far as is known
struct S_002281B4_0
{
    u8 unk0[0xa4];
    S_002281B4_0_A4* unkA4; // A4
};

// 0xc bytes, as far as is known
struct S_002281B4_0_A4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002281B4_0_A4
{
    S_002281B4_0_A4_0* unk0; // 0
};

namespace al { al::CameraDirector* getCameraDirector(); } // 002281C8
MicLevelInput* getMicLevelInput(); // 002281D0
namespace al { sead::LookAtCamera* getSceneLookAtCamera(); } // 0022821C
namespace al { sead::PerspectiveProjection* getSceneProjection(); } // 00228234
