#include "Scene/FileLoader.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/BottomScreenCamera.hpp"
#include "Camera/BottomScreenCameraParam.hpp"
#include "Demo/DemoEndRollPhoto.hpp"
#include "Demo/StartEvent.hpp"
#include "Demo/StartEventFactory.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Item/StockItem.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CounterHolder.hpp"
#include "Layout/CounterHolderEndHide.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Layout/CourseClear.hpp"
#include "Layout/GuideView3D.hpp"
#include "Layout/PauseMenu.hpp"
#include "Layout/WipeRing.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/ExecuteTableHolderDrawRegisterUser.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Fog/FogDirector.hpp"
#include "Library/Layout/LayoutHide.hpp"
#include "Library/Layout/LayoutKit.hpp"
#include "Library/Layout/LayoutProjection.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Layout/SimpleLayoutAppear.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/ActorSensorAdd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/GuideView3DNrvAppear.hpp"
#include "Library/Nerve/GuideView3DNrvInvalid.hpp"
#include "Library/Nerve/GuideView3DNrvWait.hpp"
#include "Library/Nerve/GyroLauncherNrvAim.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageSceneNrvDemo.hpp"
#include "Library/Nerve/StageSceneNrvGameOver.hpp"
#include "Library/Nerve/StageSceneNrvGameOverEnd.hpp"
#include "Library/Nerve/StageSceneNrvOpeningDemo.hpp"
#include "Library/Nerve/StageSceneNrvPlay.hpp"
#include "Library/Nerve/StageSceneStateGameOverNrvEnd.hpp"
#include "Library/Nerve/TitleSceneNrvDemoEndClose.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/FileLoaderWaitAll.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Screen/TopScreenAspect.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/OrthoCameraTypes.hpp"
#include "Library/Sead/OrthoProjectionTypes.hpp"
#include "Library/Sead/PrimitiveRenderer.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/PrimitiveRendererTexturedQuad.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/SeDirector.hpp"
#include "Library/Sound/SeDirectorGet.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SoundDirector.hpp"
#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "Library/Sound/SoundListenerTargetPlayer.hpp"
#include "Library/Sound/SoundModifier.hpp"
#include "Library/Sound/StageSe.hpp"
#include "Library/Sound/WaterSoundModifier.hpp"
#include "MapObj/DokanWorldWarp.hpp"
#include "MapObj/KoopaDoorLast.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"
#include "MapObj/PoleGoal.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerActorInitInfo.hpp"
#include "Player/PlayerHolder.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Save/MysteryBoxReceived.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/IUseGoal.hpp"
#include "Scene/KinopioHouseSceneParts.hpp"
#include "Scene/PatapataWingWarper.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/SceneUtil.hpp"
#include "Scene/StageScene.hpp"
#include "Scene/StageSceneStateGameOver.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sound/TimerSePlayer.hpp"
#include "Stage/CourseType.hpp"
#include "Stage/StageInfo.hpp"
#include "System/Application.hpp"
#include "System/ClearTopScreenDepth.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

extern s32 data_003B1C3C;
extern s32 data_003B1C40;
extern s32 data_003B1C44;
extern s32 data_003B1C48;
extern s32 data_003B1C4C;
extern s32 data_003B1C50;
extern s32 data_003B1C54;
extern u8 data_003B1CC8[];
extern u8 data_003B1DC0[];
extern u8 data_003B1E08[];
extern u8 data_003B1E38[];
extern u8 data_003B1E48[];
extern u8 data_003B1E8C[];

