#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorFactory; }
namespace al { class ActorInitInfo; }
namespace al { class AudioKeeper; }
namespace al { class CameraDirector; }
namespace al { class LayoutKit; }
namespace al { class LiveActorKit; }
namespace al { class Resource; }
namespace al { class Scene; }
namespace al { class SceneObjHolder; }
namespace al { class SoundListenerTarget; }
namespace al { class StageResourceKeeper; }
namespace sead { class Camera; }
namespace sead { class Projection; }

// A stop (hit stop) freezes the picture for some frames; the counter runs in movement().
// 0x34 bytes, as far as is known
class al::Scene : public al::NerveExecutor, public al::IUseAudioKeeper
{
public:
    Scene(); // 00274490
    ~Scene(); // 002743E8
    virtual void appear(); // 00274974 v0C
    virtual void kill(); // 0013E21C v10
    virtual void init() {} // never called: not in the game, v14
    virtual void movement(); // 0013E2C4 v18
    virtual void control(); // 0013E228 v1C
    virtual void drawMain(); // 0013E2A8 v20
    virtual void drawSub(); // 0013E330 v24
    virtual void drawBottom(); // 0013E230 v28
    virtual void requestStopPlay(s32 frameNum); // 0013E19C v2C
    virtual void requestStop(s32 frame); // 0013E20C v30
    virtual bool isFirstStepStop(); // 003275B0 v34
    virtual bool isStop(); // 0032759C v38
    virtual al::AudioKeeper* getAudioKeeper(); // v3C
    virtual void drawTopScreen(sead::Camera* camera, sead::Projection* projection, bool isLeftEye); // 0013E0B0 v40
    virtual void drawCachedModel(); // 0013E1A0 v44
    virtual void drawEffect(sead::Camera* camera, sead::Projection* projection); // 00276FDC v48
    void initAreaObjDirector(s32 a1, s32 a2, s32 a3); // 00146A3C
    void initSceneObjHolder(); // 001891A0
    void initAndLoadStageResource(const char* stageName, s32 scenario, sead::Heap* heap); // 001DCBA0
    void initCameraDirector(); // 00268FB0
    void drawBottomScreenLayout(); // 00274770
    void drawBottomScreenBaseLayout(); // 00274928
    void endInit(const al::ActorInitInfo& info); // 00274A74
    void initCamera(al::Resource* stageResource); // 00274D80
    void initLight(al::Resource* stageResource, s32 scenario); // 0027504C
    void initFog(al::Resource* stageResource, s32 scenario); // 002753E0
    void initAreaObj(); // 00275518
    void initSound(const char* stageName, s32 scenario, al::SoundListenerTarget* listenerTarget, const sead::SafeString& listenerPoserName, const char* seUserName, s32 maxSeNum); // 00275740
    void initLayoutKit(); // 00276658
    void initLiveActorKit(); // 00276798
    void initActorFactory(); // 00276808
    void setCurrentScene(); // 0027683C
    void drawTopScreenLayout(bool isLeftEye); // 00276EE8
    void drawModel(sead::Camera* camera, sead::Projection* projection, bool isLeftEye); // 002770C8

    al::AudioKeeper* mAudioKeeper; // C
    al::LiveActorKit* mLiveActorKit; // 10
    al::LayoutKit* mLayoutKit; // 14
    al::SceneObjHolder* mSceneObjHolder; // 18
    al::ActorFactory* mActorFactory; // 1C
    al::CameraDirector* mCameraDirector; // 20
    al::StageResourceKeeper* mStageResourceKeeper; // 24
    s32 mStopFrame; // 28
    s32 mStopCounter; // 2C
    bool mIsAlive; // 30
    u8 unk31[0x3];
};
