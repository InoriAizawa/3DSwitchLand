#pragma once

#include "Library/Scene/SceneTypes.hpp"
#include "Types.hpp"

class BottomScreenCamera;
class CounterTimeLimit;
class CourseClear;
class DokanWorldWarp;
class IUseGoal;
class ItemStockDirector;
class KoopaDoorLast;
class MysteryBoxRuleObj;
class PatapataWingWarper;
class PauseMenu;
class PlayerActor;
class PlayerHolder;
class ProductStageStartParam;
class ScreenColorFade;
class SoundListenerChanger;
class StageSceneStateGameOver;
class StartEvent;
class WipeRing;
namespace al { class ActorInitInfo; }
namespace al { class Resource; }
namespace al { class SimpleLayoutAppear; }
namespace al { class SimpleLayoutAppearWaitEnd; }
namespace sead { class Camera; }
namespace sead { class Projection; }

// 0x9c bytes
class StageScene : public al::Scene
{
public:
    StageScene(ProductStageStartParam* startParam); // 0012460C
    ~StageScene(); // 001246B0
    virtual void appear(); // 00274970 v0C
    virtual void init(); // 001235DC v14
    virtual void control(); // 00123F04 v1C
    virtual void drawBottom(); // 00123F3C v28
    virtual void requestStopPlay(s32 frameNum); // 00122CBC v2C
    virtual void drawTopScreen(sead::Camera* camera, sead::Projection* projection, bool isLeftEye); // 0012295C v40
    virtual void drawCachedModel(); // 00122CDC v44
    virtual void drawEffect(sead::Camera* camera, sead::Projection* projection); // 0012357C v48
    void exeMissEnd(); // 0012266C
    void exeItemStock(); // 00122B24
    void exePlay(); // 00123FF4
    void updateOpeningDemo(); // 001227B4
    void updatePlay(); // 0027753C
    void updatePlayer(bool isUpdateEffect); // 00277258
    void initGoal(al::Resource* resource, const al::ActorInitInfo& info); // 001230BC
    void initPlayer(al::Resource* resource, const al::ActorInitInfo& info); // 001233E0
    bool isMissEnd(); // 003266B0
    bool isGameOver(); // 00326640
    bool isGameOverEnd(); // 00326698
    bool isGoBackCourseSelect(); // 0032668C
    bool isGoBackTitle(); // 00326664
    bool isClear(); // 003266A4
    bool isKoopaLastDoor(); // 0032664C
    bool isWorldWarp(); // 00326658
    s32 getWipeOpenStep(); // 00326670

    ProductStageStartParam* mStartParam; // 34
    PlayerActor* mPlayerActor; // 38
    IUseGoal* mPoleGoal; // 3C
    DokanWorldWarp* mDokanWorldWarp; // 40
    MysteryBoxRuleObj* mMysteryBoxRuleObj; // 44
    KoopaDoorLast* mKoopaDoorLast; // 48
    StartEvent* mStartEvent; // 4C
    CounterTimeLimit* mCounterTimeLimit; // 50
    BottomScreenCamera* mBottomScreenCamera; // 54
    PlayerHolder* mPlayerHolder; // 58
    al::SimpleLayoutAppear* mMissText; // 5C
    StageSceneStateGameOver* mGameOverState; // 60
    CourseClear* mCourseClearText; // 64
    al::SimpleLayoutAppear* mTimeUpText; // 68
    al::SimpleLayoutAppearWaitEnd* mCinemaFrame; // 6C
    PauseMenu* mPauseMenu; // 70
    WipeRing* mWipeRing; // 74
    PatapataWingWarper* mPatapataWingWarper; // 78
    ItemStockDirector* mItemStockDirector; // 7C
    ScreenColorFade* mScreenFade; // 80
    s32 mPlayFrameNum; // 84
    s32 mPlayStopFrame; // 88
    s32 mPlayStopDelay; // 8C
    s32 mPauseInvalidTimer; // 90
    bool mIsRequestedPlayStop; // 94
    u8 unk95[0x3];
    SoundListenerChanger* mSoundListenerChanger; // 98
};