void StageScene::updateOpeningDemo()
{
    mCameraDirector->update();
    BottomScreenCamera* bottomScreenCamera = mBottomScreenCamera;
    bottomScreenCamera->update();
    al::updateKitList(mLiveActorKit, "\203\116\203\212\203\142\203\163\203\223\203\117" /* クリッピング */);
    al::updateKitList(mLiveActorKit, (const char*)data_003B1E48);
    al::updateKitList(mLiveActorKit, (const char*)data_003B1E38);
    al::updateKitList(mLiveActorKit, "\203\146\203\202" /* デモ */);
    al::updateKitList(mLiveActorKit, "\203\146\203\202[\211\145\202\310\202\265]" /* デモ[影なし] */);
    al::updateKitList(mLiveActorKit, (const char*)data_003B1E08);
    al::updateKitList(mLiveActorKit, "\203\166\203\214\203\103\203\204\201\133\203\202\203\146\203\213" /* プレイヤーモデル */);
    al::updateKitList(mLiveActorKit, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374" /* プレイヤー装飾 */);
    al::updateKitList(mLiveActorKit, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374\202\121" /* プレイヤー装飾２ */);
    al::updateKitList(mLiveActorKit, (const char*)data_003B1DC0);
    al::updateKitList(mLiveActorKit, "\211\145\203\173\203\212\203\205\201\133\203\200" /* 影ボリューム */);
    al::updateKitList(mLiveActorKit, "\203\166\203\214\203\103\203\204\201\133\211\145\203\173\203\212\203\205\201\133\203\200" /* プレイヤー影ボリューム */);
    al::updateKitList(mLiveActorKit, "\203\164\203\110\203\117\203\146\203\102\203\214\203\116\203\136\201\133" /* フォグディレクター */);
    al::updateKitList(mLiveActorKit, "\203\130\203\145\201\133\203\127\203\130\203\103\203\142\203\140\203\146\203\102\203\214\203\116\203\136\201\133" /* ステージスイッチディレクター */);
    al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147" /* エフェクト */);
    al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\203\170\201\133\203\130\202\121\202\143\201\152" /* エフェクト（ベース２Ｄ） */);
    al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\202\121\202\143\201\152" /* エフェクト（２Ｄ） */);
    al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\211\272\211\346\226\312\203\170\201\133\203\130\202\121\202\143\201\152" /* エフェクト（下画面ベース２Ｄ） */);
    al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\211\272\211\346\226\312\202\121\202\143\201\152" /* エフェクト（下画面２Ｄ） */);
    al::updateKitList(mLiveActorKit, "\203\107\203\164\203\106\203\116\203\147\201\151\203\166\203\214\203\103\203\204\201\133\201\152" /* エフェクト（プレイヤー） */);
    mLayoutKit->update();
    rp::getCommonLayoutHolder()->updateAreas();
    rp::getCounterHolder()->update();
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->update();
    al::updateKitList(mLiveActorKit, (const char*)data_003B1CC8);
    al::updateKitList(mLiveActorKit, "\202\121\202\143\201\151\203\174\201\133\203\131\226\263\216\213\201\152" /* ２Ｄ（ポーズ無視） */);
}

void StageScene::drawTopScreen(sead::Camera* camera, sead::Projection* projection, bool isLeftEye)
{
    drawModel(camera, projection, isLeftEye);
    if (mScreenFade->draw(al::getUpperViewport()) && func_002D1960() == 0) {
        al::clearTopScreenDepth();
        al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\126\203\106\201\133\203\137\201\133[Draw]\201\151\203\166\203\214\203\103\203\204\201\133\211\145\202\314\214\343\201\152" /* シェーダー[Draw]（プレイヤー影の後） */);
        al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133" /* プレイヤー */);
        al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\203\202\203\146\203\213" /* プレイヤーモデル */);
        al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374" /* プレイヤー装飾 */);
        al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374\202\121" /* プレイヤー装飾２ */);
        sead::Matrix44f* deviceProjectionMatrix = projection->getDeviceProjectionMatrix();
        mLiveActorKit->mEffectSystem->drawGroup(*deviceProjectionMatrix, camera->mMatrix, 1);
    }
    if (!al::isNerve((al::LiveActor*)this, &sStageSceneNrvGameOver) && !al::isNerve((al::LiveActor*)this, &sStageSceneNrvGameOverEnd)) {
        drawTopScreenLayout(isLeftEye);
        return;
    }
    rp::getUpperLayoutCamera(mLayoutKit);
    rp::setLayoutProjection(mLayoutKit, isLeftEye, 0);
    al::drawKitList(mLiveActorKit, (const char*)data_003B1E8C, "\202\121\202\143\203\217\203\103\203\166" /* ２Ｄワイプ */);
    al::drawKitList(mLiveActorKit, (const char*)data_003B1E8C, "\202\121\202\143\203\121\201\133\203\200\203\111\201\133\203\157\201\133" /* ２Ｄゲームオーバー */);
}

// The scene stops one frame later, and only if no stop is under way.
void StageScene::requestStopPlay(s32 frameNum)
{
    if (!mIsRequestedPlayStop) {
        mPlayStopFrame = frameNum;
        mPlayStopDelay = 1;
        mIsRequestedPlayStop = true;
    }
}

void StageScene::drawCachedModel()
{
    if (al::isNerve((al::LiveActor*)this, &sStageSceneNrvOpeningDemo)) {
        StartEvent* startEvent = mStartEvent;
        if (startEvent && startEvent->isDrawDemoOnly()) {
            StartEvent* startEvent2 = mStartEvent;
            bool v3 = startEvent2->isDrawPlayerShadowFirst();
            al::LiveActorKit* liveActorKit = mLiveActorKit;
            if (!v3) {
                al::drawKit(liveActorKit, "\202\122\202\143\201\151\213\363\201\152" /* ３Ｄ（空） */);
                al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\146\203\202" /* デモ */);
                al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\211\145\203\173\203\212\203\205\201\133\203\200" /* 影ボリューム */);
                al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\211\145\203\173\203\212\203\205\201\133\203\200\202\314\203\164\203\102\203\213" /* 影ボリュームのフィル */);
                al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\126\203\106\201\133\203\137\201\133[Draw]\201\151\211\145\202\314\214\343\201\152" /* シェーダー[Draw]（影の後） */);
                al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\211\145\203\173\203\212\203\205\201\133\203\200" /* プレイヤー影ボリューム */);
                al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\211\145\203\173\203\212\203\205\201\133\203\200\202\314\203\164\203\102\203\213" /* プレイヤー影ボリュームのフィル */);
                al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\126\203\106\201\133\203\137\201\133[Draw]\201\151\203\166\203\214\203\103\203\204\201\133\211\145\202\314\214\343\201\152" /* シェーダー[Draw]（プレイヤー影の後） */);
                al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133" /* プレイヤー */);
                al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\203\202\203\146\203\213" /* プレイヤーモデル */);
                al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374" /* プレイヤー装飾 */);
                al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374\202\121" /* プレイヤー装飾２ */);
                al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\146\203\202[\211\145\202\310\202\265]" /* デモ[影なし] */);
                return;
            }
            al::drawKit(liveActorKit, "\202\122\202\143\201\151\213\363\201\152" /* ３Ｄ（空） */);
            al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\146\203\202" /* デモ */);
            al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\211\145\203\173\203\212\203\205\201\133\203\200" /* プレイヤー影ボリューム */);
            al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\211\145\203\173\203\212\203\205\201\133\203\200\202\314\203\164\203\102\203\213" /* 影ボリュームのフィル */);
            al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\126\203\106\201\133\203\137\201\133[Draw]\201\151\203\166\203\214\203\103\203\204\201\133\211\145\202\314\214\343\201\152" /* シェーダー[Draw]（プレイヤー影の後） */);
            al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133" /* プレイヤー */);
            al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\203\202\203\146\203\213" /* プレイヤーモデル */);
            al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374" /* プレイヤー装飾 */);
            al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374\202\121" /* プレイヤー装飾２ */);
            al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\211\145\203\173\203\212\203\205\201\133\203\200" /* 影ボリューム */);
            al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\211\145\203\173\203\212\203\205\201\133\203\200\202\314\203\164\203\102\203\213" /* プレイヤー影ボリュームのフィル */);
            al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\126\203\106\201\133\203\137\201\133[Draw]\201\151\211\145\202\314\214\343\201\152" /* シェーダー[Draw]（影の後） */);
            al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\146\203\202[\211\145\202\310\202\265]" /* デモ[影なし] */);
            return;
        }
    }
    if (!al::isNerve((al::LiveActor*)this, &sStageSceneNrvGameOver) && !al::isNerve((al::LiveActor*)this, &sStageSceneNrvGameOverEnd)) {
        al::Scene::drawCachedModel();
        return;
    }
    al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\146\203\202" /* デモ */);
    al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\211\145\203\173\203\212\203\205\201\133\203\200" /* プレイヤー影ボリューム */);
    al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\211\145\203\173\203\212\203\205\201\133\203\200\202\314\203\164\203\102\203\213" /* プレイヤー影ボリュームのフィル */);
    al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\126\203\106\201\133\203\137\201\133[Draw]\201\151\203\166\203\214\203\103\203\204\201\133\211\145\202\314\214\343\201\152" /* シェーダー[Draw]（プレイヤー影の後） */);
    al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133" /* プレイヤー */);
    al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\203\202\203\146\203\213" /* プレイヤーモデル */);
    al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374" /* プレイヤー装飾 */);
    al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\166\203\214\203\103\203\204\201\133\221\225\217\374\202\121" /* プレイヤー装飾２ */);
    al::drawKitList(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, "\203\146\203\202[\211\145\202\310\202\265]" /* デモ[影なし] */);
}

void StageScene::initGoal(al::Resource* resource, const al::ActorInitInfo& info)
{
    const char* objectName;
    void* goalObj;
    al::ByamlIter byamlIter;
    bool isExistGoal = al::tryGetPlacementInfo(&byamlIter, resource, "GoalObjInfo");
    if (isExistGoal) {
        s32 size = byamlIter.getSize();
        for (s32 i = 0; i < size; i++) {
            al::ByamlIter goalIter;
            bool v5 = byamlIter.tryGetIterByIndex(&goalIter, i);
            if (v5) {
                al::ActorInitInfo actorInitInfo;
                al::initActorInitInfo(&actorInitInfo, &goalIter, info);
                objectName = NULL;
                bool v10 = al::tryGetObjectName(&objectName, goalIter);
                if (v10) {
                    bool v12 = al::isEqualString("PoleGoal", objectName);
                    if (!v12 && !al::isEqualString("PoleGoalSuper", objectName) && !al::isEqualString("PoleGoalLast", objectName)) {
                        bool v14 = al::isEqualString("DokanWorldWarp", objectName);
                        if (!v14) {
                            bool v16 = al::isEqualString("MysteryBoxRuleObj", objectName);
                            if (!v16) {
                                bool v18 = al::isEqualString("KoopaLastDoor", objectName);
                                if (!v18 || mKoopaDoorLast) goto L88;
                                goalObj = operator new(0x64);
                                void* p2 = goalObj;
                                if (p2) {
                                    new (p2) KoopaDoorLast("\220\136\203\116\203\142\203\160\224\340" /* 真クッパ扉 */);
                                    goalObj = p2;
                                }
                                mKoopaDoorLast = (KoopaDoorLast*)goalObj;
                            } else {
                                goalObj = new MysteryBoxRuleObj("\203\176\203\130\203\145\203\212\201\133\203\173\203\142\203\116\203\130\203\213\201\133\203\213" /* ミステリーボックスルール */);
                                mMysteryBoxRuleObj = (MysteryBoxRuleObj*)goalObj;
                            }
                        } else {
                            if (mDokanWorldWarp) goto L88;
                            goalObj = new DokanWorldWarp("\203\217\201\133\203\213\203\150\203\217\201\133\203\166\223\171\212\307" /* ワールドワープ土管 */);
                            mDokanWorldWarp = (DokanWorldWarp*)goalObj;
                        }
                        vcall<void>(goalObj, 0x4, (s32)&actorInitInfo);
                    } else if (!mPoleGoal) {
                        PoleGoal* poleGoal_ = new PoleGoal("\203\123\201\133\203\213\203\174\201\133\203\213" /* ゴールポール */);
                        vcall<void>(poleGoal_, 0x4, (s32)&actorInitInfo);
                        mPoleGoal = poleGoal_ ? (IUseGoal*)((u8*)poleGoal_ + 0x60) : NULL;
                    }
                }
            }
        L88:;
        }
    }
}

// The start whose MarioNo is the checkpoint's number is taken; number 99 is where the P-Wing takes the player.
void StageScene::initPlayer(al::Resource* resource, const al::ActorInitInfo& info)
{
    s32 marioNo[3];
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::ByamlIter byamlIter;
    if (al::tryGetPlacementInfo(&byamlIter, resource, "StartInfo")) {
        s32 checkpointIndex = rp::getCheckpointIndex();
        s32 startNum = byamlIter.getSize();
        al::ByamlIter byamlIter2;
        for (s32 i = 0; i < startNum; i++) {
            al::ByamlIter byamlIter3;
            byamlIter.tryGetIterByIndex(&byamlIter3, i);
            field<s32>(marioNo, 0x0) = -1;
            byamlIter3.tryGetIntByKey((s32*)marioNo, "MarioNo");
            s32 v11 = field<s32>(marioNo, 0x0);
            if (v11 != -1) {
                if (v11 == 0x63) {
                    vector2 = *&sead::Vector3f::zero;
                    vector = *&sead::Vector3f::zero;
                    al::tryGetTrans(&vector2, byamlIter3);
                    al::tryGetRotate(&vector, byamlIter3);
                    mPatapataWingWarper->setGoalPose(vector2, vector);
                }
                if (field<s32>(marioNo, 0x0) == checkpointIndex && !byamlIter2.isValid()) byamlIter2 = byamlIter3;
            }
        }
        al::ActorInitInfo actorInitInfo;
        al::initActorInitInfo(&actorInitInfo, &byamlIter2, info);
        PlayerActor* player = new PlayerActor(mCameraDirector->mBaseLookAtCamera);
        mPlayerActor = player;
        PlayerActorInitInfo playerActorInitInfo;
        vcall<void>(player, 0x60, (s32)&actorInitInfo, (s32)&playerActorInitInfo);
        setPlayerActor(mPlayerActor);
        rp::changePlayerFigureToStart();
    }
}

void StageScene::drawEffect(sead::Camera* camera, sead::Projection* projection)
{
    if (!al::isNerve((al::LiveActor*)this, &sStageSceneNrvGameOver)) {
        al::Scene::drawEffect(camera, projection);
        return;
    }
    sead::Matrix44f* deviceProjectionMatrix = projection->getDeviceProjectionMatrix();
    mLiveActorKit->mEffectSystem->drawGroup(*deviceProjectionMatrix, camera->mMatrix, 1);
}

void StageScene::init()
{
    const char* bac;
    s32 ba0[2];
    s32 bottomCameraParam[7];
    s32 b28[2];
    ProductStageStartParam* startParam = mStartParam;
    if (startParam->getCourseType() == cCourseType_MysteryBox) rp::createMiiParts();
    setCurrentScene();
    ProductStageStartParam* startParam2 = mStartParam;
    const char* stageName = startParam2->getStageName();
    ProductStageStartParam* startParam3 = mStartParam;
    s32 scenarioNo = startParam3->getScenario();
    al::initRandomSeed(al::calcHashCode(stageName));
    initAndLoadStageResource(stageName, scenarioNo, NULL);
    initSceneObjHolder();
    initActorFactory();
    initLiveActorKit();
    initCameraDirector();
    s32 v18 = data_003B1C3C;
    s32 v19 = data_003B1C40;
    s32 v21 = data_003B1C44;
    s32 v20 = data_003B1C48;
    s32 v22 = data_003B1C4C;
    s32 v23 = data_003B1C50;
    field<s32>(bottomCameraParam, 0x18) = data_003B1C54;
    field<s32>(bottomCameraParam, 0x0) = v18;
    field<s32>(bottomCameraParam, 0x4) = v19;
    field<s32>(bottomCameraParam, 0x8) = v21;
    field<s32>(bottomCameraParam, 0xC) = v20;
    field<s32>(bottomCameraParam, 0x10) = v22;
    field<s32>(bottomCameraParam, 0x14) = v23;
    field<f32>(bottomCameraParam, 0x0) = -52.0f;
    field<f32>(bottomCameraParam, 0x4) = 78.0f;
    field<f32>(bottomCameraParam, 0x8) = 0.0f;
    void* p2 = operator new(0x2C);
    void* p3 = p2;
    if (p3) {
        new (p3) BottomScreenCamera("\211\272\211\346\226\312\202\122\202\143\203\112\203\201\203\211" /* 下画面３Ｄカメラ */, *(BottomScreenCameraParam*)bottomCameraParam, al::getTopScreenAspect());
        p2 = p3;
    }
    mBottomScreenCamera = (BottomScreenCamera*)p2;
    initLayoutKit();
    mLayoutKit->createLayoutCameraInfo();
    al::LayoutInitInfo layoutInitInfo;
    al::initLayoutInitInfo(&layoutInitInfo, mLiveActorKit);
    al::ByamlIter byamlIter;
    al::ActorInitInfo actorInitInfo2;
    al::initActorInitInfo(&actorInitInfo2, byamlIter, &layoutInitInfo, mLiveActorKit);
    mScreenFade = new ScreenColorFade();
    rp::createCameraShaker(mCameraDirector->mProjection);
    al::ISceneObj* iSceneObj = al::createSceneObj(cSceneObjId_StageInfo);
    ((StageInfo*)iSceneObj)->init(stageName, scenarioNo);
    bool isSpecialWorldStage = false;
    CourseId::fromStartParam((CourseId*)b28, mStartParam);
    if (((CourseId*)b28)->isSpecialWorld()) {
        CourseId::fromStartParam((CourseId*)ba0, mStartParam);
        if (((CourseId*)ba0)->isStage()) isSpecialWorldStage = true;
    }
    CourseId::fromStartParam((CourseId*)ba0, mStartParam);
    bool isMysteryBoxLong = ((CourseId*)ba0)->isMysteryBox() && rp::isMysteryBoxReceived() && rp::isMysteryBoxLongStage();
    CourseId::fromStartParam((CourseId*)ba0, mStartParam);
    bool isMysteryBoxShort = ((CourseId*)ba0)->isMysteryBox() && !rp::isMysteryBoxLongStage();
    s32 powerUpItemNum = ((StageInfo*)iSceneObj)->getPowerUpItemNum();
    ItemDirector* itemDirector = new ItemDirector(isSpecialWorldStage, isMysteryBoxLong, powerUpItemNum);
    if (isMysteryBoxShort) itemDirector->mIsValidPopCoin = false;
    al::setSceneObj((al::ISceneObj*)itemDirector, cSceneObjId_ItemDirector);
    itemDirector->initCoinCharger(layoutInitInfo);
    initSound(stageName, scenarioNo, &sSoundListenerTargetPlayer, "\211\302\225\317\222\206\212\324\210\312\222\165" /* 可変中間位置 */, "StageScene", 4);
    al::getSceneAudio()->initStageSe(stageName);
    al::getSceneAudio()->initWaterSoundModifier();
    if (rp::isShortStageTimer()) rp::setHurryUpBgmDisabled(true);
    al::createSceneObj(cSceneObjId_TimerSePlayer);
    mSoundListenerChanger = new SoundListenerChanger();
    al::ISceneObj* iSceneObj3 = al::createSceneObj(cSceneObjId_PatapataWingWarper);
    if (iSceneObj3) iSceneObj3 = (al::ISceneObj*)((u8*)iSceneObj3 + -0x8);
    mPatapataWingWarper = (PatapataWingWarper*)(void*)iSceneObj3;
    field<s32>(iSceneObj3, 0x28) = (s32)mScreenFade;
    mPlayerHolder = (PlayerHolder*)al::createSceneObj(cSceneObjId_PlayerHolder);
    mMissText = new al::SimpleLayoutAppear("\203\176\203\130\203\145\203\114\203\130\203\147" /* ミステキスト */, "HeadMiss", layoutInitInfo, NULL);
    void* p9 = operator new(0x38);
    void* p10 = p9;
    if (p10) {
        CourseId::fromStartParam((CourseId*)ba0, mStartParam);
        new (p10) CourseClear(layoutInitInfo, *(CourseId*)ba0);
        p9 = p10;
    }
    mCourseClearText = (CourseClear*)p9;
    mTimeUpText = new al::SimpleLayoutAppear("\203\136\203\103\203\200\203\101\203\142\203\166\203\145\203\114\203\130\203\147" /* タイムアップテキスト */, "HeadTimeUp", layoutInitInfo, NULL);
    mPauseMenu = new PauseMenu("\203\174\201\133\203\131\203\201\203\152\203\205\201\133" /* ポーズメニュー */, layoutInitInfo);
    mCinemaFrame = new al::SimpleLayoutAppearWaitEnd("\203\126\203\154\203\175\203\164\203\214\201\133\203\200" /* シネマフレーム */, "CinemaFrame", layoutInitInfo, NULL);
    ProductStageStartParam* startParam4 = mStartParam;
    if (startParam4->vf1C() == 0) mPauseMenu->mIsDisableTitle = true;
    mWipeRing = new WipeRing(layoutInitInfo);
    void* p17 = operator new(0x24);
    void* p18 = p17;
    if (p18) {
        CourseId::fromStartParam((CourseId*)ba0, mStartParam);
        new (p18) CounterHolder(&layoutInitInfo, *(CourseId*)ba0);
        p17 = p18;
    }
    al::setSceneObj((al::ISceneObj*)p17, cSceneObjId_CounterHolder);
    CommonLayoutHolder* p19 = new CommonLayoutHolder();
    al::setSceneObj((al::ISceneObj*)p19, cSceneObjId_CommonLayoutHolder);
    rp::useGuideView3D();
    al::ISceneObj* iSceneObj4 = al::createSceneObj(cSceneObjId_ItemStockDirector);
    if (iSceneObj4) iSceneObj4 = (al::ISceneObj*)((u8*)iSceneObj4 + -0x8);
    mItemStockDirector = (ItemStockDirector*)(void*)iSceneObj4;
    ((ItemStockDirector*)(void*)iSceneObj4)->init(actorInitInfo2, layoutInitInfo);
    void* p20 = new CounterTimeLimit(&layoutInitInfo);
    mCounterTimeLimit = (CounterTimeLimit*)p20;
    if (p20) p20 = (u8*)p20 + 0x30;
    al::setSceneObj((al::ISceneObj*)p20, cSceneObjId_CounterTimeLimit);
    initAreaObj();
    initFog(mStageResourceKeeper->getResourceDesign(), scenarioNo);
    initLight(mStageResourceKeeper->getResourceDesign(), scenarioNo);
    initPlayer(mStageResourceKeeper->getResourceMap(), actorInitInfo2);
    al::initPlacementMap(this, mStageResourceKeeper->getResourceDesign(), actorInitInfo2, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceSound(), actorInitInfo2, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceMap(), actorInitInfo2, "ObjInfo");
    initGoal(mStageResourceKeeper->getResourceMap(), actorInitInfo2);
    al::Resource* resource = mStageResourceKeeper->getResourceMap();
    if (!mStartEvent) {
        al::ByamlIter byamlIter2;
        if (al::tryGetPlacementInfo(&byamlIter2, resource, "StartEventObjInfo") && !rp::isOnSessionFlag("\203\130\203\145\201\133\203\127\212\112\216\156\203\146\203\202\216\300\215\163" /* ステージ開始デモ実行 */) && byamlIter2.getSize() > 0) {
            al::ByamlIter byamlIter3;
            if (byamlIter2.tryGetIterByIndex(&byamlIter3, 0)) {
                bac = NULL;
                if (al::tryGetObjectName(&bac, byamlIter3)) {
                    void* p21 = rp::findStartEventCreator(bac);
                    if (p21) {
                        al::ActorInitInfo actorInitInfo;
                        al::initActorInitInfo(&actorInitInfo, &byamlIter3, actorInitInfo2);
                        s32 v127 = ((s32 (*)(s32))p21)((s32)bac);
                        mStartEvent = (StartEvent*)v127;
                        vcall<void>(v127, 0x4, (s32)&actorInitInfo);
                    }
                }
            }
        }
    }
    mPlayerHolder->setPlayer(mPlayerActor);
    initCamera(mStageResourceKeeper->getResourceMap());
    rp::getCommonLayoutHolder()->createLayouts(layoutInitInfo);
    if (mMysteryBoxRuleObj) mPauseMenu->setKinopioHouse();
    CourseId::fromStartParam((CourseId*)ba0, mStartParam);
    if (((CourseId*)ba0)->isChampionship()) rp::killCounterCollectCoin();
    StageSceneStateGameOver* p22 = new StageSceneStateGameOver((s32)this, (s32)mStartParam);
    mGameOverState = p22;
    (p22)->init(actorInitInfo2);
    endInit(actorInitInfo2);
    mLiveActorKit->endInit();
    initNerve(&sStageSceneNrvOpeningDemo, 4);
    al::initNerveState((al::IUseNerve*)this, mGameOverState, &sStageSceneNrvGameOver, "\203\121\201\133\203\200\203\111\201\133\203\157\201\133\217\363\221\324" /* ゲームオーバー状態 */);
    al::waitFileLoadDoneAll();
}

void StageScene::control()
{
    mScreenFade->update();
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_TimerSePlayer);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x4);
    ((TimerSePlayer*)(void*)iSceneObj)->update();
    s32 pauseInvalidTimer = mPauseInvalidTimer;
    if (pauseInvalidTimer > 0) mPauseInvalidTimer = pauseInvalidTimer - 1;
}

