#pragma once

#include "Library/Scene/SceneTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class DualWipe;
class FileSelectMenu;
class PlayerActor;
class PlayerHolder;
class PlayerPuppet;
class TitleLogo;
class TitleMenu;
class TitleSceneStateStreetPass;
class TitleSecondLoader;
class WipeHolder;
namespace al { class ActorInitInfo; }
namespace al { class PadDataPlayer; }
namespace al { class Resource; }

// The title screen with its menu, the choice of the save file and, after a while without input, a demo.
// 0xa0 bytes
class TitleScene : public al::Scene
{
public:
    TitleScene(WipeHolder* wipeHolder); // 001267AC
    ~TitleScene(); // 00126874
    virtual void appear(); // 00125FC8 v0C
    virtual void init(); // 00125BBC v14
    virtual void control(); // 00126010 v1C
    virtual void drawMain(); // 001262BC v20
    virtual void drawSub(); // 00126728 v24
    virtual void drawBottom(); // 00274758 v28
    void initPlayer(al::Resource* stageResource, const al::ActorInitInfo& info); // 00125954
    void updateBgmVolume(); // 0012566C
    void exeDemoEnd(); // 00125770
    void exeStreetPass(); // 00125ACC
    void exeTitleMenu(); // 0012635C
    void stopTitleBgm(s32 step); // 002738DC
    bool isRestart(); // 003266BC
    bool isFileDecided(); // 003266F8
    bool isFileDecideTiming(); // 00327B9C
    bool isEndSecondLoad(); // 00154F44

    WipeHolder* mWipeHolder; // 34
    TitleSecondLoader* mSecondLoader; // 38
    TitleLogo* mTitleLogo; // 3C
    TitleMenu* mTitleMenu; // 40
    TitleSceneStateStreetPass* mStateStreetPass; // 44
    u8 unk48[0x4];
    DualWipe* mWipe; // 4C
    FileSelectMenu* mFileSelectMenu; // 50
    PlayerActor* mPlayer; // 54
    PlayerPuppet* mPlayerPuppet; // 58
    PlayerHolder* mPlayerHolder; // 5C
    sead::Vector3f mStartTrans[2]; // 60
    sead::Vector3f mStartRotate[2]; // 78
    s32 mNoInputStep; // 90
    al::PadDataPlayer* mPadDataPlayer; // 94
    bool mIsDemoEnd; // 98
    bool mIsActive3D; // 99
    bool mIsRequestChange3D; // 9A
    bool mIsRequestActive3D; // 9B
    bool mIsRequestChangePadReplay; // 9C
    bool mIsAppearedTitleMenu; // 9D
    bool mIsSecondLoading; // 9E
    u8 unk9F[0x1];
};
