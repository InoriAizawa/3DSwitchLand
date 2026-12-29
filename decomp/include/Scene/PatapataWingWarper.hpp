#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"

class PlayerPuppet;
class ScreenColorFade;

// Takes the player who uses a P-Wing to its goal, behind a wipe.
// 0x30 bytes
class PatapataWingWarper : public al::NerveExecutor, public al::ISceneObj
{
public:
    PatapataWingWarper(); // 00171944
    void setGoalPose(const sead::Vector3f& trans, const sead::Vector3f& rotate); // 00171898
    bool isWarping(); // 00276E48
    void start(PlayerPuppet* puppet); // 001718F4
    void update(); // 0027B26C

    sead::Vector3f mTrans; // C
    sead::Vector3f mRotate; // 18
    PlayerPuppet* mPuppet; // 24
    ScreenColorFade* mScreenFade; // 28
    const char* mBgmName; // 2C
};