void StageScene::drawBottom()
{
    drawBottomScreenBaseLayout();
    if (rp::getStockItem() != cStockItem_None) {
        al::getLiveActorKit()->mFogDirector->mIsSuspended = true;
        mItemStockDirector->drawBottom(&mBottomScreenCamera->mCamera->mMatrix);
        sGraphics->lockDrawContext();
        sead::LookAtCamera** p = &mBottomScreenCamera->mCamera;
        mLiveActorKit->mModelRenderer->startDraw(*p, (sead::Projection*)p[1]);
        al::drawKit(mLiveActorKit, "\202\122\202\143\201\151\203\101\203\103\203\145\203\200\203\130\203\147\203\142\203\116\201\152" /* ３Ｄ（アイテムストック） */);
        nngxUpdateState(0x3FFF);
        sGraphics->unlockDrawContext();
        mLayoutKit->endInit();
        al::getLiveActorKit()->mFogDirector->mIsSuspended = false;
    }
    drawBottomScreenLayout();
}

void StageSceneNrvPlay::execute(al::NerveKeeper* a1)
{
    ((StageScene*)a1->mHost)->exePlay();
}

void StageSceneNrvOpeningDemo::execute(al::NerveKeeper* a1)
{
    s32 b10[2];
    StageScene* host = (StageScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::hideCounterCoin();
        rp::invalidateStageOperation();
        CounterTimeLimit* counterTimeLimit = host->mCounterTimeLimit;
        if (counterTimeLimit) {
            counterTimeLimit->stop();
            al::hideLayout(host->mCounterTimeLimit);
        }
        StartEvent* startEvent = host->mStartEvent;
        if (startEvent) {
            if (startEvent->isUseCinemaFrame()) host->mCinemaFrame->startWait();
            StartEvent* startEvent2 = host->mStartEvent;
            startEvent2->appear();
        }
    }
    if (!al::isFirstStep((al::IUseNerve*)host)) {
        StartEvent* startEvent3 = host->mStartEvent;
        if (startEvent3 && !startEvent3->isUpdateDemoOnly()) {
            host->mCameraDirector->update();
            BottomScreenCamera* bottomScreenCamera = host->mBottomScreenCamera;
            bottomScreenCamera->update();
            al::getSceneAudio()->update_001D58E0();
            host->mLiveActorKit->execute();
            host->mLayoutKit->update();
            rp::getCommonLayoutHolder()->updateAreas();
            rp::getCounterHolder()->update();
            ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->update();
        } else {
            host->updateOpeningDemo();
        }
    } else {
        host->updatePlay();
    }
    StartEvent* startEvent4 = host->mStartEvent;
    if (!startEvent4 || startEvent4->mFlags.mIsDead) {
        rp::endHideCounterCoin();
        if (host->mStartEvent && host->mPlayerHolder->mIsPuppetActive) host->mPlayerHolder->endPuppet();
        rp::validateSceneInput();
        CourseId::fromStartParam((CourseId*)b10, host->mStartParam);
        if (!((CourseId*)b10)->isMysteryBox() && !rp::isMissedInCourse()) rp::showGuideView3D();
        CounterTimeLimit* counterTimeLimit2 = host->mCounterTimeLimit;
        if (counterTimeLimit2) {
            counterTimeLimit2->restart();
            al::showLayout(host->mCounterTimeLimit);
        }
        StartEvent* startEvent5 = host->mStartEvent;
        if (!startEvent5) {
            al::startStageBgm("Stage");
        } else if (startEvent5->isUseCinemaFrame()) {
            host->mCinemaFrame->end();
        }
        rp::onSessionFlag("\203\130\203\145\201\133\203\127\212\112\216\156\203\146\203\202\216\300\215\163" /* ステージ開始デモ実行 */);
        host->mPauseInvalidTimer = 0x1E;
        al::setNerve((al::LiveActor*)host, &sStageSceneNrvPlay);
    }
}

