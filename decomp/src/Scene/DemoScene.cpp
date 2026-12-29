#include "Scene/DemoScene.hpp"

#include "Demo/DemoBase.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraFactoryCreate.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutKit.hpp"
#include "Library/Layout/LayoutProjection.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/DemoSceneNrvStart.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "Library/Sound/SoundListenerTargetCamera.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerActorInitInfo.hpp"
#include "Player/PlayerHolder.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Scene/DemoCreatorEntry.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern rp::DemoCreatorEntry sDemoCreators[14];

// The function that creates the demo of this stage; stages without one get a function that creates nothing.
void* rp::findDemoCreator(const char* stageName)
{
    rp::DemoCreatorEntry* entry;
    s32 i = 0;
    for (;;) {
        entry = &sDemoCreators[i];
        if (al::isEqualString(stageName, entry->mStageName)) break;
        i++;
        if (i >= 0xE) return (void*)&rp::createDemoDefault;
    }
    return entry->mCreator;
}

DemoScene::DemoScene(sead::SafeString* stageName)
{
    mPlayer = NULL;
    mDemo = NULL;
    mCinemaFrame = NULL;
    mBlackBack = NULL;
    mStageName = stageName;
}

void DemoScene::drawTopScreen(sead::Camera* camera, sead::Projection* projection, bool isLeftEye)
{
    mLiveActorKit->mModelRenderer->startRecord(camera, projection);
    al::drawKit(mLiveActorKit, "\202\122\202\143\201\151\213\363\201\152" /* ３Ｄ（空） */);
    rp::setLayoutProjection(mLayoutKit, isLeftEye, 0);
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\107\203\223\203\150\203\215\201\133\203\213\203\145\203\114\203\130\203\147\201\151\217\343\211\346\226\312\201\152" /* ２Ｄエンドロールテキスト（上画面） */);
    drawModel(camera, projection, isLeftEye);
    drawTopScreenLayout(isLeftEye);
}

void DemoScene::drawCachedModel()
{
    al::LiveActorKit* liveActorKit = mLiveActorKit;
    if (!liveActorKit) return;
    al::drawKit(liveActorKit, "\202\122\202\143\201\151\214\305\222\350\222\156\214\140\201\152" /* ３Ｄ（固定地形） */);
    al::drawKit(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */);
}

void DemoScene::init()
{
    initAndLoadStageResource(al::toCString(*mStageName), 1, NULL);
    initSceneObjHolder();
    initLiveActorKit();
    initCameraDirector();
    initLayoutKit();
    al::LayoutInitInfo layoutInitInfo;
    al::initLayoutInitInfo(&layoutInitInfo, mLiveActorKit);
    al::ByamlIter byamlIter;
    al::ActorInitInfo actorInitInfo;
    al::initActorInitInfo(&actorInitInfo, byamlIter, &layoutInitInfo, mLiveActorKit);
    rp::createCameraShaker(mCameraDirector->mProjection);
    initSound(al::toCString(*mStageName), 0, &sSoundListenerTargetCamera, "\203\112\203\201\203\211\210\312\222\165" /* カメラ位置 */, NULL, 4);
    al::setSoundEnvironment("\203\146\203\202" /* デモ */, 3);
    void* p = operator new(0x15C);
    void* p2 = p;
    if (p2) {
        new (p2) PlayerActor(mCameraDirector->mBaseLookAtCamera);
        p = p2;
    }
    mPlayer = (PlayerActor*)p;
    PlayerActorInitInfo playerActorInitInfo;
    vcall<void>(p, 0x60, (s32)&actorInitInfo, (s32)&playerActorInitInfo);
    setPlayerActor(mPlayer);
    al::ISceneObj* iSceneObj = al::createSceneObj(cSceneObjId_PlayerHolder);
    ((PlayerHolder*)iSceneObj)->setPlayer(mPlayer);
    mCinemaFrame = new al::SimpleLayoutAppearWaitEnd("\203\126\203\154\203\175\203\164\203\214\201\133\203\200" /* シネマフレーム */, "CinemaFrame", layoutInitInfo, NULL);
    mBlackBack = new al::SimpleLayoutAppearWaitEnd("\215\225\224\167\214\151" /* 黒背景 */, "WipeFadeBlackD", layoutInitInfo, "BackBtm");
    initActorFactory();
    initAreaObj();
    initFog(mStageResourceKeeper->getResourceDesign(), 1);
    initLight(mStageResourceKeeper->getResourceDesign(), 1);
    al::initPlacementMap(this, mStageResourceKeeper->getResourceDesign(), actorInitInfo, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceSound(), actorInitInfo, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceMap(), actorInitInfo, "ObjInfo");
    void* creator = rp::findDemoCreator(al::toCString(*mStageName));
    if (creator) {
        s32 demo = ((s32 (*)(s32))creator)((s32)al::toCString(*mStageName));
        mDemo = (DemoBase*)demo;
        vcall<void>(demo, 0xC, (s32)&actorInitInfo);
    }
    initCamera(mStageResourceKeeper->getResourceMap());
    endInit(actorInitInfo);
    mLiveActorKit->endInit();
    initNerve(&sDemoSceneNrvStart, 0);
}

void DemoScene::kill()
{
    al::setSoundEnvironment("\222\312\217\355" /* 通常 */, 0);
    al::Scene::kill();
}

void DemoScene::appear()
{
    al::Scene::appear();
}

void DemoScene::control()
{
    mCameraDirector->update();
    mLiveActorKit->execute();
    mLayoutKit->update();
}
