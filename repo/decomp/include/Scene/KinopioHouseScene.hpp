#pragma once

#include "Library/Scene/SceneTypes.hpp"
#include "Types.hpp"

class BottomScreenCamera;
class IUseGoal;
class ItemStockDirector;
class KinopioHousePresentMessage;
class PauseMenu;
class PhotoAlbum;
class PlayerActor;
class PlayerHolder;
class ProductStageStartParam;
class ScreenColorFade;
namespace al { class ActorInitInfo; }
namespace al { class Resource; }
namespace al { class SimpleLayoutAppearWait; }
namespace sead { class Camera; }
namespace sead { class Projection; }

// Toad's house: gives a present, holds the photo album or helps after the last life was lost.
// 0x6c bytes
class KinopioHouseScene : public al::Scene
{
public:
    KinopioHouseScene(ProductStageStartParam* startParam); // 0017F864
    ~KinopioHouseScene(); // 0017F8E0
    virtual void appear(); // 0017F4B0 v0C
    virtual void init(); // 0017EE18 v14
    virtual void control(); // 001BEFD8 v1C
    virtual void drawBottom(); // 0017F614 v28
    virtual void requestStopPlay(s32 frameNum); // 0017EB2C v2C
    virtual void drawTopScreen(sead::Camera* camera, sead::Projection* projection, bool isLeftEye); // 00276EC8 v40
    void initGoal(al::Resource* resource, const al::ActorInitInfo& info); // 0017EB4C
    bool isEndToPhotoAlbum(); // 0032B39C
    bool isEndToCourseSelect(); // 0032B3A8
    void exeFirstMessage(); // 0017ECFC
    void exeWait(); // 0017F6CC
    void updatePlay(); // 002775D0

    ProductStageStartParam* mStartParam; // 34
    PlayerActor* mPlayerActor; // 38
    BottomScreenCamera* mBottomScreenCamera; // 3C
    PlayerHolder* mPlayerHolder; // 40
    PauseMenu* mPauseMenu; // 44
    ItemStockDirector* mItemStockDirector; // 48
    ScreenColorFade* mScreenFade; // 4C
    s32 mPlayStopFrame; // 50
    s32 mPlayStopDelay; // 54
    bool mIsRequestedPlayStop; // 58
    u8 unk59[0x3];
    al::SimpleLayoutAppearWait* mGuidePlay; // 5C
    KinopioHousePresentMessage* mPresentMessage; // 60
    PhotoAlbum* mPhotoAlbum; // 64
    IUseGoal* mGoalDoor; // 68
};