StageScene::StageScene(ProductStageStartParam* startParam)
{
    mPlayerActor = NULL;
    mStartParam = startParam;
    mPoleGoal = NULL;
    mDokanWorldWarp = NULL;
    mMysteryBoxRuleObj = NULL;
    mKoopaDoorLast = NULL;
    mStartEvent = NULL;
    mCounterTimeLimit = NULL;
    mBottomScreenCamera = NULL;
    mPlayerHolder = NULL;
    mMissText = NULL;
    mGameOverState = NULL;
    mCourseClearText = NULL;
    mTimeUpText = NULL;
    mCinemaFrame = NULL;
    mPauseMenu = NULL;
    mWipeRing = NULL;
    mPatapataWingWarper = NULL;
    mItemStockDirector = NULL;
    mScreenFade = NULL;
    mPlayFrameNum = 0;
    mPlayStopFrame = 0;
    mPlayStopDelay = 0;
    mPauseInvalidTimer = 0;
    mIsRequestedPlayStop = false;
    mSoundListenerChanger = NULL;
}

StageScene::~StageScene()
{
    rp::tryDeleteSceneObj22();
    rp::finalizeMiiSystem();
}

void GuideView3D::show()
{
    if (al::isNerve((al::LiveActor*)this, &sGuideView3DNrvInvalid) || al::isNerve((al::LiveActor*)this, &sGuideView3DNrvAppear)) return;
    if (!al::isNerve((al::LiveActor*)this, &sGuideView3DNrvWait)) {
        al::setNerve((al::LiveActor*)this, &sGuideView3DNrvAppear);
        return;
    }
    al::setNerve((al::LiveActor*)this, &sGuideView3DNrvWait);
}

bool rp::tryDeleteSceneObj22()
{
    s32 v = (s32)al::tryGetSceneObj(cSceneObjId_GyroInput);
    if (v != 0) {
        vcall<void>(v, 0x10);
        v = 1;
    }
    return v;
}

bool rp::isMissedInCourse()
{
    s32 missNum = getPlaySession()->getMissNum();
    if (missNum != 0) missNum = 1;
    return missNum;
}

void PatapataWingWarper::setGoalPose(const sead::Vector3f& trans, const sead::Vector3f& rotate)
{
    mTrans.x = trans.x;
    mTrans.y = trans.y;
    mTrans.z = trans.z;
    mRotate.x = rotate.x;
    mRotate.y = rotate.y;
    mRotate.z = rotate.z;
}

void StageInfo::init(const char* stageName, s32 scenarioNo)
{
    u8* bymlData;
    void* iter;
    sead::FormatFixedSafeString<128> dataPath;
    al::makeStageDataArchivePath(&dataPath, stageName, scenarioNo, "Map");
    al::Resource* resource = al::findOrCreateResource(dataPath);
    sead::FormatFixedSafeString<64> fileName("StageInfo%d.byml", scenarioNo);
    if (!resource->isExistFile(fileName)) {
        if (!resource->isExistFile("StageInfo.byml")) goto L47;
        void* p2 = operator new(8);
        if (!p2) {
            mIter = (al::ByamlIter*)p2;
            goto L47;
        }
        bymlData = resource->getByml("StageInfo");
        iter = p2;
    } else {
        void* p5 = operator new(8);
        if (!p5) {
            mIter = (al::ByamlIter*)p5;
            goto L47;
        }
        sead::FormatFixedSafeString<64> bymlName("StageInfo%d", scenarioNo);
        bymlData = resource->getByml(bymlName);
        iter = p5;
    }
    new (iter) al::ByamlIter(bymlData);
    mIter = (al::ByamlIter*)iter;
L47:;
    void* p8 = operator new(4);
    if (p8) field<s32>(p8, 0x0) = (s32)mIter;
    mIterHolder = (al::ByamlIter**)p8;
}

// With less than 50 seconds from the start the music does not turn to its hurried version.
bool rp::isShortStageTimer()
{
    s32 b10;
    b10 = 0;
    bool v = al::isExistSceneObj(cSceneObjId_StageInfo);
    if (v) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_StageInfo);
        s32 v4 = field<s32>(iSceneObj, 0x4);
        if (v4 != 0 && ((al::ByamlIter*)v4)->tryGetIntByKey(&b10, "StageTimer") && b10 < 0x32) {
            v = true;
        } else {
            v = false;
        }
    }
    return v;
}

void al::SceneAudio::initStageSe(const char* stageName)
{
    al::StageSe* p = new al::StageSe();
    mStageSe = p;
    al::SeDirector* seDirector = al::getSeDirector();
    vcall<void>(p, 0x14, (s32)seDirector->mPlayerList, (s32)stageName);
}

void ScreenColorFade::update()
{
    s32 frame = mFrame;
    if (frame >= 0) mFrame = frame + 1;
}

void al::FileLoader::waitLoadDoneAll()
{
    al::waitLoadDoneAllEntry((S_001C4F04*)mArchiveEntries);
}

void rp::setHurryUpBgmDisabled(bool isDisabled)
{
    al::getSceneAudio()->mBgmDirector->mLineDirector->mIsKeepHurryUp = isDisabled;
}

void al::waitFileLoadDoneAll()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mFileLoader->waitLoadDoneAll();
}

void al::SceneAudio::initWaterSoundModifier()
{
    mSoundModifier = new al::WaterSoundModifier();
    al::SoundDirector* soundDirector = al::getSoundDirector();
    soundDirector->addModifier((al::SoundModifier*)mSoundModifier);
}

bool rp::isMysteryBoxLongStage()
{
    return getPlaySession()->mMysteryBox->isLongStage();
}

void StageScene::appear()
{
    al::Scene::appear();
}

void al::drawKitList(al::LiveActorKit* kit, const char* tableName, const char* listName)
{
    kit->mExecuteDirector->drawList(tableName, listName);
}

void rp::showGuideView3D()
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    GuideView3D* guideView3D = commonLayoutHolder->mGuideView3D;
    if (!guideView3D) return;
    guideView3D->show();
}

s32 func_002D1960()
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 v = field<s32>(playerActor, 0x98);
    return vcall<s32>(v, 0x30);
}

void sead::PrimitiveQuadArg::setColorVertical(const sead::Color4f& topColor, const sead::Color4f& bottomColor)
{
    mIsHorizontal = false;
    f32 g = topColor.g;
    f32 b = topColor.b;
    f32 a = topColor.a;
    mStartColor.r = topColor.r;
    mStartColor.g = g;
    mStartColor.b = b;
    mStartColor.a = a;
    f32 g2 = bottomColor.g;
    f32 b2 = bottomColor.b;
    f32 a3 = bottomColor.a;
    mEndColor.r = bottomColor.r;
    mEndColor.g = g2;
    mEndColor.b = b2;
    mEndColor.a = a3;
}

s32 StageInfo::getPowerUpItemNum()
{
    s32 b8;
    s32 v;
    al::ByamlIter* iter = mIter;
    if (!iter) {
        v = 2;
    } else {
        b8 = 2;
        iter->tryGetIntByKey(&b8, "PowerUpItemNum");
        v = b8;
    }
    return v;
}

bool StageSceneStateGameOver::isEndGameOver()
{
    return al::isNerve((al::LiveActor*)this, &sStageSceneStateGameOverNrvEnd);
}

bool ScreenColorFade::draw(sead::Viewport* viewport)
{
    sead::PrimitiveQuadArg primitiveQuadArg;
    s32 projection[43];
    s32 camera[22];
    sead::Color4f color;
    s32 isDrawn;
    s32 frame = mFrame;
    if (frame < 0) {
        isDrawn = 0;
    } else {
        s32 fadeFrameNum = mFadeFrameNum;
        s32 fadeFrame = frame - mDelayFrameNum;
        if (fadeFrame < 0) fadeFrame = 0;
        sead::GraphicsCtr* sGraphics2 = sGraphics;
        f32 alpha = (f32)fadeFrame / (f32)fadeFrameNum;
        f32 alphaMax = mAlphaMax;
        if (1.0f < alpha) alpha = 1.0f;
        sGraphics2->setDepthTestEnableImpl_(false);
        sGraphics2->setDepthWriteEnableImpl_(false);
        sGraphics2->setBlendEnableImpl_(true);
        sGraphics2->setBlendFactorImpl_(6, 7, 6, 7);
        sGraphics2->setBlendEquationImpl_(0, 0);
        sGraphics2->setCullingModeImpl_(-0x10);
        new (projection) sead::OrthoProjection(0.0f, 10000.0f, *viewport);
        new (camera) sead::OrthoCamera((sead::OrthoProjection*)projection);
        primitiveQuadArg.mCenter = *&sead::Vector3f::zero;
        f32 x33 = sead::Vector3f::ones.x;
        f32 y = sead::Vector3f::ones.y;
        if (!(alpha < alphaMax)) alpha = alphaMax;
        primitiveQuadArg.mSize.x = x33;
        primitiveQuadArg.mSize.y = y;
        primitiveQuadArg.mStartColor = *&sColorWhite;
        f32 r = sColorWhite.r;
        f32 g = sColorWhite.g;
        f32 b = sColorWhite.b;
        primitiveQuadArg.mEndColor.a = sColorWhite.a;
        primitiveQuadArg.mEndColor.r = r;
        primitiveQuadArg.mEndColor.g = g;
        primitiveQuadArg.mEndColor.b = b;
        primitiveQuadArg.mIsHorizontal = false;
        primitiveQuadArg.mSize.x = 500.0f;
        primitiveQuadArg.mSize.y = 500.0f;
        primitiveQuadArg.mCenter.x = 0.0f;
        primitiveQuadArg.mCenter.y = 0.0f;
        primitiveQuadArg.mCenter.z = 0.0f;
        copy<3>(&color, &mColor);
        color.a = alpha;
        color.clamp();
        primitiveQuadArg.setColorVertical(color, color);
        sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
        sPrimitiveRenderer2->setCamera(*(sead::Camera*)camera);
        sPrimitiveRenderer2->setProjection(*(sead::Projection*)projection);
        sPrimitiveRenderer2->setModelMatrix(sIdentityMatrix34);
        sPrimitiveRenderer2->begin();
        sPrimitiveRenderer2->drawQuad(primitiveQuadArg);
        sPrimitiveRenderer2->end();
        sPrimitiveRenderer2->setModelMatrix(sIdentityMatrix34);
        sGraphics2->setDepthTestEnableImpl_(true);
        sGraphics2->setDepthWriteEnableImpl_(true);
        sGraphics2->setCullingModeImpl_(1);
        isDrawn = 1;
    }
    return isDrawn;
}

void al::ExecuteDirector::drawList(const char* tableName, const char* listName)
{
    s32 i = 0;
    if (mDrawTableNum > 0) {
        while (!al::isEqualString(tableName, mDrawTables[i]->mName)) {
            i++;
            if (mDrawTableNum <= i) return;
        }
        mDrawTables[i]->executeList(listName);
    }
}

void StageSceneNrvGameOver::execute(al::NerveKeeper* a1)
{
    StageScene* host = (StageScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::changePlayerFigure(0);
        host->mScreenFade->end();
    }
    if (host->mGameOverState->mIsStarted) {
        WipeRing* wipeRing = host->mWipeRing;
        wipeRing->kill();
    }
    host->mCameraDirector->update();
    BottomScreenCamera* bottomScreenCamera = host->mBottomScreenCamera;
    bottomScreenCamera->update();
    al::holdSeVolumeSystem("\203\121\201\133\203\200\203\111\201\133\203\157\201\133" /* ゲームオーバー */, 2, 0);
    s32 v14 = al::updateNerveState((al::IUseNerve*)host);
    host->updatePlayer(true);
    if (v14 == 0) return;
    if (host->mGameOverState->isEndGameOver()) al::setNerve((al::LiveActor*)host, &sStageSceneNrvGameOverEnd);
    host->kill();
}

void StageSceneNrvGameOverEnd::execute(al::NerveKeeper* a1)
{

}
