#include "Library/Scene/Scene.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Camera/CameraOrigin.hpp"
#include "Camera/CameraShaker.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Effect/FogType.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/StereoCamera.hpp"
#include "Input/GyroInputReset.hpp"
#include "Input/MicLevelInput.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Item/StockItem.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroupValidate.hpp"
#include "Layout/ChangeCover.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/GameCannonScope.hpp"
#include "Layout/GameCountUp.hpp"
#include "Layout/GameOneUp.hpp"
#include "Layout/Guide3D.hpp"
#include "Layout/GuideView3D.hpp"
#include "Layout/Spotlight.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Layout/WindowMessage.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLineFanfare.hpp"
#include "Library/Audio/BgmLineNoteObj.hpp"
#include "Library/Audio/BgmPlayParamList.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Camera/CameraDashAngleTuner.hpp"
#include "Library/Camera/CameraDirector.hpp"
#include "Library/Camera/CameraFunction.hpp"
#include "Library/Camera/CameraRotator.hpp"
#include "Library/Camera/CameraSwitcherEnd.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Camera/CameraTicketInit.hpp"
#include "Library/Camera/PropellerCamera.hpp"
#include "Library/Camera/SceneCameraFovy.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Clipping/ClippingDirector.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/CollisionStrikeSphere.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Collision/SphereMoveHitInfo.hpp"
#include "Library/Collision/SphereMoveHitInfoHeap.hpp"
#include "Library/Collision/SphereMoveHitInfoSort.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Crt/StringCompare.hpp"
#include "Library/Effect/CommandListCacheBuffer.hpp"
#include "Library/Effect/EffectDataTable.hpp"
#include "Library/Effect/EffectDrawer.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/Editor.hpp"
#include "Library/Eft/EditorCamera.hpp"
#include "Library/Eft/EmitterCompactCalc.hpp"
#include "Library/Eft/EmitterComplexCalc.hpp"
#include "Library/Eft/EmitterVolume.hpp"
#include "Library/Eft/ParticleCalc.hpp"
#include "Library/Eft/PtclStripeCtor.hpp"
#include "Library/Eft/Resource.hpp"
#include "Library/Execute/CommandListCacheUse.hpp"
#include "Library/Execute/CommandListCacheWorkUse.hpp"
#include "Library/Execute/ExecuteRequestKeeper.hpp"
#include "Library/Execute/ExecuteTableHolderDrawRegisterUser.hpp"
#include "Library/Execute/ExecuteTableHolderUpdateRegister.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Library/Execute/ExecutorListActorCalcAnim.hpp"
#include "Library/Execute/ExecutorListActorExecuteBase.hpp"
#include "Library/Execute/ExecutorListActorModelDraw.hpp"
#include "Library/Execute/ExecutorListActorModelDrawBase.hpp"
#include "Library/Execute/ExecutorListActorModelDrawModelCache.hpp"
#include "Library/Execute/ExecutorListActorMovement.hpp"
#include "Library/Execute/ExecutorListActorMovementCalcAnim.hpp"
#include "Library/Execute/ExecutorListBase.hpp"
#include "Library/Execute/ExecutorListFunctor.hpp"
#include "Library/Execute/ExecutorListIUseExecutorDraw.hpp"
#include "Library/Execute/ExecutorListIUseExecutorUpdate.hpp"
#include "Library/Execute/ExecutorListLayoutDraw.hpp"
#include "Library/Execute/ExecutorListLayoutDrawBase.hpp"
#include "Library/Execute/ExecutorListLayoutDrawBottom.hpp"
#include "Library/Execute/ExecutorListLayoutUpdate.hpp"
#include "Library/Execute/ExecutorUserRegister.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Fog/FogDirector.hpp"
#include "Library/HitSensor/HitSensorDirector.hpp"
#include "Library/Layout/FontHolder.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/Layout/LayoutProjection.hpp"
#include "Library/Layout/LayoutStereoCamera.hpp"
#include "Library/Layout/LayoutStereoCameraMatrix.hpp"
#include "Library/Layout/SimpleLayoutAppearWait.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/Light/LightNameCompare.hpp"
#include "Library/LiveActor/InitActorWithPlacementInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Memory/GfxMemoryMgrVideoMemory.hpp"
#include "Library/Model/AnimResourceFind.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Model/ProjectionMatrixUpdater.hpp"
#include "Library/Model/ShaderSetter.hpp"
#include "Library/Model/ViewMatrixUpdater.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__BgmDirectorNrvPlay.hpp"
#include "Library/Nerve/al__BgmLineDirectorNrvWait.hpp"
#include "Library/Nn/Applet.hpp"
#include "Library/Nn/Blend.hpp"
#include "Library/Nn/GrInitialCommands.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/RenderState.hpp"
#include "Library/Nn/VertexStream.hpp"
#include "Library/Nw/AmbientLight.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/RenderContext.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Library/Nw/ShaderContext.hpp"
#include "Library/Nw/ShaderContextCreate.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Rail/RailKeeperInitCamera.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/ByamlStringTableIter.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/RomFileDevice.hpp"
#include "Library/Scene/AreaObjCreatorEntry.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Scene/SoundListenerList.hpp"
#include "Library/Sead/ArchiveFileDevice.hpp"
#include "Library/Sead/Audio3DMgr.hpp"
#include "Library/Sead/DirectoryHandle.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/NarcArchiveRes.hpp"
#include "Library/Sead/Path.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/RandomInit.hpp"
#include "Library/Sead/SeadDirectoryEntry.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sead/VectorConstruct.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "Library/Shadow/ShadowVolumeFill.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/JointMtxFinder.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeDirectorGet.hpp"
#include "Library/Sound/SeEmitterName.hpp"
#include "Library/Sound/SeEmitterSourceFactory.hpp"
#include "Library/Sound/SeList.hpp"
#include "Library/Sound/SePositionReset.hpp"
#include "Library/Sound/SoundDirector.hpp"
#include "Library/Sound/SoundListenerPoser.hpp"
#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "Library/Sound/SoundModifier.hpp"
#include "Library/Sound/SoundPosition.hpp"
#include "Library/Sound/SoundPosition3DMtx.hpp"
#include "Library/Sound/SoundPosition3DMtxPtr.hpp"
#include "Library/Sound/SoundPosition3DOffset.hpp"
#include "Library/Sound/StageSe.hpp"
#include "Library/Stage/StageSwitchDirector.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Util/StructInits.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerHolder.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sound/BgmResume.hpp"
#include "Sound/SoundSystem.hpp"
#include "Sound/TimerSePlayer.hpp"
#include "Stage/CourseType.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/HiddenMiiReaderDestructor.hpp"
#include "System/Random.hpp"
#include "System/RootTask.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003A21E8[];
extern u8 data_003A8A30[];
extern u8 sUpdateExecuteOrder[];
extern u8 sDraw0ExecuteOrder[];
extern u8 sDraw2ExecuteOrder[];
extern u8 sDraw3ExecuteOrder[];
extern u8 sDraw4ExecuteOrder[];
extern u8 sDraw1ExecuteOrder[];
extern u8 sDraw5ExecuteOrder[];
extern u8 sDraw6ExecuteOrder[];
extern u8 sDraw7ExecuteOrder[];
extern u8 sDraw9ExecuteOrder[];
extern u8 sDraw8ExecuteOrder[];
extern u8 data_003AC800[];
extern u8 data_003ACC00[];
extern u8 data_003ACE80[];
extern const char* data_003AEAC8;
extern s32 data_003AEACC[];
extern u8 data_003B7814[];
extern u8 data_003B786C[];
extern u8 sAreaObjFactoryEntries[];
extern u8 sActorFactoryEntries[];
extern u8 data_003D9C84[];
extern u8 data_003DA820[];
extern u8 data_003DA82C[];
extern u8 data_003DA838[];
extern const char* data_003E2624;
extern const char* data_003EFA40;
extern s32 data_003EFA44[];
extern const char* data_003EFA88;
extern s32 data_003F1A6C[];
extern const char* data_003F1AD4;

PlayerHolderEntry::PlayerHolderEntry(al::LiveActor* player)
{
    mPlayer = player;
    unk4 = 0;
}

void Application::clearSceneInfo()
{
    mCurrentScene = NULL;
    mSceneObjHolder = NULL;
    mLiveActorKit = NULL;
    mPlayer = NULL;
}

void al::CameraTicket::setCamera(al::Camera* camera)
{
    sead::Vector3f vector;
    mCamera = camera;
    vector = *&sead::Vector3f::zero;
    sead::Vector3f* trans = mId->mTrans;
    if (trans) rp::calcCameraOrigin(&vector, *trans);
    mCamera->unk8 = vector;
}

al::CameraTicket::CameraTicket(al::CameraTicketId* id)
{
    mId = NULL;
    mCamera = NULL;
    mId = new al::CameraTicketId(*id);
}

void rp::endMicLevelInput()
{
    MicLevelInput* micLevelInput = getMicLevelInput();
    if (micLevelInput->mIsActive) {
        micLevelInput->mLevel = 0.0f;
        micLevelInput->mIsActive = false;
    }
}

void al::Scene::drawTopScreen(sead::Camera* camera, sead::Projection* projection, bool isLeftEye)
{
    drawModel(camera, projection, isLeftEye);
    al::LayoutStereoCamera* layoutStereoCamera = rp::getUpperLayoutCamera(mLayoutKit);
    rp::setLayoutProjection(mLayoutKit, isLeftEye, 1);
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\101\203\103\203\122\203\223\201\151\217\343\211\346\226\312\201\152" /* ２Ｄアイコン（上画面） */);
    if (!isLeftEye) {
        mLiveActorKit->mEffectSystem->drawGroup(layoutStereoCamera->mProjectionRight, layoutStereoCamera->mViewRight, 2);
    } else {
        mLiveActorKit->mEffectSystem->drawGroup(layoutStereoCamera->mProjectionLeft, layoutStereoCamera->mViewLeft, 2);
    }
    rp::setLayoutProjection(mLayoutKit, isLeftEye, 0);
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\170\201\133\203\130\201\151\217\343\211\346\226\312\201\152" /* ２Ｄベース（上画面） */);
    al::drawKit(mLiveActorKit, (const char*)data_003B786C);
    if (!isLeftEye) {
        mLiveActorKit->mEffectSystem->drawGroup(layoutStereoCamera->mProjectionRight, layoutStereoCamera->mViewRight, 3);
        return;
    }
    mLiveActorKit->mEffectSystem->drawGroup(layoutStereoCamera->mProjectionLeft, layoutStereoCamera->mViewLeft, 3);
}

void al::Scene::requestStopPlay(s32 frameNum)
{

}

// The sky and the fixed terrain look the same for both eyes, so their commands are recorded once and played twice.
void al::Scene::drawCachedModel()
{
    al::LiveActorKit* liveActorKit = mLiveActorKit;
    if (!liveActorKit) return;
    al::drawKit(liveActorKit, "\202\122\202\143\201\151\213\363\201\152" /* ３Ｄ（空） */);
    al::drawKit(mLiveActorKit, "\202\122\202\143\201\151\214\305\222\350\222\156\214\140\201\152" /* ３Ｄ（固定地形） */);
    al::drawKit(mLiveActorKit, "\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */);
}

void al::Scene::requestStop(s32 frame)
{
    mStopFrame = frame;
    mStopCounter = frame + 1;
}

void al::Scene::kill()
{
    mIsAlive = false;
}

void al::Scene::control()
{

}

void al::Scene::drawBottom()
{
    mLayoutKit->endInit();
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\170\201\133\203\130\201\151\211\272\211\346\226\312\201\152" /* ２Ｄベース（下画面） */);
    mLiveActorKit->mEffectSystem->drawGroup(mLayoutKit->mLayoutSystem->mProjection, sIdentityMatrix34, 4);
    al::drawKit(mLiveActorKit, (const char*)data_003B7814);
    mLiveActorKit->mEffectSystem->drawGroup(mLayoutKit->mLayoutSystem->mProjection, sIdentityMatrix34, 5);
}

void al::Scene::drawMain()
{
    sead::StereoCamera* stereoCamera = mCameraDirector->mStereoCamera;
    drawTopScreen(&stereoCamera->mLeftCamera, &stereoCamera->mLeftProjection, true);
}

void al::Scene::movement()
{
    if (mIsAlive) {
        updateNerve();
        control();
        al::AudioKeeper* audioKeeper = mAudioKeeper;
        if (audioKeeper) audioKeeper->update();
        if (al::isExistSceneAudio()) al::getSceneAudio()->update();
        s32 stopCounter = mStopCounter;
        if (stopCounter > 0) {
            mStopCounter = stopCounter - 1;
            if (stopCounter == 1) mStopFrame = 0;
        }
    }
}

void al::Scene::drawSub()
{
    sead::StereoCamera* stereoCamera = mCameraDirector->mStereoCamera;
    drawTopScreen(&stereoCamera->mRightCamera, &stereoCamera->mRightProjection, false);
}

al::CameraRotator::CameraRotator()
{
    mParam = NULL;
    mAngle = 0.0f;
    mIsEnable = true;
    mDirection = 0;
}

void al::createAreaObjGroups(const al::ByamlIter& allInfos)
{
    s32 infoIters[5];
    constructArray(infoIters, (void*)&construct<al::ByamlIter>, 8, 2);
    for (s32 i = 0; i < 2; i++) {
        ((al::ByamlIter&)allInfos).tryGetIterByKey((al::ByamlIter*)((s32)infoIters + (i << 3)), (const char*)((s32*)&data_003F1AD4)[i]);
    }
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::AreaObjDirector* areaObjDirector = liveActorKit->mAreaObjDirector;
    for (s32 j = 0; j < 2; j++) {
        areaObjDirector->createGroups(*(al::ByamlIter*)((s32)infoIters + (j << 3)));
    }
}

void al::placeAreaObjs(const al::ByamlIter& allInfos)
{
    s32 infoIters[5];
    constructArray(infoIters, (void*)&construct<al::ByamlIter>, 8, 2);
    for (s32 i = 0; i < 2; i++) {
        ((al::ByamlIter&)allInfos).tryGetIterByKey((al::ByamlIter*)((s32)infoIters + (i << 3)), (const char*)((s32*)&data_003F1AD4)[i]);
    }
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::AreaObjDirector* areaObjDirector = liveActorKit->mAreaObjDirector;
    for (s32 j = 0; j < 2; j++) {
        areaObjDirector->placeAreaObjs(*(al::ByamlIter*)((s32)infoIters + (j << 3)));
    }
}

void al::Scene::initAreaObjDirector(s32 a1, s32 a2, s32 a3)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mAreaObjDirector->init((al::AreaObjCreatorEntry*)sAreaObjFactoryEntries, 0x24, a3);
}

s32 al::getCameraTicketKind(const char* categoryName)
{
    s32 i = 0;
    while (!al::isEqualString((const char*)((s32*)&data_003EFA40)[i * 2], categoryName)) {
        i++;
        if (i >= 5) return -1;
    }
    return data_003EFA44[i * 2];
}

void al::CameraDirector::endTicketCamera(al::CameraTicket* ticket)
{
    al::Camera* camera = ticket->mCamera;
    camera->v4();
}

void al::CameraDirector::init(const al::ByamlIter& cameraParam, const al::ByamlIter& railInfos)
{
    s32 b98[33];
    mExceptionCamera->init();
    mDefaultVisionParam->init((al::ByamlIter*)&cameraParam);
    new ((void*)((s32)b98 + 0x68)) al::ByamlIter();
    ((al::ByamlIter&)cameraParam).tryGetIterByKey((al::ByamlIter*)((s32)b98 + 0x68), "CameraParams");
    s32 size = ((al::ByamlIter*)((s32)b98 + 0x68))->getSize();
    for (s32 i = 0; i < size; i++) {
        new ((void*)((s32)b98 + 0x60)) al::ByamlIter();
        ((al::ByamlIter*)((s32)b98 + 0x68))->tryGetIterByIndex((al::ByamlIter*)((s32)b98 + 0x60), i);
        new ((void*)((s32)b98 + 0x70)) al::CameraTicketId(*(al::ByamlIter*)((s32)b98 + 0x60));
        al::CameraTicket* cameraTicket = mTicketHolder->find(*(al::CameraTicketId*)((s32)b98 + 0x70));
        if (cameraTicket && !cameraTicket->mCamera) cameraTicket->initCamera(*(al::ByamlIter*)((s32)b98 + 0x60), railInfos);
    }
    s32 j = 0;
    for (;;) {
        al::CameraTicketHolder* ticketHolder = mTicketHolder;
        if (ticketHolder->mTicketNum <= j) break;
        al::CameraTicket* ticket = ticketHolder->getTicket(j);
        if (!ticket->mCamera) al::createCamera(ticket, "Control", -1);
        j++;
    }
    al::startCameraWithReset(mExceptionCamera->mTicket);
    mCameraAreaUpdater->init();
    al::Camera* camera2 = al::getCurrentCamera();
    camera2->calc();
    new (b98) sead::LookAtCamera();
    al::calcLookAtCamera(camera2, (sead::LookAtCamera*)b98);
    sead::LookAtCamera* lookAtCamera = mLookAtCamera;
    lookAtCamera->mPos.x = field<f32>(b98, 0x34);
    lookAtCamera->mPos.y = field<f32>(b98, 0x38);
    lookAtCamera->mPos.z = field<f32>(b98, 0x3C);
    sead::LookAtCamera* lookAtCamera2 = mLookAtCamera;
    lookAtCamera2->mAt.x = field<f32>(b98, 0x40);
    lookAtCamera2->mAt.y = field<f32>(b98, 0x44);
    lookAtCamera2->mAt.z = field<f32>(b98, 0x48);
    copy<3>((void*)((s32)b98 + 0x58), (void*)((s32)b98 + 0x4C));
    sead::LookAtCamera* lookAtCamera3 = mLookAtCamera;
    al::correctCameraUp((sead::Vector3f*)((s32)b98 + 0x58), &lookAtCamera3->mPos, &lookAtCamera3->mAt);
    sead::LookAtCamera* lookAtCamera4 = mLookAtCamera;
    lookAtCamera4->mUp.x = field<f32>(b98, 0x58);
    lookAtCamera4->mUp.y = field<f32>(b98, 0x5C);
    lookAtCamera4->mUp.z = field<f32>(b98, 0x60);
    f32 x37 = lookAtCamera4->mUp.normalize();
    sead::LookAtCamera* lookAtCamera5 = mLookAtCamera;
    lookAtCamera5->doUpdateMatrix(&lookAtCamera5->mMatrix);
}

void al::startCameraInterpole(al::CameraTicket* ticket)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CameraDirector);
    al::Camera* camera = ticket->mCamera;
    camera->v3();
    s32 interpoleFrame = camera->mInterpoleFrame;
    if (interpoleFrame <= 0) {
        field<u8>(iSceneObj, 0x41) = 1;
    } else if (!((al::CameraInterpole*)field<s32>(iSceneObj, 0x28))->isActive()) {
        sead::LookAtCamera lookAtCamera;
        al::Camera* camera2 = al::getCurrentCamera();
        if (camera2) {
            al::calcLookAtCamera(camera2, &lookAtCamera);
            al::CameraParamVision* cameraParamVision = al::getCameraParamVision(camera2);
            ((al::CameraInterpole*)field<s32>(iSceneObj, 0x28))->start(interpoleFrame, camera, &lookAtCamera, cameraParamVision);
        }
    } else {
        al::CameraInterpole* cameraInterpole = (al::CameraInterpole*)field<s32>(iSceneObj, 0x28);
        cameraInterpole->start(interpoleFrame, camera, (sead::LookAtCamera*)field<s32>(iSceneObj, 0x8), cameraInterpole->mVisionParam);
    }
    field<u8>(iSceneObj, 0x40) = 1;
}

al::CameraTicket* al::CameraDirector::createTicket(const al::CameraTicketId& id)
{
    al::CameraTicket* newTicket;
    al::CameraTicket* cameraTicket = mTicketHolder->find(id);
    if (!cameraTicket) {
        newTicket = new al::CameraTicket((al::CameraTicketId*)&id);
        mTicketHolder->add(newTicket);
        cameraTicket = newTicket;
    }
    return cameraTicket;
}

void al::CameraDirector::createParts()
{
    mLookAtCamera = new sead::LookAtCamera();
    mBaseLookAtCamera = new sead::LookAtCamera();
    mProjection = new sead::PerspectiveProjection();
    sead::StereoCamera* stereoCamera = new sead::StereoCamera();
    mStereoCamera = stereoCamera;
    (stereoCamera)->initialize();
    mStereoCamera->setLimitParallax(10.0f);
    void* defaultVisionParam = operator new(0x14);
    if (defaultVisionParam) {
        field<f32>(defaultVisionParam, 0x0) = 45.0f;
        field<f32>(defaultVisionParam, 0x4) = 200.0f;
        field<f32>(defaultVisionParam, 0x8) = 1.0f;
        field<f32>(defaultVisionParam, 0xC) = 100.0f;
        field<f32>(defaultVisionParam, 0x10) = 30000.0f;
    }
    mDefaultVisionParam = (al::CameraParamVision*)defaultVisionParam;
    mTicketHolder = new al::CameraTicketHolder(0x100);
    mExceptionCamera = new al::ExceptionCamera();
    mSwitcher = new al::CameraSwitcher();
    mInterpole = new al::CameraInterpole();
    mPropellerCamera = new al::PropellerCamera();
    mDashAngleTuner = new al::CameraDashAngleTuner();
    mRotator = new al::CameraRotator();
    mWaver = new al::CameraWaver();
    mCameraAreaUpdater = new al::CameraAreaUpdater();
}

void al::CameraTicket::initCamera(const al::ByamlIter& param, const al::ByamlIter& railInfos)
{
    const char* className;
    className = "";
    ((al::ByamlIter&)param).tryGetStringByKey(&className, "Class");
    const char* className2 = className;
    void* creator = al::findCameraCreator(className2);
    if (!creator) {
        className2 = "Follow";
        creator = al::findCameraCreator(className2);
    }
    al::Camera* camera = (al::Camera*)((s32 (*)(s32))creator)((s32)className2);
    al::setCameraInterpoleFrame(camera, -1);
    camera->setTargetPos(mId->mTrans);
    setCamera(camera);
    camera->load((al::ByamlIter*)&param);
    if (mId->mKind == 2) al::setCameraInterpoleFrame(camera, 0);
    camera->loadRail(railInfos);
}

al::CameraParamVision* al::getDefaultCameraParamVision()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CameraDirector);
    return (al::CameraParamVision*)field<s32>(iSceneObj, 0x18);
}

al::CameraTicketId::CameraTicketId(const al::CameraTicketId& other)
{
    mName = other.mName;
    mPlacementCameraId = other.mPlacementCameraId;
    mKind = other.mKind;
    mTrans = other.mTrans;
}

al::CameraTicketId::CameraTicketId(const char* name, s32 placementCameraId, s32 kind, sead::Vector3f* trans)
{
    mName = name;
    mPlacementCameraId = placementCameraId;
    mKind = kind;
    mTrans = trans;
}

al::CameraTicketId::CameraTicketId(const al::ByamlIter& iter)
{
    const char* category;
    mPlacementCameraId = -1;
    mTrans = NULL;
    mKind = -1;
    mName = (const char*)data_003A8A30;
    ((al::ByamlIter&)iter).tryGetStringByKey(&mName, "UserName");
    mPlacementCameraId = -1;
    ((al::ByamlIter&)iter).tryGetIntByKey(&mPlacementCameraId, "UserGroupId");
    category = (const char*)data_003A8A30;
    ((al::ByamlIter&)iter).tryGetStringByKey(&category, "Category");
    mKind = al::getCameraTicketKind(category);
}

// While an interpolation is already running, the new one starts from the picture shown last.
void al::CameraInterpole::start(s32 frameNum, al::Camera* camera, sead::LookAtCamera* startLookAtCamera, al::CameraParamVision* startVisionParam)
{
    sead::LookAtCamera* startLookAtCamera2 = mStartLookAtCamera;
    copyMatrix(&startLookAtCamera2->mMatrix, &startLookAtCamera->mMatrix);
    startLookAtCamera2->mPos = startLookAtCamera->mPos;
    startLookAtCamera2->mAt = startLookAtCamera->mAt;
    startLookAtCamera2->mUp = startLookAtCamera->mUp;
    al::CameraParamVision* startVisionParam2 = mStartVisionParam;
    startVisionParam2->mFovyDegree = al::getSceneCameraFovyDegree();
    al::CameraParamVision* startVisionParam3 = mStartVisionParam;
    f32 nearClipDistance = startVisionParam->mNearClipDistance;
    al::CameraParamVision* cameraParamVision = al::getCameraParamVision(camera);
    f32 nearClipDistance2 = cameraParamVision->mNearClipDistance;
    if (nearClipDistance < nearClipDistance2) nearClipDistance2 = nearClipDistance;
    startVisionParam3->mNearClipDistance = nearClipDistance2;
    al::CameraParamVision* startVisionParam4 = mStartVisionParam;
    f32 farClipDistance = startVisionParam->mFarClipDistance;
    al::CameraParamVision* cameraParamVision2 = al::getCameraParamVision(camera);
    f32 farClipDistance2 = cameraParamVision2->mFarClipDistance;
    if (farClipDistance > farClipDistance2) farClipDistance2 = farClipDistance;
    startVisionParam4->mFarClipDistance = farClipDistance2;
    mStartVisionParam->mStereovisionDistance = startVisionParam->mStereovisionDistance;
    mStartVisionParam->mStereovisionDepth = startVisionParam->mStereovisionDepth;
    al::CameraParamVision* startVisionParam5 = mStartVisionParam;
    al::CameraParamVision* visionParam = mVisionParam;
    f32 fovyDegree = startVisionParam5->mFovyDegree;
    f32 stereovisionDistance = startVisionParam5->mStereovisionDistance;
    f32 stereovisionDepth = startVisionParam5->mStereovisionDepth;
    f32 nearClipDistance3 = startVisionParam5->mNearClipDistance;
    visionParam->mFarClipDistance = startVisionParam5->mFarClipDistance;
    visionParam->mFovyDegree = fovyDegree;
    visionParam->mStereovisionDistance = stereovisionDistance;
    visionParam->mStereovisionDepth = stereovisionDepth;
    visionParam->mNearClipDistance = nearClipDistance3;
    mFrame = 0;
    mFrameNum = frameNum;
}

void al::CameraInterpole::reset()
{
    mFrameNum = 0;
    mFrame = 0;
}

void al::CameraInterpole::update(sead::LookAtCamera* lookAtCamera)
{
    sead::Vector3f up;
    sead::Vector3f pos;
    sead::Vector3f at;
    sead::Vector3f cross;
    s32 nextFrame;
    f32 z;
    if (mFrameNum <= mFrame) {
        nextFrame = 0;
        mFrameNum = nextFrame;
    } else {
        pos = *&sead::Vector3f::zero;
        f32 x = sead::Vector3f::zero.x;
        f32 y = sead::Vector3f::zero.y;
        at.z = sead::Vector3f::zero.z;
        at.x = x;
        at.y = y;
        up = *&sead::Vector3f::ey;
        f32 rate = al::easeByRate((f32)mFrame / (f32)mFrameNum);
        al::lerpVec(&pos, mStartLookAtCamera->mPos, lookAtCamera->mPos, rate);
        al::lerpVec(&at, mStartLookAtCamera->mAt, lookAtCamera->mAt, rate);
        sead::Vector3f* vector3f = &mStartLookAtCamera->mUp;
        f32 cosine = vector3f->x * lookAtCamera->mUp.x + vector3f->y * lookAtCamera->mUp.y + vector3f->z * lookAtCamera->mUp.z;
        crossProduct(&cross, vector3f, &lookAtCamera->mUp);
        f32 crossX = cross.x;
        f32 y2 = cross.y;
        z = cross.z;
        f32 angle = atan2F(__builtin_sqrtf(crossX * crossX + y2 * y2 + z * z), cosine);
        al::rotateVecToVec(&up, &mStartLookAtCamera->mUp, &lookAtCamera->mUp, angle * 57.295776f * rate);
        lookAtCamera->mPos = pos;
        lookAtCamera->mAt = at;
        lookAtCamera->mUp = up;
        lookAtCamera->mUp.normalize();
        al::Camera* camera = al::getCurrentCamera();
        f32 fovyDegree = al::lerpValue(rate, mStartVisionParam->mFovyDegree, al::getCameraParamVision(camera)->mFovyDegree);
        f32 stereovisionDistance = al::lerpValue(rate, mStartVisionParam->mStereovisionDistance, al::getCameraParamVision(camera)->mStereovisionDistance);
        f32 stereovisionDepth = al::lerpValue(rate, mStartVisionParam->mStereovisionDepth, al::getCameraParamVision(camera)->mStereovisionDepth);
        mVisionParam->mFovyDegree = fovyDegree;
        mVisionParam->mStereovisionDistance = stereovisionDistance;
        mVisionParam->mStereovisionDepth = stereovisionDepth;
        nextFrame = mFrame + 1;
    }
    mFrame = nextFrame;
}

al::CameraInterpole::CameraInterpole()
{
    mFrameNum = 0;
    mFrame = 0;
    mVisionParam = NULL;
    mStartLookAtCamera = NULL;
    mStartVisionParam = NULL;
    mVisionParam = new al::CameraParamVision();
    void* startLookAtCamera = operator new(0x58);
    if (startLookAtCamera) {
        void* newLookAtCamera = startLookAtCamera;
        field<s32>(startLookAtCamera, 0x0) = (s32)data_003DA854;
        nn::math::MTX34Copy((sead::Matrix34f*)((u8*)startLookAtCamera + 0x4), &sIdentityMatrix34);
        field<s32>(newLookAtCamera, 0x0) = (s32)data_003D9628;
        field<f32>(newLookAtCamera, 0x34) = 0.0f;
        field<f32>(newLookAtCamera, 0x38) = 0.0f;
        field<f32>(newLookAtCamera, 0x3C) = 10.0f;
        field<f32>(newLookAtCamera, 0x40) = 0.0f;
        field<f32>(newLookAtCamera, 0x44) = 0.0f;
        field<f32>(newLookAtCamera, 0x48) = 0.0f;
        field<f32>(newLookAtCamera, 0x4C) = 0.0f;
        field<f32>(newLookAtCamera, 0x50) = 1.0f;
        startLookAtCamera = newLookAtCamera;
        field<f32>(newLookAtCamera, 0x54) = 0.0f;
    }
    mStartLookAtCamera = (sead::LookAtCamera*)startLookAtCamera;
    mStartVisionParam = new al::CameraParamVision();
}

al::CameraWaver::CameraWaver()
{
    mFrame = 0;
    mIsEnable = true;
}

al::BgmPlayParamList* getBgmPlayParamList()
{
    SoundSystem* soundSystem = getSoundSystem();
    return soundSystem->mBgmPlayer->mPlayParamList;
}

void SoundSystem::resumeBgm()
{
    ::resumeBgm();
}

al::SceneObjHolder* createSceneObjHolder()
{
    return (al::SceneObjHolder*)new al::SceneObjHolder((void*)&createSceneObjByIndex, 0x17);
}

void al::CameraAreaUpdater::init()
{
    if (al::isExistAreaObjGroup(data_003EFA88)) {
        sead::Vector3f* vector3f = &rp::getPlayerPos();
        al::AreaObj* areaObj = al::findAreaObj(data_003EFA88, *vector3f);
        mCurrentArea = areaObj;
        if (areaObj) al::startCameraWithReset((al::CameraTicket*)field<s32>(areaObj, 0x4C));
    }
}

void al::CameraAreaUpdater::update()
{
    al::AreaObj* areaObj = al::findAreaObj("CameraArea", rp::getPlayerPos());
    al::AreaObj* currentArea = mCurrentArea;
    if (currentArea != areaObj) {
        if (currentArea) al::endCamera((al::CameraTicket*)field<s32>(currentArea, 0x4C));
        if (areaObj) al::startCamera((al::CameraTicket*)field<s32>(areaObj, 0x4C));
        mCurrentArea = areaObj;
    }
}

al::CameraAreaUpdater::CameraAreaUpdater()
{
    mCurrentArea = NULL;
}

al::CameraTicket* al::CameraTicketHolder::find(const al::CameraTicketId& id)
{
    s32 i = 0;
    if (mTicketNum > 0) {
        while (!mTickets[i]->mId->isEqual(id)) {
            i++;
            if (mTicketNum <= i) return NULL;
        }
        return mTickets[i];
    }
    return NULL;
}

void al::CameraTicketHolder::add(al::CameraTicket* ticket)
{
    mTickets[mTicketNum] = ticket;
    mTicketNum++;
}

al::CameraTicketHolder::CameraTicketHolder(s32 maxTicketNum)
{
    mMaxTicketNum = maxTicketNum;
    mTickets = NULL;
    mTicketNum = 0;
    mTickets = (al::CameraTicket**)operator new[](maxTicketNum << 2);
}

void al::initLiveActorKit(al::LiveActorKit* kit)
{
    al::getApplication()->mLiveActorKit = kit;
}

al::EffectDataTable* al::getEffectDataTable()
{
    Application* application = al::getApplication();
    return application->mEffectDataTable;
}

void al::Scene::initSceneObjHolder()
{
    al::SceneObjHolder* sceneObjHolder = createSceneObjHolder();
    mSceneObjHolder = sceneObjHolder;
    al::getApplication()->mSceneObjHolder = sceneObjHolder;
}

void al::SceneAudio::init(const char* stageName, s32 scenario)
{
    const char* bgmStageName = stageName;
    al::setSoundEnvironment("\222\312\217\355" /* 通常 */, 0);
    if (al::isEqualSubString(bgmStageName, "MysteryBoxRare")) {
        bgmStageName = "MysteryBoxRare";
    } else if (al::isEqualSubString(bgmStageName, "MysteryBox")) {
        bgmStageName = "MysteryBox";
    } else if (al::isEqualSubString(bgmStageName, "KinopioGameOver")) {
        bgmStageName = "KinopioGameOver";
    }
    al::BgmPlayParamList* bgmPlayParamList = getBgmPlayParamList();
    mBgmDirector->init(bgmStageName, scenario, bgmPlayParamList);
}

void al::SceneAudio::finalize()
{
    if (mSoundModifier) {
        al::SoundDirector* soundDirector = al::getSoundDirector();
        soundDirector->removeModifier((al::SoundModifier*)mSoundModifier);
        mSoundModifier = NULL;
    }
}

void al::startCameraWithReset(al::CameraTicket* ticket)
{
    al::getCameraDirector()->mIsRequestReset = true;
    al::CameraDirector* cameraDirector = al::getCameraDirector();
    cameraDirector->mSwitcher->start(ticket);
}

void al::CameraSwitcher::start(al::CameraTicket* ticket)
{
    al::CameraTicket* currentTicket = mCurrentTicket;
    if (currentTicket) {
        s32 currentKind = al::getCameraTicketKind(currentTicket);
        if (currentKind > al::getCameraTicketKind(ticket)) {
            al::CameraTicket** waitTickets = mWaitTickets;
            if (!*waitTickets) {
                *waitTickets = ticket;
                return;
            }
            if (!waitTickets[1]) {
                waitTickets[1] = ticket;
                return;
            }
            if (!waitTickets[2]) {
                waitTickets[2] = ticket;
                return;
            }
            if (!waitTickets[3]) {
                waitTickets[3] = ticket;
                return;
            }
            if (!waitTickets[4]) waitTickets[4] = ticket;
            return;
        }
        al::CameraTicket* currentTicket2 = mCurrentTicket;
        if (currentTicket2) {
            al::CameraTicket** waitTickets2 = mWaitTickets;
            if (!*waitTickets2) {
                *waitTickets2 = currentTicket2;
            } else if (!waitTickets2[1]) {
                waitTickets2[1] = currentTicket2;
            } else if (!waitTickets2[2]) {
                waitTickets2[2] = currentTicket2;
            } else if (!waitTickets2[3]) {
                waitTickets2[3] = currentTicket2;
            } else if (!waitTickets2[4]) {
                waitTickets2[4] = currentTicket2;
            }
            al::endCameraTicket(mCurrentTicket);
        }
    }
    al::startCameraInterpole(ticket);
    mCurrentTicket = ticket;
}

al::CameraSwitcher::CameraSwitcher()
{
    mCurrentTicket = NULL;
    mWaitTickets = NULL;
    void* waitTickets = operator new[](0x14);
    mWaitTickets = (al::CameraTicket**)waitTickets;
    field<s32>(waitTickets, 0x0) = 0;
    mWaitTickets[1] = NULL;
    mWaitTickets[2] = NULL;
    mWaitTickets[3] = NULL;
    mWaitTickets[4] = NULL;
}

// The camera shown while no other one is active.
void al::ExceptionCamera::init()
{
    al::CameraTicket* cameraTicket = al::initCameraTicket("\227\341\212\117" /* 例外 */, 0, 0, NULL);
    mTicket = cameraTicket;
    al::createCamera(cameraTicket, "FixAllSpot", -1);
    mTicket->mCamera->invalidateAngleParams();
}

al::ExceptionCamera::ExceptionCamera()
{
    mTicket = NULL;
}

void al::SceneAudio::initListenerUpdater(al::SoundListenerTarget* target)
{
    al::SoundListenerUpdater* listenerUpdater = new al::SoundListenerUpdater();
    mListenerUpdater = listenerUpdater;
    field<s32>(listenerUpdater, 0x4) = (s32)target;
}

void al::SoundListenerUpdater::update()
{
    mListenerList->update(mTarget);
    al::setSoundListenerMatrix(&mListenerList->getListener(0)->mMatrix);
}

al::SoundListenerUpdater::SoundListenerUpdater()
{
    mListenerList = NULL;
    mTarget = NULL;
    mListenerList = al::getSoundListenerList();
}

void al::FogDirector::init(const al::ByamlIter& fogParam)
{
    const char* fogTypeName;
    f32 g;
    f32 b;
    if (((al::ByamlIter&)fogParam).isValid()) {
        fogTypeName = NULL;
        ((al::ByamlIter&)fogParam).tryGetStringByKey(&fogTypeName, "FogType");
        ((al::ByamlIter&)fogParam).tryGetFloatByKey(&mDefaultParam.mDensity, "Density");
        ((al::ByamlIter&)fogParam).tryGetFloatByKey(&mDefaultParam.mMinDepth, "MinDepth");
        ((al::ByamlIter&)fogParam).tryGetFloatByKey(&mDefaultParam.mMaxDepth, "MaxDepth");
        ((al::ByamlIter&)fogParam).tryGetIntByKey(&mDefaultParam.mInterpoleFrame, "InterpFrame");
        ((al::ByamlIter&)fogParam).tryGetFloatByKey(&mDefaultParam.mColor.r, "ColorR");
        ((al::ByamlIter&)fogParam).tryGetFloatByKey(&mDefaultParam.mColor.g, "ColorG");
        ((al::ByamlIter&)fogParam).tryGetFloatByKey(&mDefaultParam.mColor.b, "ColorB");
        s32 i = 0;
        g = mDefaultParam.mColor.g;
        b = mDefaultParam.mColor.b;
        f32 a = mDefaultParam.mColor.a;
        f32 density = mDefaultParam.mDensity;
        f32 minDepth = mDefaultParam.mMinDepth;
        f32 maxDepth = mDefaultParam.mMaxDepth;
        f32 interpoleFrame = flt(mDefaultParam.mInterpoleFrame);
        mCurrentParam.mColor.r = mDefaultParam.mColor.r;
        mCurrentParam.mColor.g = g;
        mCurrentParam.mColor.b = b;
        mCurrentParam.mColor.a = a;
        mCurrentParam.mDensity = density;
        mCurrentParam.mMinDepth = minDepth;
        mCurrentParam.mMaxDepth = maxDepth;
        (f32&)mCurrentParam.mInterpoleFrame = interpoleFrame;
        do {
            if (al::isEqualString((const char*)((s32*)&data_003AEAC8)[i * 2], fogTypeName)) {
                mFogType = (FogType)data_003AEACC[i * 2];
                break;
            }
            i++;
        } while (i < 3);
        ((al::ByamlIter&)fogParam).tryGetIterByKey(&mFogAreas, "FogAreas");
    }
}

void al::AreaObjGroup::createCountedBuffer()
{
    s32 maxAreaObjNum = mMaxAreaObjNum;
    if (maxAreaObjNum > 0) mAreaObjs = (al::AreaObj**)operator new[](maxAreaObjNum << 2);
}

void al::AreaObjGroup::addMaxAreaObjNum()
{
    mMaxAreaObjNum++;
}

al::SceneCameraInfo::SceneCameraInfo()
{
    mLookAtCamera = NULL;
    mProjection = NULL;
    unk8 = 0;
    unkC = 0;
    mStereoCamera = NULL;
}

void al::EffectSystem::registerExecutor()
{
    for (s32 i = 0; mGroupNum > i; i++) {
        al::registerExecutorUser(mDrawers[i], (const char*)((s32*)&data_003E2624)[i]);
    }
}

void al::LiveActorKit::init()
{
    al::ModelRenderer* modelRenderer = new al::ModelRenderer();
    mModelRenderer = modelRenderer;
    (modelRenderer)->init();
    al::ExecuteDirector* executeDirector = new al::ExecuteDirector(mMaxActorNum);
    mExecuteDirector = executeDirector;
    field<s32>(executeDirector, 0x14) = (s32)mModelRenderer->mRenderContext;
    al::LayoutSystem* layoutSystem = mLayoutSystem;
    if (layoutSystem) mExecuteDirector->mLayoutSystem = layoutSystem;
    mExecuteDirector->init();
    mModelRenderer->createShaderSetters();
    mHitSensorDirector = new al::HitSensorDirector();
    if (!mEffectSystem) {
        al::EffectSystem* effectSystem = new al::EffectSystem();
        al::EffectDataTable* effectDataTable = mEffectDataTable;
        mEffectSystem = effectSystem;
        if (effectDataTable) field<s32>(effectSystem, 0x4) = (s32)effectDataTable;
        mEffectSystem->init();
    }
    mFogDirector = new al::FogDirector();
    mLightDirector = new al::LightDirector();
    void* p11 = operator new(16);
    if (p11) func_001E5B48((al::ProjTex1dMatrix*)p11);
    unk1C = (al::ProjTex1dMatrix*)p11;
    mSceneCameraInfo = new al::SceneCameraInfo();
    mClippingDirector = new al::ClippingDirector(mMaxActorNum);
    mCollisionDirector = new al::CollisionDirector();
    mStageSwitchDirector = new al::StageSwitchDirector();
    mAreaObjDirector = new al::AreaObjDirector();
    mShadowVolumeColor = new al::ShadowVolumeColor();
}

al::LiveActorKit::LiveActorKit(s32 maxActorNum)
{
    mExecuteDirector = NULL;
    mMaxActorNum = maxActorNum;
    mEffectSystem = NULL;
    mEffectDataTable = NULL;
    mModelRenderer = NULL;
    mFogDirector = NULL;
    mLightDirector = NULL;
    unk1C = NULL;
    mSceneCameraInfo = NULL;
    mClippingDirector = NULL;
    mCollisionDirector = NULL;
    mHitSensorDirector = NULL;
    mShadowVolumeColor = NULL;
    mStageSwitchDirector = NULL;
    mAreaObjDirector = NULL;
    mAllActors = NULL;
    mLayoutSystem = NULL;
    mAllActors = new al::LiveActorGroup("\221\123\202\304\202\314\203\101\203\116\203\136\201\133" /* 全てのアクター */, mMaxActorNum);
}

al::LiveActorKit::~LiveActorKit()
{
    al::ExecuteDirector* executeDirector = mExecuteDirector;
    if (executeDirector) {
        executeDirector->~ExecuteDirector();
        operator delete(executeDirector);
    }
    al::ModelRenderer* modelRenderer = mModelRenderer;
    if (modelRenderer) operator delete(modelRenderer);
    mEffectSystem->finalize();
}

void al::SeEmitter::update()
{
    void* source = mSource;
    vcall<void>(source, 0x4);
}

al::SeEmitter::SeEmitter(al::SeEmitterInfo* info, al::JointMtxFinder* jointMtxFinder, S_001C21AC* source, al::SeEmitterSourceFactory* sourceFactory)
{
    sead::Matrix34f* mtxAddress;
    S_001C21AC* soundSource;
    void* newSource;
    void* followSource;
    mSource = NULL;
    mInfo = info;
    const char* jointName = info->mJointName;
    sead::Matrix34f* baseMtx = NULL;
    if (!jointName) {
        al::SoundPosition3DMtx* soundPosition3DMtx = sead::DynamicCast<al::SoundPosition3DMtx>((al::SoundPosition*)source);
        al::SoundPosition3DMtx* mtxSource = soundPosition3DMtx ? soundPosition3DMtx : soundPosition3DMtx;
        if (!mtxSource) goto L32;
        mtxAddress = mtxSource->getMtxPtr();
    } else {
        mtxAddress = jointMtxFinder->getJointMtxPtr(jointName);
    }
    baseMtx = mtxAddress;
L32:;
    bool v = mInfo->isExistOffset();
    if (!v) {
        soundSource = source;
    } else {
        al::SeEmitterInfo* info2 = mInfo;
        soundSource = source;
        if (&info2->mOffset) {
            if (!baseMtx) goto L54;
            void* offsetSource = operator new(0x18);
            if (!offsetSource) goto L53;
            new (offsetSource) al::SoundPosition3DOffset(baseMtx, &info2->mOffset);
            newSource = offsetSource;
            goto L51;
        }
    }
    if (!baseMtx) goto L54;
    followSource = operator new(0x14);
    if (followSource) {
        new (followSource) al::SoundPosition3DMtxPtr(baseMtx);
        newSource = followSource;
        goto L51;
    }
L53:;
    soundSource = NULL;
    goto L54;
L51:;
    soundSource = (S_001C21AC*)newSource;
L54:;
    mSource = sourceFactory->createEmitter((al::SoundPosition*)soundSource, (al::SoundSource*)field<s32>(mInfo, 0x18));
}

void al::ClippingDirector::endInit()
{
    mViewGroupHolder->endInit();
}

void al::ActorInitInfo::init(const al::ByamlIter& placementInfo, al::LayoutInitInfo* layoutInitInfo, al::ExecuteDirector* executeDirector, al::EffectSystem* effectSystem)
{
    mEffectSystem = effectSystem;
    mPlacementInfo = (al::ByamlIter*)&placementInfo;
    mLayoutInitInfo = layoutInitInfo;
    mExecuteDirector = executeDirector;
    mClippingViewId = alPlacementFunction::getClippingViewId(placementInfo);
}

void al::AreaLight::load(const al::ByamlIter& iter)
{
    al::ByamlIter playerLightIter;
    ((al::ByamlIter&)iter).tryGetStringByKey(&mName, "Name");
    ((al::ByamlIter&)iter).tryGetIntByKey(&mInterpolateStep, "Interpolate Frame");
    if (((al::ByamlIter&)iter).tryGetIterByKey(&playerLightIter, "Player Light")) mPlayerLight.load(playerLightIter);
    if (((al::ByamlIter&)iter).tryGetIterByKey(&playerLightIter, "Obj Light")) mCharaLight.load(playerLightIter);
    if (((al::ByamlIter&)iter).tryGetIterByKey(&playerLightIter, "MapObj Light")) mObjLight.load(playerLightIter);
}

al::AreaLight::AreaLight(const char* name)
    : mPlayerLight(sDefaultPlayerLightParam), mCharaLight(sDefaultCharaLightParam), mObjLight(sDefaultObjLightParam)
{
    mName = name;
    mInterpolateStep = 0xA;
}

void al::SoundListener::setPoser(const sead::SafeString& name)
{
    s32 i = 0;
    if (mPosers.mPtrNum > 0) {
        for (;;) {
            al::SoundListenerPoser* soundListenerPoser = mPosers.at(i);
            bool isSame = al::isEqualString(soundListenerPoser->getName(), name);
            if (isSame) break;
            i++;
            if (mPosers.mPtrNum <= i) return;
        }
        mPoserIndex = i;
    }
}

void al::SoundListenerList::update(al::SoundListenerTarget* target)
{
    al::SoundListener* listener = *mListeners.ptrs();
    s32 poserIndex = listener->mPoserIndex;
    al::SoundListenerPoser* soundListenerPoser = listener->mPosers.at(poserIndex);
    soundListenerPoser->calcPose(&listener->mMatrix, &listener->mCenter, target);
}

void al::StageBgmInfo::init(const char* stageName, s32 scenario)
{
    s32 b70[19];
    field<s32>(b70, 0x20) = 0;
    al::Resource* resource = al::findOrCreateResource("SoundData/BgmTable");
    field<s32>(b70, 0xC) = (s32)"StageDefaultBgmList";
    new ((void*)((s32)b70 + 0x28)) al::ByamlIter(resource->getByml("StageDefaultBgmList"));
    new ((void*)((s32)b70 + 0x18)) al::ByamlIter();
    ((al::ByamlIter*)((s32)b70 + 0x28))->tryGetIterByKey((al::ByamlIter*)((s32)b70 + 0x18), "StageDefaultBgmList");
    s32 size = ((al::ByamlIter*)((s32)b70 + 0x18))->getSize();
    field<s32>(b70, 0x38) = -1;
    s32 i = 0;
    field<s32>(b70, 0x24) = 0;
    if (size > 0) {
        for (;;) {
            new ((void*)((s32)b70 + 16)) al::ByamlIter();
            ((al::ByamlIter*)((s32)b70 + 0x18))->tryGetIterByIndex((al::ByamlIter*)((s32)b70 + 16), i);
            ((al::ByamlIter*)((s32)b70 + 16))->tryGetStringByKey((const char**)((s32)b70 + 0x24), "StageName");
            if (al::isEqualString((const char*)field<s32>(b70, 0x24), stageName) && (!((al::ByamlIter*)((s32)b70 + 16))->tryGetIntByKey((s32*)((s32)b70 + 0x38), "Scenario") || field<s32>(b70, 0x38) == scenario)) break;
            i++;
            if (i >= size) goto L47;
        }
        ((al::ByamlIter*)((s32)b70 + 16))->tryGetStringByKey((const char**)((s32)b70 + 32), "BgmLabel");
    }
L47:;
    new ((void*)((s32)b70 + 0x28)) al::ByamlIter(resource->getByml("StageBgmList"));
    new ((void*)((s32)b70 + 0x38)) al::ByamlIter();
    ((al::ByamlIter*)((s32)b70 + 0x28))->tryGetIterByKey((al::ByamlIter*)((s32)b70 + 0x38), "StageBgmList");
    mIsAlwaysHurryUp = false;
    mIsNoPlayStageAuto = false;
    s32 size3 = ((al::ByamlIter*)((s32)b70 + 0x38))->getSize();
    s32 j = 0;
    if (size3 > 0) {
        for (;;) {
            field<s32>(b70, 0xC) = -1;
            field<s32>(b70, 0x4) = 0;
            new ((void*)((s32)b70 + 16)) al::ByamlIter();
            ((al::ByamlIter*)((s32)b70 + 0x38))->tryGetIterByIndex((al::ByamlIter*)((s32)b70 + 16), j);
            ((al::ByamlIter*)((s32)b70 + 16))->tryGetStringByKey((const char**)((s32)b70 + 4), "StageName");
            if (al::isEqualString((const char*)field<s32>(b70, 0x4), stageName) && (!((al::ByamlIter*)((s32)b70 + 16))->tryGetIntByKey((s32*)((s32)b70 + 0xC), "Scenario") || field<s32>(b70, 0xC) == scenario)) break;
            j++;
            if (j >= size3) goto L87;
        }
        ((al::ByamlIter*)((s32)b70 + 16))->tryGetBoolByKey(&mIsAlwaysHurryUp, "IsAlwaysHurryUp");
        ((al::ByamlIter*)((s32)b70 + 16))->tryGetBoolByKey(&mIsNoPlayStageAuto, "IsNoPlayStageAuto");
    }
L87:;
    initLineInfos(stageName, scenario, *(al::ByamlIter*)((s32)b70 + 0x38), (const char*)field<s32>(b70, 0x20));
    new ((void*)((s32)b70 + 64)) al::ByamlIter();
    ((al::ByamlIter*)((s32)b70 + 0x28))->tryGetIterByKey((al::ByamlIter*)((s32)b70 + 64), "KindNumList");
    new ((void*)((s32)b70 + 16)) al::ByamlIter();
    s32 size5 = ((al::ByamlIter*)((s32)b70 + 64))->getSize();
    mKindIndices = (al::BgmKindIndex*)operator new[](size5 << 3);
    mKindIndexNum = size5;
    s32 k = 0;
    if (size5 > 0) {
        do {
            new (b70) al::ByamlIter();
            ((al::ByamlIter*)((s32)b70 + 64))->tryGetIterByIndex((al::ByamlIter*)b70, k);
            ((al::ByamlIter*)b70)->tryGetStringByKey((const char**)((s32)b70 + 0xC), "Kind");
            ((al::ByamlIter*)b70)->tryGetIntByKey((s32*)((s32)b70 + 0x24), "Idx");
            mKindIndices[k].mKind = (const char*)field<s32>(b70, 0xC);
            s32 indexOffset = (k << 3) + 4;
            k++;
            field<s32>(mKindIndices, indexOffset) = field<s32>(b70, 0x24);
        } while (k < size5);
    }
}

al::StageBgmInfo::StageBgmInfo()
{
    mStageLine = NULL;
    mMiniGameLine = NULL;
    mStarLine = NULL;
    mFanfareLine = NULL;
    mNoteObjLine = NULL;
    mKindIndices = NULL;
    mKindIndexNum = 0;
    mIsAlwaysHurryUp = false;
    mIsNoPlayStageAuto = false;
}

void al::LightDirector::initStageLight(const al::ByamlIter& lightParam)
{
    if (((al::ByamlIter&)lightParam).isValid()) {
        al::ByamlIter stageLightIter;
        ((al::ByamlIter&)lightParam).tryGetIterByKey(&stageLightIter, "Stage Light");
        mDefaultAreaLight->load(stageLightIter);
        ((al::ByamlIter&)lightParam).tryGetIterByKey(&stageLightIter, "Stage Map Light");
        mDefaultMapLight->mLight.load(stageLightIter);
    }
}

void al::LightDirector::initAreaLightNameTable(const al::ByamlIter& iter)
{
    if (!((al::ByamlIter&)iter).isValid()) return;
    al::ByamlIter* nameTableIter = new al::ByamlIter();
    mAreaLightNameIter = nameTableIter;
    ((al::ByamlIter&)iter).tryGetIterByKey(nameTableIter, "AreaId LightName Table");
}

void al::LightDirector::initMapLightNameTable(const al::ByamlIter& iter)
{
    if (!((al::ByamlIter&)iter).isValid()) return;
    al::ByamlIter* nameTableIter = new al::ByamlIter();
    mMapLightObjectIter = nameTableIter;
    ((al::ByamlIter&)iter).tryGetIterByKey(nameTableIter, "ModelName MapLightName Table");
}

void al::LightDirector::initAreaLightIds()
{
    const char* b2c[2];
    al::AreaLightId* areaLightId;
    al::AreaLight* areaLights;
    void* i = (void*)al::getAreaObjGroup("LightArea");
    al::AreaObjGroup* areaObjGroup = (al::AreaObjGroup*)i;
    if (areaObjGroup) {
        s32 areaObjNum = areaObjGroup->mAreaObjNum;
        if (areaObjNum > 0) {
            i = allocFromHeap(areaObjNum << 3, NULL, 4);
            if (i) constructArray(i, (void*)&construct<al::AreaLightId>, 8, areaObjNum);
            if (i) {
                mAreaLightIdNum = 0;
                mAreaLightIds = (al::AreaLightId*)i;
                mMaxAreaLightIdNum = areaObjNum;
                mFirstAreaLightIdIndex = 0;
            }
        }
        for (s32 j = 0; j < areaObjNum; j++) {
            i = (void*)al::getAreaObjArg0(areaObjGroup->getAreaObj(j));
            void* areaId = i;
            if ((s32)i != -1) {
                s32 areaLightIdNum = mAreaLightIdNum;
                i = NULL;
                if (areaLightIdNum > 0) {
                    al::AreaLightId* areaLightIds = mAreaLightIds;
                    do {
                        if ((u32)areaLightIdNum <= (u32)(s32)i) {
                            areaLightId = areaLightIds;
                        } else {
                            s32 maxAreaLightIdNum = mMaxAreaLightIdNum;
                            s32 idIndex = (s32)((u8*)i + mFirstAreaLightIdIndex);
                            if (maxAreaLightIdNum <= idIndex) idIndex -= maxAreaLightIdNum;
                            areaLightId = &areaLightIds[idIndex];
                        }
                        if ((u32)areaLightId->mLightId == (u32)(s32)areaId) goto L75;
                        i = (u8*)i + 0x1;
                    } while (areaLightIdNum > (s32)i);
                }
                sead::FormatFixedSafeString<128> lightIdKey("LightAreaId %04d", (s32)areaId);
                b2c[0] = NULL;
                if (mAreaLightNameIter) {
                    const char* key = lightIdKey.cstr();
                    mAreaLightNameIter->tryGetStringByKey((const char**)b2c, key);
                    i = (void*)b2c[0];
                    if (i) {
                        b2c[1] = (const char*)i;
                        s32 areaLightNum = mAreaLightNum;
                        s32 k = 0;
                        if (areaLightNum <= 0) goto L75;
                        for (;;) {
                            if ((u32)mAreaLightNum <= (u32)k) {
                                areaLights = mAreaLights;
                            } else {
                                s32 maxAreaLightNum = mMaxAreaLightNum;
                                al::AreaLight* areaLights2 = mAreaLights;
                                s32 lightIndex = mFirstAreaLightIndex + k;
                                if (maxAreaLightNum <= lightIndex) lightIndex -= maxAreaLightNum;
                                areaLights = &areaLights2[lightIndex];
                            }
                            i = (void*)al::isEqualString(areaLights->mName, b2c[1]);
                            if (i) break;
                            k++;
                            if (k >= areaLightNum) goto L75;
                        }
                    }
                }
                s32 areaLightIdNum2 = mAreaLightIdNum;
                s32 maxAreaLightIdNum2 = mMaxAreaLightIdNum;
                s32 v11 = (s32)b2c[0];
                i = &mAreaLightIds;
                if (areaLightIdNum2 < maxAreaLightIdNum2) {
                    field<s32>(i, 0xC) = areaLightIdNum2 + 1;
                    s32 idsAddress = field<s32>(i, 0x0);
                    s32 newIdIndex = areaLightIdNum2 + field<s32>(i, 0x8);
                    if (newIdIndex >= maxAreaLightIdNum2) newIdIndex -= maxAreaLightIdNum2;
                    i = (void*)(idsAddress + (newIdIndex << 3));
                    field<s32>(i, 0x0) = (s32)areaId;
                    field<s32>(i, 0x4) = v11;
                }
            }
        L75:;
        }
    }
}

// Loads every light of ObjectData/LightDataArea and LightDataMap and sorts them by name.
al::LightDirector::LightDirector()
    : mDefaultAreaLight(new al::AreaLight("\203\130\203\145\201\133\203\127\203\146\203\164\203\110\203\213\203\147\203\211\203\103\203\147" /* ステージデフォルトライト */)), mDefaultMapLight(new al::MapLight("\203\130\203\145\201\133\203\127\203\146\203\164\203\110\203\213\203\147\222\156\214\140\203\211\203\103\203\147" /* ステージデフォルト地形ライト */))
{
    sead::Color4f color10;
    sead::Color4f color9;
    sead::Color4f color8;
    sead::Color4f color7;
    sead::Color4f color6;
    sead::Vector3f gameOverDirection;
    sead::Color4f color5;
    sead::Color4f color4;
    sead::Color4f color3;
    sead::Color4f color2;
    sead::Color4f color;
    sead::Vector3f blackDirection;
    s32 b25c[75];
    nw::gfx::SceneNodeDescription sceneNodeDescription2;
    nw::gfx::SceneNodeDescription sceneNodeDescription;
    al::AreaLight* areaLights2;
    al::AreaLight* areaLights3;
    al::MapLight* mapLights2;
    al::MapLight* mapLights4;
    mAreaLights = NULL;
    mMaxAreaLightNum = 0;
    mFirstAreaLightIndex = 0;
    mAreaLightNum = 0;
    mMapLights = NULL;
    mMaxMapLightNum = 0;
    mFirstMapLightIndex = 0;
    mMapLightNum = 0;
    mAreaLightIds = NULL;
    mMaxAreaLightIdNum = 0;
    mFirstAreaLightIdIndex = 0;
    mAreaLightIdNum = 0;
    mAreaLightNameIter = NULL;
    mMapLightObjects = NULL;
    mMaxMapLightObjectNum = 0;
    mFirstMapLightObjectIndex = 0;
    mMapLightObjectNum = 0;
    if (unk4C) {
        mMapLightObjectNum = 0;
        mMapLightObjects = &unk4C[0];
        mMaxMapLightObjectNum = 128;
        mFirstMapLightObjectIndex = 0;
    }
    mMapLightObjectIter = NULL;
    mFragmentLight = NULL;
    mResFragmentLight = NULL;
    mAmbientLight = NULL;
    mActiveConstantColor5.a = 0xFF;
    mActiveConstantColor5.b = 0;
    mActiveConstantColor5.g = 0;
    mActiveConstantColor5.r = 0;
    mBlackLight = NULL;
    mGameOverLight = NULL;
    mSpecialLightName = NULL;
    al::LayoutAllocator allocator(sead::Heap::getCurrent());
    sceneNodeDescription2.mIsFixedSizeMemory = true;
    sceneNodeDescription2.mIsAnimationEnabled = true;
    sceneNodeDescription2.mMaxCallbackNum = 0;
    sceneNodeDescription2.mMaxChildNum = 0;
    sceneNodeDescription2.mMaxAnimObjectNumPerGroup = 1;
    mFragmentLight = nw::gfx::FragmentLight::createDynamic(sceneNodeDescription2, (nw::os::IAllocator*)&allocator);
    sceneNodeDescription.mIsFixedSizeMemory = true;
    sceneNodeDescription.mIsAnimationEnabled = true;
    sceneNodeDescription.mMaxCallbackNum = 0;
    sceneNodeDescription.mMaxChildNum = 0;
    sceneNodeDescription.mMaxAnimObjectNumPerGroup = 1;
    mAmbientLight = nw::gfx::AmbientLight::createDynamic(sceneNodeDescription, (nw::os::IAllocator*)&allocator);
    mResFragmentLight = (nw::gfx::ResFragmentLight*)mFragmentLight->mResource;
    if (al::isExistArchive("ObjectData/LightDataArea")) {
        al::Resource* areaLightResource = al::findOrCreateResource("ObjectData/LightDataArea");
        if (areaLightResource) {
            s32 areaLightFileNum = areaLightResource->getEntryNum("/");
            if (areaLightFileNum > 0) {
                void* areaLightBuffer = allocFromHeap(areaLightFileNum * 0x128 + 8, NULL, 4);
                if (areaLightBuffer) {
                    field<s32>(areaLightBuffer, 0x0) = 0x128;
                    field<s32>(areaLightBuffer, 0x4) = areaLightFileNum;
                    constructArray((u8*)areaLightBuffer + 0x8, (void*)&construct<al::AreaLight>, 0x128, areaLightFileNum);
                    areaLightBuffer = (u8*)areaLightBuffer + 0x8;
                }
                if (areaLightBuffer) {
                    mAreaLightNum = 0;
                    mAreaLights = (al::AreaLight*)areaLightBuffer;
                    mMaxAreaLightNum = areaLightFileNum;
                    mFirstAreaLightIndex = 0;
                }
            }
            for (s32 i = 0; i < areaLightFileNum; i++) {
                field<s32>(b25c, 0x18) = (s32)b25c + 32;
                field<s32>(b25c, 0x1C) = 128;
                field<u8>(b25c, 0x9F) = 0;
                field<u8>(b25c, 0x20) = 0;
                field<s32>(b25c, 0xC) = (s32)data_003D9C3C;
                field<s32>(b25c, 0x14) = (s32)data_003D7ABC;
                areaLightResource->getEntryName((sead::BufferedSafeString*)((s32)b25c + 0x14), "/", i);
                if (al::isEqualSubString(((sead::SafeString*)((s32)b25c + 0x14))->cstr(), ".byml")) {
                    al::ByamlIter areaLightIter((u8*)areaLightResource->getFile(*(sead::SafeString*)((s32)b25c + 0x14)));
                    al::AreaLight areaLight("NULL");
                    areaLight.load(areaLightIter);
                    s32 maxAreaLightNum = mMaxAreaLightNum;
                    s32 areaLightNum = mAreaLightNum;
                    if (maxAreaLightNum > areaLightNum) {
                        mAreaLightNum = areaLightNum + 1;
                        al::AreaLight* areaLights = mAreaLights;
                        s32 areaLightIndex = mFirstAreaLightIndex + areaLightNum;
                        if (maxAreaLightNum <= areaLightIndex) areaLightIndex -= maxAreaLightNum;
                        al::AreaLight* areaLight2 = &areaLights[areaLightIndex];
                        areaLight2->mName = areaLight.mName;
                        areaLight2->mInterpolateStep = areaLight.mInterpolateStep;
                        f32 colors = areaLight.mPlayerLight.mColors[1];
                        f32 colors2 = areaLight.mPlayerLight.mColors[2];
                        f32 colors3 = areaLight.mPlayerLight.mColors[3];
                        areaLight2->mPlayerLight.mColors[0] = areaLight.mPlayerLight.mColors[0];
                        areaLight2->mPlayerLight.mColors[1] = colors;
                        areaLight2->mPlayerLight.mColors[2] = colors2;
                        areaLight2->mPlayerLight.mColors[3] = colors3;
                        f32 colors4 = areaLight.mPlayerLight.mColors[5];
                        f32 colors5 = areaLight.mPlayerLight.mColors[6];
                        f32 colors6 = areaLight.mPlayerLight.mColors[7];
                        areaLight2->mPlayerLight.mColors[4] = areaLight.mPlayerLight.mColors[4];
                        areaLight2->mPlayerLight.mColors[5] = colors4;
                        areaLight2->mPlayerLight.mColors[6] = colors5;
                        areaLight2->mPlayerLight.mColors[7] = colors6;
                        f32 colors7 = areaLight.mPlayerLight.mColors[9];
                        f32 colors8 = areaLight.mPlayerLight.mColors[10];
                        f32 colors9 = areaLight.mPlayerLight.mColors[11];
                        areaLight2->mPlayerLight.mColors[8] = areaLight.mPlayerLight.mColors[8];
                        areaLight2->mPlayerLight.mColors[9] = colors7;
                        areaLight2->mPlayerLight.mColors[10] = colors8;
                        areaLight2->mPlayerLight.mColors[11] = colors9;
                        f32 colors10 = areaLight.mPlayerLight.mColors[13];
                        f32 colors11 = areaLight.mPlayerLight.mColors[14];
                        f32 colors12 = areaLight.mPlayerLight.mColors[15];
                        areaLight2->mPlayerLight.mColors[12] = areaLight.mPlayerLight.mColors[12];
                        areaLight2->mPlayerLight.mColors[13] = colors10;
                        areaLight2->mPlayerLight.mColors[14] = colors11;
                        areaLight2->mPlayerLight.mColors[15] = colors12;
                        f32 colors13 = areaLight.mPlayerLight.mColors[17];
                        f32 colors14 = areaLight.mPlayerLight.mColors[18];
                        f32 colors15 = areaLight.mPlayerLight.mColors[19];
                        areaLight2->mPlayerLight.mColors[16] = areaLight.mPlayerLight.mColors[16];
                        areaLight2->mPlayerLight.mColors[17] = colors13;
                        areaLight2->mPlayerLight.mColors[18] = colors14;
                        areaLight2->mPlayerLight.mColors[19] = colors15;
                        areaLight2->mPlayerLight.mDirection = areaLight.mPlayerLight.mDirection;
                        areaLight2->mPlayerLight.mIsCameraFollow = areaLight.mPlayerLight.mIsCameraFollow;
                        f32 colors16 = areaLight.mCharaLight.mColors[1];
                        f32 colors17 = areaLight.mCharaLight.mColors[2];
                        f32 colors18 = areaLight.mCharaLight.mColors[3];
                        areaLight2->mCharaLight.mColors[0] = areaLight.mCharaLight.mColors[0];
                        areaLight2->mCharaLight.mColors[1] = colors16;
                        areaLight2->mCharaLight.mColors[2] = colors17;
                        areaLight2->mCharaLight.mColors[3] = colors18;
                        f32 colors19 = areaLight.mCharaLight.mColors[5];
                        f32 colors20 = areaLight.mCharaLight.mColors[6];
                        f32 colors21 = areaLight.mCharaLight.mColors[7];
                        areaLight2->mCharaLight.mColors[4] = areaLight.mCharaLight.mColors[4];
                        areaLight2->mCharaLight.mColors[5] = colors19;
                        areaLight2->mCharaLight.mColors[6] = colors20;
                        areaLight2->mCharaLight.mColors[7] = colors21;
                        f32 colors22 = areaLight.mCharaLight.mColors[9];
                        f32 colors23 = areaLight.mCharaLight.mColors[10];
                        f32 colors24 = areaLight.mCharaLight.mColors[11];
                        areaLight2->mCharaLight.mColors[8] = areaLight.mCharaLight.mColors[8];
                        areaLight2->mCharaLight.mColors[9] = colors22;
                        areaLight2->mCharaLight.mColors[10] = colors23;
                        areaLight2->mCharaLight.mColors[11] = colors24;
                        f32 colors25 = areaLight.mCharaLight.mColors[13];
                        f32 colors26 = areaLight.mCharaLight.mColors[14];
                        f32 colors27 = areaLight.mCharaLight.mColors[15];
                        areaLight2->mCharaLight.mColors[12] = areaLight.mCharaLight.mColors[12];
                        areaLight2->mCharaLight.mColors[13] = colors25;
                        areaLight2->mCharaLight.mColors[14] = colors26;
                        areaLight2->mCharaLight.mColors[15] = colors27;
                        f32 colors28 = areaLight.mCharaLight.mColors[17];
                        f32 colors29 = areaLight.mCharaLight.mColors[18];
                        f32 colors30 = areaLight.mCharaLight.mColors[19];
                        areaLight2->mCharaLight.mColors[16] = areaLight.mCharaLight.mColors[16];
                        areaLight2->mCharaLight.mColors[17] = colors28;
                        areaLight2->mCharaLight.mColors[18] = colors29;
                        areaLight2->mCharaLight.mColors[19] = colors30;
                        areaLight2->mCharaLight.mDirection = areaLight.mCharaLight.mDirection;
                        areaLight2->mCharaLight.mIsCameraFollow = areaLight.mCharaLight.mIsCameraFollow;
                        f32 colors31 = areaLight.mObjLight.mColors[1];
                        f32 colors32 = areaLight.mObjLight.mColors[2];
                        f32 colors33 = areaLight.mObjLight.mColors[3];
                        areaLight2->mObjLight.mColors[0] = areaLight.mObjLight.mColors[0];
                        areaLight2->mObjLight.mColors[1] = colors31;
                        areaLight2->mObjLight.mColors[2] = colors32;
                        areaLight2->mObjLight.mColors[3] = colors33;
                        copy<4>(&areaLight2->mObjLight.mColors[4], &areaLight.mObjLight.mColors[4]);
                        copy<4>(&areaLight2->mObjLight.mColors[8], &areaLight.mObjLight.mColors[8]);
                        f32 colors34 = areaLight.mObjLight.mColors[13];
                        f32 colors35 = areaLight.mObjLight.mColors[14];
                        f32 colors36 = areaLight.mObjLight.mColors[15];
                        areaLight2->mObjLight.mColors[12] = areaLight.mObjLight.mColors[12];
                        areaLight2->mObjLight.mColors[13] = colors34;
                        areaLight2->mObjLight.mColors[14] = colors35;
                        areaLight2->mObjLight.mColors[15] = colors36;
                        f32 colors37 = areaLight.mObjLight.mColors[17];
                        f32 colors38 = areaLight.mObjLight.mColors[18];
                        f32 colors39 = areaLight.mObjLight.mColors[19];
                        areaLight2->mObjLight.mColors[16] = areaLight.mObjLight.mColors[16];
                        areaLight2->mObjLight.mColors[17] = colors37;
                        areaLight2->mObjLight.mColors[18] = colors38;
                        areaLight2->mObjLight.mColors[19] = colors39;
                        areaLight2->mObjLight.mDirection = areaLight.mObjLight.mDirection;
                        areaLight2->mObjLight.mIsCameraFollow = areaLight.mObjLight.mIsCameraFollow;
                    }
                }
            }
            s32 areaLightNum2 = mAreaLightNum;
            if (areaLightNum2 <= 0) {
                areaLights2 = mAreaLights;
            } else {
                s32 firstAreaLightIndex = mFirstAreaLightIndex;
                s32 maxAreaLightNum2 = mMaxAreaLightNum;
                if (maxAreaLightNum2 <= firstAreaLightIndex) firstAreaLightIndex -= maxAreaLightNum2;
                areaLights2 = &mAreaLights[firstAreaLightIndex];
            }
            if (areaLightNum2 <= 0) {
                areaLights3 = mAreaLights;
            } else {
                s32 maxAreaLightNum3 = mMaxAreaLightNum;
                s32 lastAreaLightIndex = areaLightNum2 + mFirstAreaLightIndex - 1;
                if (maxAreaLightNum3 <= lastAreaLightIndex) lastAreaLightIndex -= maxAreaLightNum3;
                areaLights3 = &mAreaLights[lastAreaLightIndex];
            }
            if (areaLights2 != areaLights3) {
                s32 v18 = (s32)((join(0, (s32)((u8*)areaLights3 + -(s32)areaLights2)) + (s64)(s32)(s32)0xDD67C8A7 * (s32)((u8*)areaLights3 + -(s32)areaLights2)) >> 32);
                al::sortAreaLight(areaLights2, areaLights3, (v18 >> 8) - (v18 >> 0x1F), (void*)&al::isLessAreaLightName);
                if ((s32)((u8*)areaLights3 + -(s32)areaLights2) <= 0x13A7) {
                    al::insertionSortAreaLight(areaLights2, areaLights3, (void*)&al::isLessAreaLightName);
                } else {
                    al::insertionSortAreaLight(areaLights2, (al::AreaLight*)((u8*)areaLights2 + 0x1280), (void*)&al::isLessAreaLightName);
                    al::AreaLight* areaLight3 = (al::AreaLight*)((u8*)areaLights2 + 0x1280);
                    while (areaLight3 != areaLights3) {
                        field<s32>(b25c, 0x4) = (s32)areaLight3->mName;
                        field<s32>(b25c, 0x8) = areaLight3->mInterpolateStep;
                        new ((void*)((s32)b25c + 0xC)) al::LightParam(areaLight3->mPlayerLight);
                        new ((void*)((s32)b25c + 0x6C)) al::LightParam(areaLight3->mCharaLight);
                        new ((void*)((s32)b25c + 0xCC)) al::LightParam(areaLight3->mObjLight);
                        al::insertAreaLight(areaLight3, *(al::AreaLight*)((s32)b25c + 4), (void*)&al::isLessAreaLightName);
                        areaLight3 = (al::AreaLight*)((u8*)areaLight3 + 0x128);
                    }
                }
            }
        }
    }
    if (al::isExistArchive("ObjectData/LightDataMap")) {
        al::Resource* mapLightResource = al::findOrCreateResource("ObjectData/LightDataMap");
        if (mapLightResource) {
            s32 mapLightFileNum = mapLightResource->getEntryNum("/");
            if (mapLightFileNum > 0) {
                void* mapLightBuffer = allocFromHeap(mapLightFileNum * 0x64 + 8, NULL, 4);
                if (mapLightBuffer) {
                    field<s32>(mapLightBuffer, 0x0) = 0x64;
                    field<s32>(mapLightBuffer, 0x4) = mapLightFileNum;
                    constructArray((u8*)mapLightBuffer + 0x8, (void*)&construct<al::MapLight>, 0x64, mapLightFileNum);
                    mapLightBuffer = (u8*)mapLightBuffer + 0x8;
                }
                if (mapLightBuffer) {
                    mMapLightNum = 0;
                    mMapLights = (al::MapLight*)mapLightBuffer;
                    mMaxMapLightNum = mapLightFileNum;
                    mFirstMapLightIndex = 0;
                }
            }
            for (s32 j = 0; j < mapLightFileNum; j++) {
                field<s32>(b25c, 0x4) = (s32)b25c + 0xC;
                field<s32>(b25c, 0x8) = 128;
                field<u8>(b25c, 0x8B) = 0;
                field<s32>(b25c, 0x0) = (s32)data_003D7ABC;
                field<u8>(b25c, 0xC) = 0;
                mapLightResource->getEntryName((sead::BufferedSafeString*)b25c, "/", j);
                if (al::isEqualSubString(((sead::SafeString*)b25c)->cstr(), ".byml")) {
                    al::ByamlIter mapLightIter((u8*)mapLightResource->getFile(*(sead::SafeString*)b25c));
                    new ((void*)((s32)b25c + 0x8C)) al::MapLight("NULL");
                    ((al::MapLight*)((s32)b25c + 0x8C))->load(mapLightIter);
                    s32 maxMapLightNum = mMaxMapLightNum;
                    s32 mapLightNum = mMapLightNum;
                    if (maxMapLightNum > mapLightNum) {
                        mMapLightNum = mapLightNum + 1;
                        al::MapLight* mapLights = mMapLights;
                        s32 mapLightIndex = mFirstMapLightIndex + mapLightNum;
                        if (maxMapLightNum <= mapLightIndex) mapLightIndex -= maxMapLightNum;
                        s32 v39 = mapLightIndex * 0x19;
                        field<s32>(mapLights, v39 * 4) = field<s32>(b25c, 0x8C);
                        f32* p14 = &mapLights->mLight.mColors[v39];
                        copy<4>(p14, (void*)((s32)b25c + 0x90));
                        f32 x98 = field<f32>(b25c, 0xA4);
                        f32 x99 = field<f32>(b25c, 0xA8);
                        f32 x97 = field<f32>(b25c, 0xAC);
                        p14[4] = field<f32>(b25c, 0xA0);
                        p14[5] = x98;
                        p14[6] = x99;
                        p14[7] = x97;
                        copy<4>(&p14[8], (void*)((s32)b25c + 0xB0));
                        copy<4>(&p14[12], (void*)((s32)b25c + 0xC0));
                        copy<4>(&p14[16], (void*)((s32)b25c + 0xD0));
                        p14[20] = field<f32>(b25c, 0xE0);
                        p14[21] = field<f32>(b25c, 0xE4);
                        p14[22] = field<f32>(b25c, 0xE8);
                        field<u8>(p14, 0x5C) = field<u8>(b25c, 0xEC);
                    }
                }
            }
            s32 mapLightNum2 = mMapLightNum;
            if (mapLightNum2 <= 0) {
                mapLights2 = mMapLights;
            } else {
                s32 firstMapLightIndex = mFirstMapLightIndex;
                s32 maxMapLightNum2 = mMaxMapLightNum;
                al::MapLight* mapLights3 = mMapLights;
                if (maxMapLightNum2 <= firstMapLightIndex) firstMapLightIndex -= maxMapLightNum2;
                mapLights2 = &mapLights3[firstMapLightIndex];
            }
            if (mapLightNum2 <= 0) {
                mapLights4 = mMapLights;
            } else {
                s32 maxMapLightNum3 = mMaxMapLightNum;
                s32 lastMapLightIndex = mapLightNum2 + mFirstMapLightIndex - 1;
                if (maxMapLightNum3 <= lastMapLightIndex) lastMapLightIndex -= maxMapLightNum3;
                mapLights4 = &mMapLights[lastMapLightIndex];
            }
            if (mapLights2 != mapLights4) {
                s32 v41 = (s32)(((s64)0x51EB851F * (s32)((u8*)mapLights4 + -(s32)mapLights2)) >> 32);
                al::sortMapLight(mapLights2, mapLights4, (v41 >> 5) - (v41 >> 0x1F), (void*)&al::isLessMapLightName);
                if ((s32)((u8*)mapLights4 + -(s32)mapLights2) <= 0x6A3) {
                    al::insertionSortMapLight(mapLights2, mapLights4, (void*)&al::isLessMapLightName);
                } else {
                    al::insertionSortMapLight(mapLights2, (al::MapLight*)((u8*)mapLights2 + 0x640), (void*)&al::isLessMapLightName);
                    s32 v48 = (s32)((u8*)mapLights2 + 0x640);
                    while ((u32)v48 != (u32)(s32)mapLights4) {
                        field<s32>(b25c, 0x4) = field<s32>(v48, 0x0);
                        new ((void*)((s32)b25c + 8)) al::LightParam(*(al::LightParam*)(v48 + 4));
                        al::MapLight* mapLight = (al::MapLight*)(v48 - 0x64);
                        al::MapLight* mapLight2 = (al::MapLight*)v48;
                        if (al::isLessMapLightName(*(al::MapLight*)((s32)b25c + 4), *mapLight)) {
                            do {
                                al::LightParam* lightParam = &mapLight->mLight;
                                mapLight2->mName = mapLight->mName;
                                al::LightParam* lightParam2 = &mapLight2->mLight;
                                f32 colors40 = mapLight->mLight.mColors[3];
                                f32 colors42 = mapLight->mLight.mColors[1];
                                f32 colors41 = mapLight->mLight.mColors[2];
                                lightParam2->mColors[0] = mapLight->mLight.mColors[0];
                                lightParam2->mColors[3] = colors40;
                                lightParam2->mColors[1] = colors42;
                                lightParam2->mColors[2] = colors41;
                                copy<4>(&lightParam2->mColors[4], &mapLight->mLight.mColors[4]);
                                copy<4>(&lightParam2->mColors[8], &mapLight->mLight.mColors[8]);
                                copy<4>(&lightParam2->mColors[12], &lightParam->mColors[12]);
                                f32 colors43 = lightParam->mColors[17];
                                f32 colors44 = lightParam->mColors[18];
                                f32 colors45 = lightParam->mColors[19];
                                lightParam2->mColors[16] = lightParam->mColors[16];
                                lightParam2->mColors[17] = colors43;
                                lightParam2->mColors[18] = colors44;
                                lightParam2->mColors[19] = colors45;
                                lightParam2->mDirection.x = lightParam->mDirection.x;
                                lightParam2->mDirection.y = lightParam->mDirection.y;
                                mapLight2 = mapLight;
                                mapLight = (al::MapLight*)((u8*)mapLight + -0x64);
                                lightParam2->mDirection.z = lightParam->mDirection.z;
                                lightParam2->mIsCameraFollow = lightParam->mIsCameraFollow;
                            } while (al::isLessMapLightName(*(al::MapLight*)((s32)b25c + 4), *mapLight));
                        }
                        mapLight2->mName = (const char*)field<s32>(b25c, 0x4);
                        mapLight2->mLight.copy(*(al::LightParam*)((s32)b25c + 8));
                        v48 += 0x64;
                    }
                }
            }
        }
    }
    void* blackLight = operator new(0x60);
    field<s32>(b25c, 0x0) = (s32)blackLight;
    if (blackLight) {
        blackDirection.x = 0.0f;
        blackDirection.y = 0.0f;
        blackDirection.z = 1.0f;
        color.r = 0.0f;
        color.g = 0.0f;
        color.b = 0.0f;
        color.a = 0.0f;
        color.clamp();
        color2.r = 0.5f;
        color2.g = 0.5f;
        color2.b = 0.5f;
        color2.a = 0.0f;
        color2.clamp();
        color3.r = 0.5f;
        color3.g = 0.5f;
        color3.b = 0.5f;
        color3.a = 0.0f;
        color3.clamp();
        color4.r = 0.0f;
        color4.g = 0.0f;
        color4.b = 0.0f;
        color4.a = 0.0f;
        color4.clamp();
        color5.r = 0.0f;
        color5.g = 0.0f;
        color5.b = 0.0f;
        color5.a = 0.0f;
        color5.clamp();
        blackLight = (void*)field<s32>(b25c, 0x0);
        ((al::LightParam*)blackLight)->init(color5, color4, color3, color2, color, blackDirection, false);
    }
    mBlackLight = (al::LightParam*)blackLight;
    void* gameOverLight = operator new(0x60);
    field<s32>(b25c, 0x0) = (s32)gameOverLight;
    if (gameOverLight) {
        gameOverDirection.x = -1.0f;
        gameOverDirection.y = -1.0f;
        gameOverDirection.z = -0.7f;
        color10.r = 0.2f;
        color10.a = 1.0f;
        color10.g = 0.2f;
        color10.b = 0.155f;
        color10.clamp();
        color9.r = 0.5f;
        color9.g = 0.5f;
        color9.b = 0.5f;
        color9.a = 1.0f;
        color9.clamp();
        color8.r = 0.5f;
        color8.g = 0.5f;
        color8.b = 0.5f;
        color8.a = 1.0f;
        color8.clamp();
        color7.r = 0.255f;
        color7.g = 0.254f;
        color7.b = 0.213f;
        color7.a = 1.0f;
        color7.clamp();
        color6.r = 0.23f;
        color6.g = 0.22f;
        color6.b = 0.178f;
        color6.a = 1.0f;
        color6.clamp();
        gameOverLight = (void*)field<s32>(b25c, 0x0);
        ((al::LightParam*)gameOverLight)->init(color6, color7, color8, color9, color10, gameOverDirection, true);
    }
    mGameOverLight = (al::LightParam*)gameOverLight;
}

void al::ModelRenderer::createShaderSetters()
{
    mShaderSetterAfterShadow = new al::ShaderSetter(unk28.unk0, "\203\126\203\106\201\133\203\137\201\133[Draw]\201\151\211\145\202\314\214\343\201\152" /* シェーダー[Draw]（影の後） */);
    mShaderSetterAfterPlayerShadow = new al::ShaderSetter(unk28.unk0, "\203\126\203\106\201\133\203\137\201\133[Draw]\201\151\203\166\203\214\203\103\203\204\201\133\211\145\202\314\214\343\201\152" /* シェーダー[Draw]（プレイヤー影の後） */);
}

al::BgmChangeAreaChecker::BgmChangeAreaChecker()
{
    mArea = NULL;
    mPrevArea = NULL;
    mIsChanged = false;
    mTrackState = NULL;
    void* trackState = operator new(16);
    if (trackState) {
        field<s32>(trackState, 0x0) = -1;
        field<s32>(trackState, 0x4) = -1;
        field<s32>(trackState, 0x8) = -1;
        field<s32>(trackState, 0xC) = -1;
    }
    mTrackState = (al::BgmTrackState*)trackState;
}

void al::setSceneObj(al::ISceneObj* sceneObj, SceneObjId index)
{
    al::getCurrentSceneObjHolder()->setObj(sceneObj, index);
}

void al::SceneObjHolder::setObj(al::ISceneObj* sceneObj, s32 index)
{
    mSceneObjs[index] = sceneObj;
}

void al::SceneObjHolder::initAfterPlacementSceneObj(const al::ActorInitInfo& info)
{
    for (s32 i = 0; mSceneObjNum > i; i++) {
        al::ISceneObj* sceneObjs = mSceneObjs[i];
        if (sceneObjs) sceneObjs->initAfterPlacementSceneObj(info);
    }
}

al::ISceneObj* al::SceneObjHolder::create(s32 index)
{
    if (!mSceneObjs[index]) {
        s32 newSceneObj = ((s32 (*)(s32))mCreator)(index);
        mSceneObjs[index] = (al::ISceneObj*)newSceneObj;
        vcall<void>(newSceneObj, 0x8);
    }
    return mSceneObjs[index];
}

al::SceneObjHolder::SceneObjHolder(void* creator, s32 maxNum)
{
    mSceneObjNum = maxNum;
    mCreator = creator;
    mSceneObjs = NULL;
    void* sceneObjs = operator new[](maxNum << 2);
    mSceneObjs = (al::ISceneObj**)sceneObjs;
    s32 sceneObjNum = mSceneObjNum;
    if (sceneObjNum > 0) {
        s32 v2 = sceneObjNum & 1;
        s32 v3 = v2;
        if (v3 == 1) field<s32>(sceneObjs, 0x0) = 0;
        s32 sceneObjNum2 = mSceneObjNum;
        s32 objIndex = v3 == 1 ? 1 : 0;
        if (sceneObjNum2 > v2) {
            do {
                v2 += 2;
                mSceneObjs[objIndex] = NULL;
                mSceneObjs[objIndex + 1] = NULL;
                objIndex += 2;
            } while (mSceneObjNum > v2);
        }
    }
}

void al::SensorHitGroup::add(al::HitSensor* sensor)
{
    mSensors[mSensorNum] = sensor;
    mSensorNum++;
}

void al::SensorHitGroup::remove(al::HitSensor* sensor)
{
    s32 sensorNum = mSensorNum;
    s32 i = 0;
    if (sensorNum <= 0) return;
    al::HitSensor** sensors = mSensors;
    do {
        if (sensors[i] == sensor) {
            sensors[i] = sensors[sensorNum - 1];
            mSensorNum--;
            break;
        }
        i++;
    } while (sensorNum > i);
}

al::ShadowVolumeColor::ShadowVolumeColor()
{
    copy<3>(this, (void*)&sDefaultShadowVolumeColor);
}

void al::AreaObjDirector::placeAreaObjs(const al::ByamlIter& placementInfos)
{
    const char* b50[6];
    const char* name;
    s32 middleIndex;
    al::AreaObjGroup* creatorEntryNum = (al::AreaObjGroup*)((al::ByamlIter&)placementInfos).getSize();
    al::AreaObjGroup* areaObjGroup = creatorEntryNum;
    s32 i = 0;
    if ((s32)creatorEntryNum > 0) {
        do {
            al::ByamlIter byamlIter;
            ((al::ByamlIter&)placementInfos).tryGetIterByIndex(&byamlIter, i);
            b50[0] = NULL;
            creatorEntryNum = (al::AreaObjGroup*)byamlIter.tryGetStringByKey((const char**)b50, "name");
            if (creatorEntryNum) {
                creatorEntryNum = (al::AreaObjGroup*)mCreatorEntryNum;
                s32 v5 = (s32)b50[0];
                s32 j = 0;
                if ((s32)creatorEntryNum > 0) {
                    for (;;) {
                        name = mCreatorEntries[j].mName;
                        if (name && al::isEqualStringPtr(name, (const char*)v5)) break;
                        creatorEntryNum = (al::AreaObjGroup*)mCreatorEntryNum;
                        j++;
                        if ((s32)creatorEntryNum <= j) goto L4A;
                    }
                    al::AreaObjCreatorEntry* creatorEntries = mCreatorEntries;
                    s32 creatorOffset = (j << 3) + 4;
                    creatorEntryNum = (al::AreaObjGroup*)((u8*)creatorEntries + creatorOffset);
                    if ((s32)((u8*)creatorEntries + creatorOffset) != 0) {
                        al::AreaObj* areaObj = (al::AreaObj*)((s32 (*)(s32))creatorEntryNum->mName)((s32)b50[0]);
                        areaObj->init(byamlIter);
                        s32 lowIndex = 0;
                        b50[4] = b50[0];
                        s32 groupNum = mGroupNum;
                        if (groupNum > 0) {
                            for (;;) {
                                middleIndex = (s32)(lowIndex + groupNum + ((u32)(lowIndex + groupNum) >> 0x1F)) >> 1;
                                s32 order = strcmp(b50[4], mGroups[middleIndex]->mName);
                                if (order > 0) {
                                    lowIndex = middleIndex + 1;
                                } else {
                                    if (order >= 0) break;
                                    groupNum = middleIndex;
                                    if (order == 0) break;
                                }
                                if (groupNum <= lowIndex) goto L47;
                            }
                            creatorEntryNum = mGroups[middleIndex];
                            goto L48;
                        }
                    L47:;
                        creatorEntryNum = NULL;
                    L48:;
                        creatorEntryNum->registerAreaObj(areaObj);
                    }
                }
            }
        L4A:;
            i++;
        } while ((s32)areaObjGroup > i);
    }
}

void al::AreaObjDirector::createGroups(const al::ByamlIter& placementInfos)
{
    s32 areaName[3];
    const char* name;
    al::AreaObjGroup* creatorEntryNum = (al::AreaObjGroup*)((al::ByamlIter&)placementInfos).getSize();
    al::AreaObjGroup* areaObjGroup = creatorEntryNum;
    s32 i = 0;
    if ((s32)creatorEntryNum > 0) {
        do {
            al::ByamlIter infoIter;
            ((al::ByamlIter&)placementInfos).tryGetIterByIndex(&infoIter, i);
            field<s32>(areaName, 0x0) = 0;
            creatorEntryNum = (al::AreaObjGroup*)infoIter.tryGetStringByKey((const char**)areaName, "name");
            if (creatorEntryNum) {
                creatorEntryNum = (al::AreaObjGroup*)mCreatorEntryNum;
                s32 v5 = field<s32>(areaName, 0x0);
                s32 j = 0;
                if ((s32)creatorEntryNum > 0) {
                    for (;;) {
                        name = mCreatorEntries[j].mName;
                        if (name && al::isEqualStringPtr(name, (const char*)v5)) break;
                        creatorEntryNum = (al::AreaObjGroup*)mCreatorEntryNum;
                        j++;
                        if ((s32)creatorEntryNum <= j) goto L3F;
                    }
                    al::AreaObjCreatorEntry* creatorEntries = mCreatorEntries;
                    s32 creatorOffset = (j << 3) + 4;
                    creatorEntryNum = (al::AreaObjGroup*)((u8*)creatorEntries + creatorOffset);
                    if ((s32)((u8*)creatorEntries + creatorOffset) != 0) {
                        if (!mGroups[j]) {
                            mGroups[j] = new al::AreaObjGroup((const char*)field<s32>(areaName, 0x0));
                        }
                        creatorEntryNum = mGroups[j];
                        creatorEntryNum->addMaxAreaObjNum();
                    }
                }
            }
        L3F:;
            i++;
        } while ((s32)areaObjGroup > i);
    }
}

bool al::isExistAreaObjGroup(const char* name)
{
    return al::getLiveActorKit()->mAreaObjDirector->isExistGroup(name);
}

bool al::AreaObjDirector::isExistGroup(const char* name)
{
    s32 middleIndex;
    s32 lowIndex = 0;
    s32 highIndex = mGroupNum;
    if (highIndex > 0) {
        for (;;) {
            middleIndex = (s32)(lowIndex + highIndex + ((u32)(lowIndex + highIndex) >> 0x1F)) >> 1;
            s32 order = strcmp(name, mGroups[middleIndex]->mName);
            if (order > 0) {
                lowIndex = middleIndex + 1;
            } else {
                if (order >= 0) break;
                highIndex = middleIndex;
                if (order == 0) break;
            }
            if (highIndex <= lowIndex) return false;
        }
        if (mGroups[middleIndex]) return true;
    }
    return false;
}

void al::createAreaObjGroupBuffers()
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mAreaObjDirector->createGroupBuffers();
}

void al::AreaObjDirector::createGroupBuffers()
{
    s32 usedGroupNum = 0;
    s32 groupIndex = usedGroupNum;
    if (mGroupNum > 0) {
        do {
            al::AreaObjGroup* group = mGroups[groupIndex];
            if (group) {
                group->createCountedBuffer();
                usedGroupNum++;
                s32 sortIndex = groupIndex;
                if (groupIndex >= 1) {
                    do {
                        al::AreaObjGroup** groups2 = mGroups;
                        s32 prevIndex = sortIndex - 1;
                        al::AreaObjGroup* prevGroup = groups2[prevIndex];
                        if (prevGroup && strcmp(groups2[sortIndex]->mName, prevGroup->mName) >= 0) break;
                        al::AreaObjGroup** groups3 = mGroups;
                        al::AreaObjGroup* movedGroup = groups3[prevIndex];
                        groups3[prevIndex] = groups3[sortIndex];
                        mGroups[sortIndex] = movedGroup;
                        sortIndex--;
                    } while (sortIndex >= 1);
                }
            }
            groupIndex++;
        } while (mGroupNum > groupIndex);
    }
    mGroupNum = usedGroupNum;
}

void al::AreaObjDirector::init(al::AreaObjCreatorEntry* entries, s32 entryNum, s32 unused)
{
    mCreatorEntries = entries;
    mCreatorEntryNum = entryNum;
    mGroupNum = entryNum;
    void* groups = operator new[](entryNum << 2);
    mGroups = (al::AreaObjGroup**)groups;
    s32 groupNum = mGroupNum;
    if (groupNum > 0) {
        s32 groupIndex = 0;
        s32 clearedNum = groupNum & 1;
        s32 v4 = clearedNum;
        s32 empty = groupIndex;
        if (v4 == 1) field<s32>(groups, 0x0) = empty;
        s32 groupNum2 = mGroupNum;
        if (v4 == 1) groupIndex = 1;
        if (groupNum2 > clearedNum) {
            do {
                clearedNum += 2;
                mGroups[groupIndex] = (al::AreaObjGroup*)empty;
                mGroups[groupIndex + 1] = (al::AreaObjGroup*)empty;
                groupIndex += 2;
            } while (mGroupNum > clearedNum);
        }
    }
}

al::AreaObjDirector::AreaObjDirector()
{
    mCreatorEntries = NULL;
    mCreatorEntryNum = 0;
    mGroups = NULL;
    mGroupNum = 0;
}

void al::registerExecutorFunctorDraw(const char* listName, const al::FunctorBase& functor)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mExecuteDirector->registerFunctorDraw(functor, listName);
}

void al::ExecuteDirector::registerFunctorDraw(const al::FunctorBase& functor, const char* listName)
{
    for (s32 i = 0; mDrawTableNum > i; i++) {
        mDrawTables[i]->tryRegisterFunctor(functor, listName);
    }
}

void al::ExecuteDirector::createExecutorListTable()
{
    mUpdateTable->createExecutorListTable();
    for (s32 i = 0; mDrawTableNum > i; i++) {
        mDrawTables[i]->createExecutorListTable();
    }
}

void al::LayoutKit::createExecuteDirector(s32 maxLayoutNum)
{
    al::ExecuteDirector* executeDirector = new al::ExecuteDirector(maxLayoutNum);
    mExecuteDirector = executeDirector;
    field<s32>(executeDirector, 0x18) = (s32)mLayoutSystem;
    mExecuteDirector->init();
}

void al::ExecuteDirector::init()
{
    al::ExecuteTableHolderUpdate* updateTable = new al::ExecuteTableHolderUpdate();
    mUpdateTable = updateTable;
    (updateTable)->init((al::ExecuteOrder*)sUpdateExecuteOrder, 0x3A);
    mDrawTableNum = 0xA;
    mDrawTables = (al::ExecuteTableHolderDraw**)operator new[](0x28);
    s32 i = 0;
    if (mDrawTableNum > 0) {
        do {
            al::ExecuteTableHolderDraw* drawTable = new al::ExecuteTableHolderDraw();
            mDrawTables[i] = drawTable;
            nw::gfx::RenderContext* renderContext = mRenderContext;
            i++;
            if (renderContext) field<s32>(drawTable, 0x48) = (s32)renderContext;
            al::LayoutSystem* layoutSystem = mLayoutSystem;
            if (layoutSystem) field<s32>(drawTable, 0x4C) = (s32)layoutSystem;
        } while (mDrawTableNum > i);
    }
    (*mDrawTables)->init("\202\122\202\143\201\151\213\363\201\152" /* ３Ｄ（空） */, (al::ExecuteOrder*)sDraw0ExecuteOrder, 4);
    mDrawTables[1]->init("\202\121\202\143\203\107\203\223\203\150\203\215\201\133\203\213\203\145\203\114\203\130\203\147\201\151\217\343\211\346\226\312\201\152" /* ２Ｄエンドロールテキスト（上画面） */, (al::ExecuteOrder*)sDraw1ExecuteOrder, 1);
    mDrawTables[2]->init("\202\122\202\143\201\151\214\305\222\350\222\156\214\140\201\152" /* ３Ｄ（固定地形） */, (al::ExecuteOrder*)sDraw2ExecuteOrder, 2);
    mDrawTables[3]->init("\202\122\202\143\201\151\217\343\211\346\226\312\201\152" /* ３Ｄ（上画面） */, (al::ExecuteOrder*)sDraw3ExecuteOrder, 32);
    mDrawTables[4]->init("\202\121\202\143\203\101\203\103\203\122\203\223\201\151\217\343\211\346\226\312\201\152" /* ２Ｄアイコン（上画面） */, (al::ExecuteOrder*)sDraw4ExecuteOrder, 1);
    mDrawTables[5]->init("\202\121\202\143\203\170\201\133\203\130\201\151\217\343\211\346\226\312\201\152" /* ２Ｄベース（上画面） */, (al::ExecuteOrder*)sDraw5ExecuteOrder, 5);
    mDrawTables[6]->init("\202\121\202\143\201\151\217\343\211\346\226\312\201\152" /* ２Ｄ（上画面） */, (al::ExecuteOrder*)sDraw6ExecuteOrder, 0xA);
    mDrawTables[7]->init("\202\121\202\143\203\170\201\133\203\130\201\151\211\272\211\346\226\312\201\152" /* ２Ｄベース（下画面） */, (al::ExecuteOrder*)sDraw7ExecuteOrder, 2);
    mDrawTables[8]->init("\202\122\202\143\201\151\203\101\203\103\203\145\203\200\203\130\203\147\203\142\203\116\201\152" /* ３Ｄ（アイテムストック） */, (al::ExecuteOrder*)sDraw8ExecuteOrder, 1);
    mDrawTables[9]->init("\202\121\202\143\201\151\211\272\211\346\226\312\201\152" /* ２Ｄ（下画面） */, (al::ExecuteOrder*)sDraw9ExecuteOrder, 9);
    mRequestKeeper = new al::ExecuteRequestKeeper(mMaxActorNum);
}

al::ExecuteDirector::ExecuteDirector(s32 maxActorNum)
{
    mMaxActorNum = maxActorNum;
    mUpdateTable = NULL;
    mDrawTableNum = 0;
    mDrawTables = NULL;
    mRequestKeeper = NULL;
    mRenderContext = NULL;
    mLayoutSystem = NULL;
}

al::ExecuteDirector::~ExecuteDirector()
{
    for (s32 i = 0; mDrawTableNum > i; i++) {
        al::ExecuteTableHolderDraw* drawTables = mDrawTables[i];
        if (drawTables) {
            drawTables->~ExecuteTableHolderDraw();
            operator delete(drawTables);
        }
    }
}

void al::BgmLineDirector::init(const char* stageName, s32 scenario, al::BgmPlayParamList* playParamList)
{
    void* stageBgmInfo = operator new(32);
    if (stageBgmInfo) new (stageBgmInfo) al::StageBgmInfo();
    mStageBgmInfo = (al::StageBgmInfo*)stageBgmInfo;
    ((al::StageBgmInfo*)stageBgmInfo)->init(stageName, scenario);
    mChangeAreaChecker = new al::BgmChangeAreaChecker();
    if (playParamList) {
        mPlayParamList = playParamList;
    } else {
        al::BgmPlayParamList* ownParamList = new al::BgmPlayParamList();
        mPlayParamList = ownParamList;
        (ownParamList)->init();
    }
    mStageLine = new al::BgmLine(mStageBgmInfo->mStageLine, mPlayParamList);
    mMiniGameLine = new al::BgmLine(mStageBgmInfo->mMiniGameLine, mPlayParamList);
    mStarLine = new al::BgmLine(mStageBgmInfo->mStarLine, mPlayParamList);
    mFanfareLine = new al::BgmLineFanfare(mStageBgmInfo->mFanfareLine, mPlayParamList);
    mNoteObjLine = new al::BgmLineNoteObj(mStageBgmInfo->mNoteObjLine, mPlayParamList);
    initNerve(&sBgmLineDirectorNrvWait, 0);
    if (!mIsKeepHurryUp) return;
    mStageLine->setTempoMode(2);
    mMiniGameLine->setTempoMode(2);
    mStarLine->setTempoMode(2);
    mFanfareLine->setTempoMode(2);
}

void al::CollisionDirector::endInit()
{
    al::CollisionPartsKeeperBase* partsKeeper = mPartsKeeper;
    partsKeeper->endInit();
}

void al::CommandListCacheBuffer::store(al::CommandListSection* section, bool isUseSectionMemory)
{
    s32 bufferSize = section->mBufferSize;
    void* memory = (void*)(section->mBufferTop + section->mBufferStart);
    if (isUseSectionMemory) {
        mMemory = memory;
    } else {
        copyMemory(mMemory, memory, bufferSize);
        memory = mMemory;
    }
    mSize = bufferSize;
    u32* command = (u32*)((u8*)memory + bufferSize);
    if (((s32)command & 0xF) == 0) {
        *command = 0;
        command[1] = 0;
        command = &command[2];
    }
    u32* commandEnd = writeCommandJump(command, true);
    void* memory2 = mMemory;
    s32 commandSize = (s32)((u8*)commandEnd + -(s32)memory2);
    mSize = commandSize;
    al::flushCommandList(memory2, commandSize);
}

void al::CommandListCacheBuffer::copyToVideoMemory()
{
    void* allocFunc;
    s32 freeFunc[2];
    nngxGetAllocator(&allocFunc, (void**)freeFunc);
    s32 freeSizeA = al::getVideoMemoryFreeSize(0x20000);
    s32 freeSizeB = al::getVideoMemoryFreeSize(0x30000);
    s32 maxFreeSize = freeSizeA <= freeSizeB ? freeSizeB : freeSizeA;
    s32 gfxMemoryAlignment = getGfxMemoryAlignment(0x105);
    u32 size = mSize;
    if (gfxMemoryAlignment + size <= (u32)maxFreeSize) {
        void* videoMemory = (void*)((s32 (*)(s32, s32, s32, s32))allocFunc)(maxFreeSize != freeSizeA ? 0x30000 : 0x20000, 0x105, 0, size);
        mVideoMemory = videoMemory;
        nngxAddVramDmaCommand(mMemory, videoMemory, mSize);
    }
}

void al::EffectDrawer::draw(const sead::Matrix44f& projection, const sead::Matrix34f& view)
{
    s32 command;
    if (mIsNeedDraw) {
        nw::eft::System* system = mEffectSystem->mSystem;
        command = 0;
        nngxGetCmdlistParameteri(0x208, &command);
        u32* command2 = (u32*)command;
        u32* beginCommand = system->beginRender(command2, projection, view, view);
        command = (s32)beginCommand;
        nngxMoveCommandbufferPointer((s32)((u8*)beginCommand + -(s32)command2) & ~3);
        if (data_003E2B4C == 0 || !al::isCommandListPatched()) {
            nngxAddCmdlist(mCommands, mBufferSize, false);
        } else {
            mCacheBuffer->use();
        }
        nngxGetCmdlistParameteri(0x208, &command);
        u32* drawCommand = (u32*)command;
        u32* endCommand = system->endRender(drawCommand);
        command = (s32)endCommand;
        nngxMoveCommandbufferPointer((s32)((u8*)endCommand + -(s32)drawCommand) & ~3);
    }
}

void al::MapLight::load(const al::ByamlIter& iter)
{
    al::ByamlIter lightParamIter;
    ((al::ByamlIter&)iter).tryGetStringByKey(&mName, "Name");
    if (((al::ByamlIter&)iter).tryGetIterByKey(&lightParamIter, "Light Param")) mLight.load(lightParamIter);
}

al::MapLight::MapLight(const char* name)
    : mLight(sDefaultMapLightParam)
{
    mName = name;
}

// The beat block stages are told apart by their names.
void al::BgmDirector::init(const char* stageName, s32 scenario, al::BgmPlayParamList* playParamList)
{
    bool isBeatStage;
    if (!al::isEqualString("TowerBeatStage", stageName) && !al::isEqualString("TestAoyagiBeatBlockStage", stageName) && !al::isEqualString("TestGoharaBeat03Stage", stageName)) {
        isBeatStage = al::isEqualString("TestGoharaBeat04Stage", stageName);
        if (!isBeatStage) goto L19;
    }
    isBeatStage = true;
L19:;
    mIsBeatStage = isBeatStage;
    mLineDirector->init(stageName, scenario, playParamList);
}

void al::SceneAudio::update()
{
    al::SoundListenerUpdater* listenerUpdater = mListenerUpdater;
    if (listenerUpdater) listenerUpdater->update();
    al::StageSe* stageSe = mStageSe;
    if (stageSe) stageSe->update();
    mBgmDirector->updateNerve();
}

void al::SeEmitterHolder::update()
{
    for (s32 i = 0; mEmitters.mPtrNum > i; i++) {
        ((al::SeEmitter*)mEmitters.mPtrs[i])->update();
    }
}

al::SeEmitterHolder::SeEmitterHolder(const sead::SafeString& name, sead::PtrArrayImpl* emitterInfos, al::JointMtxFinder* jointMtxFinder, S_001C21AC* source, al::SeEmitterSourceFactory* sourceFactory)
{
    mEmitters.mPtrNum = 0;
    mEmitters.mPtrNumMax = 0;
    mEmitters.mPtrs = NULL;
    sead::allocatePtrArrayBuffer(&mEmitters, emitterInfos->mPtrNum, NULL, 4);
    for (s32 i = 0; emitterInfos->mPtrNum > i; i++) {
        al::SeEmitter* emitter = new al::SeEmitter((al::SeEmitterInfo*)emitterInfos->mPtrs[i], jointMtxFinder, source, sourceFactory);
        s32 ptrNum = mEmitters.mPtrNum;
        if (ptrNum < mEmitters.mPtrNumMax) {
            mEmitters.mPtrs[ptrNum] = emitter;
            mEmitters.mPtrNum++;
        }
    }
}

void al::AudioKeeper::stopAllSe(s32 fadeFrames)
{
    al::SeList* seList = mSeList;
    sead::ListNode* next = seList->mPlayingList.mNext;
    while (next != &seList->mPlayingList) {
        al::Se* se = (al::Se*)field<s32>(next, 0x8);
        if (!se->isFree()) se->stop(fadeFrames);
        next = next->mNext;
    }
}

void al::SeList::stopAll(s32 fadeFrames)
{
    sead::ListNode* next = mPlayingList.mNext;
    while (next != &mPlayingList) {
        al::Se* se = (al::Se*)field<s32>(next, 0x8);
        if (!se->isFree() && se->isHold()) se->stop(fadeFrames);
        next = next->mNext;
    }
}

al::Se* al::SeList::start(void* emitterSource, s32 seId, al::SoundProperty* property, s32 holdFrames, sead::PtrArrayImpl* volumeControls)
{
    void** node = mFreeNodes.mPtrs;
    void** nodeEnd = &node[mFreeNodes.mPtrNum];
    if (node != nodeEnd) {
        for (;;) {
            s32 freeSe = field<s32>(*node, 0x8);
            if (vcall<s32>(freeSe, 0x20) != 0) break;
            node = &node[1];
            if (node == nodeEnd) return mDummySe;
        }
        void* freeNode = *node;
        if (freeNode) {
            al::Se* se = (al::Se*)field<s32>(freeNode, 0x8);
            se->start(emitterSource, seId, property, holdFrames, volumeControls);
            mSoundDirector->addSound(se);
            s32 ownerList = field<s32>(freeNode, 0xC);
            if (ownerList != 0) {
                field<s32>(freeNode, 0xC) = 0;
                ((sead::ListNode*)freeNode)->erase();
                field<s32>(ownerList, 0x8)--;
            }
            field<s32>(freeNode, 0xC) = (s32)&mPlayingList;
            insertListNodeFirst((sead::ListImpl*)&mPlayingList, (sead::ListNode*)freeNode);
            mPlayingNum++;
            return se;
        }
    }
    return mDummySe;
}

void al::SeList::update()
{
    sead::ListNode* node = mPlayingList.mNext;
    sead::ListNode* nextNode = node->mNext;
    while (node != &mPlayingList) {
        al::Se* se = (al::Se*)field<s32>(node, 0x8);
        if (!se->isFinished()) {
            se->update();
        } else {
            sead::ListNode* finishedNode = node;
            s32 ownerList = field<s32>(node, 0xC);
            if (ownerList != 0) {
                field<s32>(finishedNode, 0xC) = 0;
                finishedNode->erase();
                field<s32>(ownerList, 0x8)--;
            }
        }
        node = nextNode;
        nextNode = nextNode->mNext;
    }
}

void al::Scene::initAndLoadStageResource(const char* stageName, s32 scenario, sead::Heap* heap)
{
    al::StageResourceKeeper* stageResourceKeeper = new al::StageResourceKeeper();
    mStageResourceKeeper = stageResourceKeeper;
    (stageResourceKeeper)->initAndLoadResource(stageName, scenario, heap);
}

void al::StageResourceKeeper::initAndLoadResource(const char* stageName, s32 scenario, sead::Heap* heap)
{
    s32 archivePath[35];
    s32 preLoadListName[12];
    s32 i = 0;
    s32 v2 = i;
    mResources = (al::Resource**)operator new[](0xC);
    do {
        field<s32>(archivePath, 0x4) = (s32)archivePath + 0xC;
        field<s32>(archivePath, 0x8) = 128;
        field<u8>(archivePath, 0x8B) = v2;
        field<u8>(archivePath, 0xC) = v2;
        field<s32>(archivePath, 0x0) = (s32)data_003D7ABC;
        al::makeStageDataArchivePath((sead::BufferedSafeString*)archivePath, stageName, scenario, (const char*)data_003F1A6C[i]);
        if (!al::isExistArchive(*(sead::SafeString*)archivePath)) {
            mResources[i] = (al::Resource*)v2;
        } else {
            mResources[i] = al::findOrCreateResource(*(sead::SafeString*)archivePath);
            if (i == 0) {
                field<s32>(preLoadListName, 0x2C) = (s32)*mResources;
                new (preLoadListName) sead::FormatFixedSafeString<32>("PreLoadFileList%d", scenario);
                sead::FormatFixedSafeString<32> preLoadFileName("%s.byml", ((sead::SafeString*)preLoadListName)->cstr());
                if ((((al::Resource*)field<s32>(preLoadListName, 0x2C))->isExistFile(preLoadFileName) ^ 1) == 0) {
                    al::ByamlIter byamlIter(((al::Resource*)field<s32>(preLoadListName, 0x2C))->getByml(*(sead::SafeString*)preLoadListName));
                    sead::Heap* heap2 = heap;
                    if (!heap2) heap2 = al::getSceneResourceHeap();
                    al::requestPreLoadFiles(byamlIter, heap2);
                }
            }
        }
        i++;
    } while (i < 3);
}

al::StageResourceKeeper::StageResourceKeeper()
{
    mResources = NULL;
}

al::ExecuteRequestKeeper::ExecuteRequestKeeper(s32 maxActorNum)
{
    void* newList;
    s32 i = 0;
    s32 empty = i;
    do {
        void* requestList = operator new(0xC);
        if (!requestList) {
            newList = NULL;
        } else {
            field<s32>(requestList, 0x0) = maxActorNum;
            field<s32>(requestList, 0x4) = empty;
            newList = requestList;
            field<s32>(requestList, 0x8) = empty;
            void* actors = operator new[](maxActorNum << 2);
            if (actors) constructArray(actors, (void*)&func_001D8D6C, 4, maxActorNum);
            field<s32>(newList, 0x8) = (s32)actors;
        }
        field<s32>(this, i * 4) = (s32)newList;
        i++;
    } while (i < 4);
}

void al::SoundDirector::addSound(al::Se* se)
{
    sead::ListNode* listNode = se ? &se->mListNode : NULL;
    s32 ownerList = field<s32>(listNode, 0xC);
    if (ownerList != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        field<s32>(ownerList, 0x8)--;
    }
    field<s32>(listNode, 0xC) = (s32)this;
    ((sead::ListNode*)this)->insertFront(listNode);
    mSoundNum++;
}

bool al::ExecuteTableHolderDraw::tryRegisterFunctor(const al::FunctorBase& functor, const char* listName)
{
    s32 isRegistered = 0;
    s32 listIndex = isRegistered;
    if (mFunctorListNum > 0) {
        do {
            al::ExecutorListFunctor* functorList = mFunctorLists[listIndex];
            if (al::isEqualString(functorList->mName, listName)) {
                functorList->registerFunctor(functor);
                isRegistered = 1;
            }
            listIndex++;
        } while (mFunctorListNum > listIndex);
    }
    return isRegistered;
}

void al::ExecuteTableHolderDraw::createExecutorListTable()
{
    for (s32 i = 0; mActorListNum > i; i++) {
        mActorLists[i]->createExecutorTable(0, 0, 0);
    }
    mActiveListNum = 0;
    for (s32 j = 0; mListNum > j; j++) {
        al::ExecutorListBase* list = mLists[j];
        if (list->isActive()) mActiveListNum++;
    }
    mActiveLists = (al::ExecutorListBase**)operator new[](mActiveListNum << 2);
    s32 activeIndex = 0;
    s32 listIndex = activeIndex;
    if (mListNum > 0) {
        do {
            al::ExecutorListBase* activeList = mLists[listIndex];
            if (activeList->isActive()) {
                mActiveLists[activeIndex] = activeList;
                activeIndex++;
            }
            listIndex++;
        } while (mListNum > listIndex);
    }
}

al::ExecuteTableHolderDraw::ExecuteTableHolderDraw()
{
    mName = NULL;
    mActiveListNum = 0;
    mActiveLists = NULL;
    mListNum = 0;
    mMaxListNum = 0;
    mLists = NULL;
    mMaxActorListNum = 0;
    mActorListNum = 0;
    mActorLists = NULL;
    mMaxLayoutListNum = 0;
    mLayoutListNum = 0;
    mLayoutLists = NULL;
    mMaxDrawListNum = 0;
    mDrawListNum = 0;
    mDrawLists = NULL;
    mMaxFunctorListNum = 0;
    mFunctorListNum = 0;
    mFunctorLists = NULL;
    mRenderContext = NULL;
    mLayoutSystem = NULL;
}

al::ExecuteTableHolderDraw::~ExecuteTableHolderDraw()
{
    for (s32 i = 0; mActorListNum > i; i++) {
        al::ExecutorListActorModelDrawBase* actorLists = mActorLists[i];
        if (actorLists) delete actorLists;
    }
}

void al::ExecuteTableHolderUpdate::createExecutorListTable()
{
    for (s32 i = 0; mActorListNum > i; i++) {
        mActorLists[i]->createExecutorTable();
    }
    mActiveListNum = 0;
    for (s32 j = 0; mListNum > j; j++) {
        al::ExecutorListBase* list = mLists[j];
        if (list->isActive()) mActiveListNum++;
    }
    mActiveLists = (al::ExecutorListBase**)operator new[](mActiveListNum << 2);
    s32 activeIndex = 0;
    s32 listIndex = activeIndex;
    if (mListNum > 0) {
        do {
            al::ExecutorListBase* activeList = mLists[listIndex];
            if (activeList->isActive()) {
                mActiveLists[activeIndex] = activeList;
                activeIndex++;
            }
            listIndex++;
        } while (mListNum > listIndex);
    }
}

void al::ExecuteTableHolderUpdate::init(al::ExecuteOrder* orders, s32 orderNum)
{
    void* actorList;
    void* otherList;
    mMaxListNum = orderNum;
    s32 actorListNum = 0;
    s32 orderIndex = actorListNum;
    mLists = (al::ExecutorListBase**)operator new[](orderNum << 2);
    if (orderNum > 0) {
        do {
            al::ExecuteOrder* executeOrder = &orders[orderIndex];
            if (al::isEqualString(executeOrder->mTypeName, "ActorMovement") || al::isEqualString(executeOrder->mTypeName, "ActorCalcAnim") || al::isEqualString(executeOrder->mTypeName, "ActorMovementCalcAnim")) actorListNum++;
            orderIndex++;
        } while (orderIndex < orderNum);
    }
    mMaxActorListNum = actorListNum;
    mActorLists = (al::ExecutorListActorExecuteBase**)operator new[](actorListNum << 2);
    s32 layoutListNum = al::countExecuteOrder(orders, orderNum, "LayoutUpdate");
    mMaxLayoutListNum = layoutListNum;
    mLayoutLists = (al::ExecutorListLayoutUpdate**)operator new[](layoutListNum << 2);
    s32 executeListNum = al::countExecuteOrder(orders, orderNum, "Execute");
    mMaxExecuteListNum = executeListNum;
    mExecuteLists = (al::ExecutorListIUseExecutorUpdate**)operator new[](executeListNum << 2);
    s32 functorListNum = al::countExecuteOrder(orders, orderNum, "Functor");
    mMaxFunctorListNum = functorListNum;
    mFunctorLists = (al::ExecutorListFunctor**)operator new[](functorListNum << 2);
    s32 j = 0;
    if (mMaxListNum > 0) {
        do {
            al::ExecuteOrder* executeOrder2 = &orders[j];
            void* list = NULL;
            if (!executeOrder2->isType("ActorMovement")) {
                if (!executeOrder2->isType("ActorCalcAnim")) {
                    if (executeOrder2->isType("ActorMovementCalcAnim")) {
                        list = new al::ExecutorListActorMovementCalcAnim(executeOrder2->mListName, executeOrder2->mMaxExecutorNum);
                        mActorLists[mActorListNum] = (al::ExecutorListActorExecuteBase*)list;
                        mActorListNum++;
                        goto LC2;
                    }
                    if (!executeOrder2->isType("LayoutUpdate")) {
                        if (executeOrder2->isType("Execute")) {
                            list = new al::ExecutorListIUseExecutorUpdate(executeOrder2->mListName, executeOrder2->mMaxExecutorNum);
                            mExecuteLists[mExecuteListNum] = (al::ExecutorListIUseExecutorUpdate*)list;
                            mExecuteListNum++;
                            goto LC2;
                        }
                        if (!executeOrder2->isType("Functor")) goto LC2;
                        otherList = new al::ExecutorListFunctor(executeOrder2->mListName);
                        mFunctorLists[mFunctorListNum] = (al::ExecutorListFunctor*)otherList;
                        mFunctorListNum++;
                    } else {
                        otherList = new al::ExecutorListLayoutUpdate(executeOrder2->mListName, executeOrder2->mMaxExecutorNum);
                        mLayoutLists[mLayoutListNum] = (al::ExecutorListLayoutUpdate*)otherList;
                        mLayoutListNum++;
                    }
                    list = otherList;
                    goto LC2;
                }
                actorList = new al::ExecutorListActorCalcAnim(executeOrder2->mListName, executeOrder2->mMaxExecutorNum);
            } else {
                actorList = new al::ExecutorListActorMovement(executeOrder2->mListName, executeOrder2->mMaxExecutorNum);
            }
            list = actorList;
            mActorLists[mActorListNum] = (al::ExecutorListActorExecuteBase*)actorList;
            mActorListNum++;
        LC2:;
            j++;
            mLists[mListNum] = (al::ExecutorListBase*)list;
            mListNum++;
        } while (mMaxListNum > j);
    }
}

al::ExecuteTableHolderUpdate::ExecuteTableHolderUpdate()
{
    mActiveListNum = 0;
    mActiveLists = NULL;
    mListNum = 0;
    mMaxListNum = 0;
    mLists = NULL;
    mMaxActorListNum = 0;
    mActorListNum = 0;
    mActorLists = NULL;
    mMaxLayoutListNum = 0;
    mLayoutListNum = 0;
    mLayoutLists = NULL;
    mMaxExecuteListNum = 0;
    mExecuteListNum = 0;
    mExecuteLists = NULL;
    mMaxFunctorListNum = 0;
    mFunctorListNum = 0;
    mFunctorLists = NULL;
}

void al::CommandListCacheWork::setRange(s32 bufferOffset, s32 bufferSize, s32 requestIndex, s32 requestNum)
{
    al::applyCommandListPatches(mCommandList);
    mBufferOffset = bufferOffset;
    mBufferSize = bufferSize;
    mRequestIndex = requestIndex;
    mRequestNum = requestNum;
}

al::ProjTex1dMatrix* func_001E5B48(al::ProjTex1dMatrix* a0)
{
    a0->mMatrix = NULL;
    a0->unk4 = 0.0f;
    a0->unk8 = 0.0f;
    a0->unkC = 1;
    a0->mMatrix = (sead::Matrix34f*)operator new(0x30);
    return a0;
}

void al::MiiSystem::finalize()
{
    if (mIconDrawer) mIconDrawer = NULL;
    HiddenMiiReader* hiddenMiiReader = mHiddenMiiReader;
    if (hiddenMiiReader) {
        hiddenMiiReader->~HiddenMiiReader();
        operator delete(hiddenMiiReader);
        mHiddenMiiReader = NULL;
    }
    if (mTextureHolder) mTextureHolder = NULL;
    mIsPartsCreated = false;
}

void al::finalizeMiiSystem()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::MiiSystem* miiSystem = systemKit->mMiiSystem;
    if (!miiSystem) return;
    miiSystem->finalize();
}

static inline void copyLight(al::MapLight* to, const al::MapLight& from)
{
    to->mName = from.mName;
    to->mLight.copy(from.mLight);
}

void al::adjustMapLightHeap(al::MapLight* lights, s32 hole, s32 num, al::MapLight value, void* isLess)
{
    bool (*less)(const al::MapLight&, const al::MapLight&) = (bool (*)(const al::MapLight&, const al::MapLight&))isLess;
    s32 top = hole;
    s32 child = 2 * hole + 2;
    while (child < num) {
        if (less(lights[child], lights[child - 1])) child--;
        copyLight(&lights[hole], lights[child]);
        hole = child;
        child = 2 * child + 2;
    }
    if (child == num) {
        copyLight(&lights[hole], lights[child - 1]);
        hole = child - 1;
    }

    al::MapLight pushed = value;
    s32 parent = (hole - 1) / 2;
    while (hole > top && less(lights[parent], pushed)) {
        copyLight(&lights[hole], lights[parent]);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    copyLight(&lights[hole], pushed);
}

static inline void copyLight(al::AreaLight* to, const al::AreaLight& from)
{
    to->mName = from.mName;
    to->mInterpolateStep = from.mInterpolateStep;
    to->mPlayerLight.copy(from.mPlayerLight);
    to->mCharaLight.copy(from.mCharaLight);
    to->mObjLight.copy(from.mObjLight);
}

void al::adjustAreaLightHeap(al::AreaLight* lights, s32 hole, s32 num, al::AreaLight value, void* isLess)
{
    bool (*less)(const al::AreaLight&, const al::AreaLight&) = (bool (*)(const al::AreaLight&, const al::AreaLight&))isLess;
    s32 top = hole;
    s32 child = 2 * hole + 2;
    while (child < num) {
        if (less(lights[child], lights[child - 1])) child--;
        copyLight(&lights[hole], lights[child]);
        hole = child;
        child = 2 * child + 2;
    }
    if (child == num) {
        copyLight(&lights[hole], lights[child - 1]);
        hole = child - 1;
    }

    al::AreaLight pushed = value;
    s32 parent = (hole - 1) / 2;
    while (hole > top && less(lights[parent], pushed)) {
        copyLight(&lights[hole], lights[parent]);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    copyLight(&lights[hole], pushed);
}

sead::FileDevice* sead::FileDevice::tryOpenDirectory(sead::DirectoryHandle* handle, const sead::SafeString& path)
{
    sead::FileDevice* fileDevice;
    if (!mPermission || !handle) {
        fileDevice = NULL;
    } else {
        fileDevice = doOpenDirectory_(handle, path);
        handle->mDevice = fileDevice;
    }
    return fileDevice;
}

bool al::ExecuteOrder::isType(const char* typeName)
{
    return al::isEqualString(mTypeName, typeName);
}

s32 al::countExecuteOrder(al::ExecuteOrder* orders, s32 orderNum, const char* typeName)
{
    s32 orderCount = 0;
    s32 orderIndex = orderCount;
    if (orderNum > 0) {
        do {
            if (al::isEqualString(orders[orderIndex].mTypeName, typeName)) orderCount++;
            orderIndex++;
        } while (orderIndex < orderNum);
    }
    return orderCount;
}

void al::CommandListSection::end()
{
    s32 bufferOffset;
    s32 requestNum;
    nngxGetCmdlistParameteri(0x202, &bufferOffset);
    nngxGetCmdlistParameteri(0x203, &requestNum);
    s32 requestStart = mRequestStart;
    mBufferSize = bufferOffset - mBufferStart;
    mRequestNum = requestNum - requestStart;
}

void al::ExecuteTableHolderDraw::init(const char* name, al::ExecuteOrder* orders, s32 orderNum)
{
    void* otherList;
    al::LayoutSystem* layoutSystem;
    mName = name;
    mMaxListNum = orderNum;
    s32 actorListNum = 0;
    s32 orderIndex = actorListNum;
    mLists = (al::ExecutorListBase**)operator new[](orderNum << 2);
    if (orderNum > 0) {
        do {
            al::ExecuteOrder* executeOrder = &orders[orderIndex];
            if (al::isEqualString(executeOrder->mTypeName, "ActorModelDraw") || al::isEqualString(executeOrder->mTypeName, "ActorModelDrawModelCache")) actorListNum++;
            orderIndex++;
        } while (orderIndex < orderNum);
    }
    mMaxActorListNum = actorListNum;
    s32 layoutListNum = 0;
    s32 layoutOrderIndex = layoutListNum;
    mActorLists = (al::ExecutorListActorModelDrawBase**)operator new[](actorListNum << 2);
    if (orderNum > 0) {
        do {
            al::ExecuteOrder* executeOrder2 = &orders[layoutOrderIndex];
            if (al::isEqualString(executeOrder2->mTypeName, "LayoutDraw") || al::isEqualString(executeOrder2->mTypeName, "LayoutDrawBottom")) layoutListNum++;
            layoutOrderIndex++;
        } while (layoutOrderIndex < orderNum);
    }
    mMaxLayoutListNum = layoutListNum;
    mLayoutLists = (al::ExecutorListLayoutDrawBase**)operator new[](layoutListNum << 2);
    s32 drawListNum = al::countExecuteOrder(orders, orderNum, "Draw");
    mMaxDrawListNum = drawListNum;
    mDrawLists = (al::ExecutorListIUseExecutorDraw**)operator new[](drawListNum << 2);
    s32 functorListNum = al::countExecuteOrder(orders, orderNum, "Functor");
    mMaxFunctorListNum = functorListNum;
    mFunctorLists = (al::ExecutorListFunctor**)operator new[](functorListNum << 2);
    s32 k = 0;
    if (mMaxListNum > 0) {
        do {
            al::ExecuteOrder* executeOrder3 = &orders[k];
            void* list = NULL;
            if (!executeOrder3->isType("ActorModelDraw")) {
                if (!executeOrder3->isType("ActorModelDrawModelCache")) {
                    if (!executeOrder3->isType("LayoutDraw")) {
                        if (!executeOrder3->isType("LayoutDrawBottom")) {
                            if (executeOrder3->isType("Draw")) {
                                otherList = new al::ExecutorListIUseExecutorDraw(executeOrder3->mListName, executeOrder3->mMaxExecutorNum);
                                mDrawLists[mDrawListNum] = (al::ExecutorListIUseExecutorDraw*)otherList;
                                mDrawListNum++;
                                goto LF5;
                            }
                            if (!executeOrder3->isType("Functor")) goto LF6;
                            otherList = new al::ExecutorListFunctor(executeOrder3->mListName);
                            mFunctorLists[mFunctorListNum] = (al::ExecutorListFunctor*)otherList;
                            mFunctorListNum++;
                            goto LF5;
                        }
                        otherList = new al::ExecutorListLayoutDrawBottom(executeOrder3->mListName, executeOrder3->mMaxExecutorNum);
                        mLayoutLists[mLayoutListNum] = (al::ExecutorListLayoutDrawBase*)otherList;
                        layoutSystem = mLayoutSystem;
                        mLayoutListNum++;
                        if (!layoutSystem) goto LF5;
                    } else {
                        otherList = new al::ExecutorListLayoutDraw(executeOrder3->mListName, executeOrder3->mMaxExecutorNum);
                        mLayoutLists[mLayoutListNum] = (al::ExecutorListLayoutDrawBase*)otherList;
                        layoutSystem = mLayoutSystem;
                        mLayoutListNum++;
                        if (!layoutSystem) goto LF5;
                    }
                    field<s32>(otherList, 0x14) = (s32)layoutSystem;
                } else {
                    otherList = new al::ExecutorListActorModelDrawModelCache(executeOrder3->mListName, executeOrder3->mMaxExecutorNum);
                    mActorLists[mActorListNum] = (al::ExecutorListActorModelDrawBase*)otherList;
                    nw::gfx::RenderContext* renderContext = mRenderContext;
                    mActorListNum++;
                    if (renderContext) field<s32>(otherList, 0x18) = (s32)renderContext;
                }
            LF5:;
                list = otherList;
            } else {
                al::ExecutorListActorModelDraw* actorList = new al::ExecutorListActorModelDraw(executeOrder3->mListName, executeOrder3->mMaxExecutorNum);
                list = actorList;
                mActorLists[mActorListNum] = (al::ExecutorListActorModelDrawBase*)actorList;
                nw::gfx::RenderContext* renderContext2 = mRenderContext;
                mActorListNum++;
                if (renderContext2) field<s32>(list, 0x18) = (s32)renderContext2;
            }
        LF6:;
            k++;
            mLists[mListNum] = (al::ExecutorListBase*)list;
            mListNum++;
        } while (mMaxListNum > k);
    }
}

void al::ModelRenderer::drawCache(sead::Camera* camera, sead::Projection* projection)
{
    mProjectionUpdater->mProjection = projection;
    mViewUpdater->mCamera = camera;
    mCamera->updateMatrices();
    mRenderContext->setCamera(mCamera, true);
    mRenderContext->reset();
    nw::gfx::ResShader* resShader = nw::gfx::resolveShaderReference(&unk28.unk0);
    s32 programTableOffset = resShader->mProgramsOffset;
    nw::gfx::ResShaderProgram* resShaderProgram = NULL;
    s32 programTable = (s32)(programTableOffset != 0 ? (u8*)resShader + programTableOffset + 0x2C : (u8*)resShaderProgram);
    s32 programOffset = field<s32>(programTable, 0x0);
    if (programOffset != 0) resShaderProgram = (nw::gfx::ResShaderProgram*)(programOffset + programTable);
    mRenderContext->mShaderContext->setShaderProgram(resShaderProgram);
    mCommandListCaches[mCacheIndex]->use();
}

void al::LightParam::load(const al::ByamlIter& iter)
{
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[0], "Ambient.r");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[1], "Ambient.g");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[2], "Ambient.b");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[3], "Ambient.a");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[4], "Diffuse.r");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[5], "Diffuse.g");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[6], "Diffuse.b");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[7], "Diffuse.a");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[8], "Specular0.r");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[9], "Specular0.g");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[10], "Specular0.b");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[11], "Specular0.a");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[12], "Specular1.r");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[13], "Specular1.g");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[14], "Specular1.b");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[15], "Specular1.a");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[16], "ConstantColor5.r");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[17], "ConstantColor5.g");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[18], "ConstantColor5.b");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mColors[19], "ConstantColor5.a");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mDirection.x, "Direction.x");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mDirection.y, "Direction.y");
    ((al::ByamlIter&)iter).tryGetFloatByKey(&mDirection.z, "Direction.z");
    ((al::ByamlIter&)iter).tryGetBoolByKey(&mIsCameraFollow, "IsCameraFollow");
}

void al::EffectSystem::init()
{
    nw::eft::Config config;
    config.unk8 = 0;
    config.unk9 = 7;
    config.unkB = 7;
    config.unkC = 4;
    config.unkA = 0xB;
    config.unkD = 6;
    config.mHeap = NULL;
    config.mDynamicHeap = NULL;
    void* system = operator new(0x8D0);
    if (system) new (system) nw::eft::System(&config);
    mSystem = (nw::eft::System*)system;
    mDrawers = (al::EffectDrawer**)operator new[](mGroupNum << 2);
    for (s32 i = 0; mGroupNum > i; i++) {
        mDrawers[i] = new al::EffectDrawer(this, i, (al::EffectDrawerParam*)((i << 3) + (s32)data_003A21E8));
    }
    void* file = al::findOrCreateResource("EffectData/EffectData")->getFile("EffectData.ptcl");
    mSystem->entryResource(NULL, file, 0, 0);
    if (!mDataTable) {
        mDataTable = new al::EffectDataTable();
    }
}

void al::ModelRenderer::endRecordCache()
{
    mCommandListCaches[mCacheIndex]->endRecord();
}

void al::CommandListCache::endRecord()
{
    if (!mIsCopyCommand) {
        if (mIsUseBuffer) mSection->end();
        nngx::splitDrawCmdlistIfUsed();
    }
    nngxStopCmdlistSave(&mBufferOffset, (s32*)&mBufferSize, &mRequestIndex, &mRequestNum);
    if (mIsCopyCommand) {
        if (!mIsUseBuffer) goto L28;
        mSection->end();
    }
    if (mIsUseBuffer) mBuffer->store(mSection, mIsCopyCommand);
    if (!mIsCopyCommand) mWork->setRange(mBufferOffset, mBufferSize, mRequestIndex, mRequestNum);
L28:;
    nngxBindCmdlist(mPrevCommandList);
    if (mIsUseBuffer) mBuffer->copyToVideoMemory();
    sead::FormatFixedSafeString<32> symbolName("BindCmdListRestore[%d]\n", mPrevCommandList);
}

void al::ModelRenderer::beginRecordCache()
{
    s32 nextCacheIndex = mCacheIndex == 0 ? 1 : 0;
    mCacheIndex = nextCacheIndex;
    mCommandListCaches[nextCacheIndex]->beginRecord();
}

void al::CommandListCache::beginRecord()
{
    s32 prevCommandList[2];
    field<s32>(prevCommandList, 0x0) = 0;
    nngxGetCmdlistParameteri(0x207, (s32*)prevCommandList);
    mPrevCommandList = field<s32>(prevCommandList, 0x0);
    mBufferOffset = 0;
    mBufferSize = 0;
    mRequestNum = 0;
    mRequestIndex = 0;
    nngxBindCmdlist(mCommandList);
    if (mIsUseBuffer) mSection->begin(mCommandList);
    mWork->setCommandList(mCommandList);
    sead::FormatFixedSafeString<32> symbolName("BindCmdList[Cache:%d]\n", mCommandList);
    nngxClearCmdlist();
    nngxStartCmdlistSave();
}

void clearBoundTextures()
{
    for (s32 i = 0; i < 0x18; i++) {
        sSentLookupTables[i] = NULL;
    }
}

void al::Resource::getEntryName(sead::BufferedSafeString* out, const sead::SafeString& path, s32 index)
{
    s32 directoryHandle[14];
    new (directoryHandle) sead::IDisposer();
    field<s32>(directoryHandle, 0x10) = 0;
    field<s32>(directoryHandle, 0x14) = 0;
    field<s32>(directoryHandle, 0x18) = 0;
    field<s32>(directoryHandle, 0x1C) = 0;
    field<s32>(directoryHandle, 0x20) = 0;
    field<s32>(directoryHandle, 0x24) = 0;
    field<s32>(directoryHandle, 0x28) = 0;
    field<s32>(directoryHandle, 0x2C) = 0;
    field<s32>(directoryHandle, 0x0) = (s32)data_003D9C84;
    field<s32>(directoryHandle, 0x30) = 0;
    mDevice->tryOpenDirectory((sead::DirectoryHandle*)directoryHandle, path);
    sead::ArchiveFileDevice* device = mDevice;
    field<s32>(directoryHandle, 0x34) = 0;
    device->tryReadDirectory((u32*)((s32)directoryHandle + 0x34), (sead::DirectoryHandle*)directoryHandle, &sDirectoryEntries[0], 0x200);
    mDevice->tryCloseDirectory((sead::DirectoryHandle*)directoryHandle);
    out->format("%s", sDirectoryEntries[index].mName.cstr());
    sead::FileDevice* fileDevice2 = (sead::FileDevice*)field<s32>(directoryHandle, 0x10);
    field<s32>(directoryHandle, 0x0) = (s32)data_003D9C84;
    if (fileDevice2) fileDevice2->tryCloseDirectory((sead::DirectoryHandle*)directoryHandle);
    (((sead::IDisposer*)(sead::IDisposer*)directoryHandle))->sead::IDisposer::~IDisposer();
}

s32 al::Resource::getEntryNum(const sead::SafeString& path)
{
    s32 directoryHandle[13];
    u32 entryNum;
    new (((sead::DirectoryHandle*)directoryHandle)) sead::IDisposer();
    ((sead::DirectoryHandle*)directoryHandle)->mDevice = NULL;
    ((sead::DirectoryHandle*)directoryHandle)->mHandleBuffer[0] = 0;
    ((sead::DirectoryHandle*)directoryHandle)->mHandleBuffer[1] = 0;
    ((sead::DirectoryHandle*)directoryHandle)->mHandleBuffer[2] = 0;
    ((sead::DirectoryHandle*)directoryHandle)->mHandleBuffer[3] = 0;
    ((sead::DirectoryHandle*)directoryHandle)->mHandleBuffer[4] = 0;
    ((sead::DirectoryHandle*)directoryHandle)->mHandleBuffer[5] = 0;
    ((sead::DirectoryHandle*)directoryHandle)->mHandleBuffer[6] = 0;
    field<s32>(((sead::DirectoryHandle*)directoryHandle), 0x0) = (s32)data_003D9C84;
    ((sead::DirectoryHandle*)directoryHandle)->mHandleBuffer[7] = 0;
    if (!mDevice->tryOpenDirectory(((sead::DirectoryHandle*)directoryHandle), path)) {
        sead::FileDevice* device = ((sead::DirectoryHandle*)directoryHandle)->mDevice;
        field<s32>(((sead::DirectoryHandle*)directoryHandle), 0x0) = (s32)data_003D9C84;
        if (device) device->tryCloseDirectory(((sead::DirectoryHandle*)directoryHandle));
        (((sead::IDisposer*)((sead::DirectoryHandle*)directoryHandle)))->sead::IDisposer::~IDisposer();
        return 0;
    }
    sead::ArchiveFileDevice* device2 = mDevice;
    entryNum = 0;
    device2->tryReadDirectory(&entryNum, ((sead::DirectoryHandle*)directoryHandle), &sDirectoryEntries[0], 0x200);
    s32 entryNum2 = entryNum;
    mDevice->tryCloseDirectory(((sead::DirectoryHandle*)directoryHandle));
    sead::FileDevice* device3 = ((sead::DirectoryHandle*)directoryHandle)->mDevice;
    field<s32>(((sead::DirectoryHandle*)directoryHandle), 0x0) = (s32)data_003D9C84;
    if (device3) device3->tryCloseDirectory(((sead::DirectoryHandle*)directoryHandle));
    (((sead::IDisposer*)((sead::DirectoryHandle*)directoryHandle)))->sead::IDisposer::~IDisposer();
    return entryNum2;
}

al::SoundListenerList* al::getSoundListenerList()
{
    SoundSystem* soundSystem = getSoundSystem();
    return soundSystem->mListenerList;
}

al::SoundListener* al::SoundListenerList::getListener(s32 index)
{
    return mListeners.at(index);
}

void al::SoundDirector::removeModifier(al::SoundModifier* modifier)
{
    s32 i;
    s32 checkedNum;
    s32 ptrNum = mModifiers.mPtrNum;
    if (ptrNum <= 0) {
        checkedNum = 0;
    } else {
        checkedNum = ptrNum & 1;
        i = 0;
        if (checkedNum > 0) {
            al::SoundModifier** modifiers = mModifiers.ptrs();
            do {
                if (modifiers[i] == modifier) goto L23;
                i++;
            } while (checkedNum > i);
        }
    }
    i = checkedNum;
    if (checkedNum < ptrNum) {
        al::SoundModifier** otherModifiers = mModifiers.ptrs();
        for (;;) {
            if (otherModifiers[i] == modifier) goto L23;
            if (otherModifiers[i + 1] == modifier) break;
            i += 2;
            if (ptrNum <= i) goto L22;
        }
        i++;
        goto L23;
    }
L22:;
    i = -1;
L23:;
    ((sead::PtrArrayImpl*)&mModifiers)->erase(i, 1);
}

SoundSystem* getSoundSystem()
{
    RootTask* rootTask = al::getApplication()->getRootTask();
    return rootTask->mSoundSystem;
}

void TimerSePlayer::update()
{
    mAudioKeeper->update();
}

void al::AudioKeeper::update()
{
    if (mSeList->mPlayingNum <= 0) return;
    mEmitterHolder->update();
    mSeList->update();
}

void* al::ActorFactory::findCreator(const char* objectName)
{
    const char* entryObjectName;
    const char* className;
    s32 factoryEntry;
    s32 size = mObjectClassIter->getSize();
    s32 entryIndex = 0;
    if (size > 0) {
        for (;;) {
            al::ByamlIter entryIter;
            mObjectClassIter->tryGetIterByIndex(&entryIter, entryIndex);
            entryObjectName = NULL;
            if (entryIter.tryGetStringByKey(&entryObjectName, "ObjectName") && al::isEqualString(entryObjectName, objectName)) {
                className = NULL;
                if (entryIter.tryGetStringByKey(&className, "ClassName")) break;
            }
            entryIndex++;
            if (entryIndex >= size) return NULL;
        }
        const char* className2 = className;
        if (className2) {
            s32 i = 0;
            for (;;) {
                factoryEntry = (i << 3) + (s32)sActorFactoryEntries;
                if (al::isEqualString(className2, (const char*)field<s32>(factoryEntry, 0x0))) break;
                i++;
                if (i >= 0xE1) return NULL;
            }
            return (void*)field<s32>(factoryEntry, 0x4);
        }
    }
    return NULL;
}

void al::Scene::initCameraDirector()
{
    al::ISceneObj* iSceneObj = al::createSceneObj(cSceneObjId_CameraDirector);
    mCameraDirector = (al::CameraDirector*)iSceneObj;
    ((al::CameraDirector*)iSceneObj)->createParts();
    al::CameraDirector* cameraDirector = mCameraDirector;
    setSceneCamera(cameraDirector->mLookAtCamera, cameraDirector->mProjection, cameraDirector->mStereoCamera);
}

al::ActorFactory::ActorFactory()
{
    mResource = NULL;
    mObjectClassIter = NULL;
    mResource = al::findOrCreateResource("SystemData/CreatorClassNameTable");
    void* objectClassIter = operator new(8);
    if (!objectClassIter) {
        mObjectClassIter = (al::ByamlIter*)objectClassIter;
    } else {
        new (objectClassIter) al::ByamlIter(mResource->getByml("CreatorClassNameTable"));
        mObjectClassIter = (al::ByamlIter*)objectClassIter;
    }
}

bool al::Resource::isExistFile(const sead::SafeString& path)
{
    s32 isExist[1];
    sead::NarcArchiveRes* archive = mArchive;
    if (!archive) return false;
    field<s32>(isExist, 0x0) = (s32)archive;
    sead::ArchiveFileDevice* device = mDevice;
    if (device) {
        field<u8>(isExist, 0x0) = 0;
        device->tryIsExistFile((bool*)isExist, path);
        device = (sead::ArchiveFileDevice*)field<s8>(isExist, 0x0);
    }
    return (s32)device;
}

const char* al::setSoundListenerPoser(const char* name)
{
    const char* prevPoserName;
    al::SoundListener* listener = al::getSoundListenerList()->getListener(0);
    al::SoundListenerPoser* soundListenerPoser = listener->getCurrentPoser();
    listener->setPoser(name);
    al::resetSoundListenerMatrix();
    if (!soundListenerPoser) {
        prevPoserName = NULL;
    } else {
        prevPoserName = soundListenerPoser->getName().cstr();
    }
    return prevPoserName;
}

al::LayoutSystem* al::getLayoutSystem()
{
    RootTask* rootTask = al::getApplication()->getRootTask();
    return rootTask->mGameSystem->mLayoutSystem;
}

al::FontHolder* rp::getFontHolder()
{
    RootTask* rootTask = al::getApplication()->getRootTask();
    return rootTask->mGameSystem->mFontHolder;
}

void operator delete(void* memory)
{
    if (!memory) return;
    sead::Heap* heap = sHeapMgr->findContainHeap(memory);
    if (!heap) return;
    vcall<void>(heap, 0x18, (s32)memory);
}

al::Scene::~Scene()
{
    if (al::isExistSceneAudio()) al::getSceneAudio()->finalize();
    getSoundSystem()->resumeBgm();
    al::getApplication()->clearSceneInfo();
    rp::endMicLevelInput();
    al::LiveActorKit* liveActorKit = mLiveActorKit;
    if (liveActorKit) {
        liveActorKit->~LiveActorKit();
        operator delete(liveActorKit);
    }
}

void rp::finalizeMiiSystem()
{
    al::getApplication()->getRootTask();
    al::finalizeMiiSystem();
}

al::Scene::Scene()
{
    mAudioKeeper = NULL;
    mLiveActorKit = NULL;
    mLayoutKit = NULL;
    mSceneObjHolder = NULL;
    mActorFactory = NULL;
    mCameraDirector = NULL;
    mStageResourceKeeper = NULL;
    mStopFrame = 0;
    mStopCounter = 0;
    mIsAlive = false;
}

void al::Scene::drawBottomScreenLayout()
{
    al::drawKit(mLiveActorKit, (const char*)data_003B7814);
    mLiveActorKit->mEffectSystem->drawGroup(mLayoutKit->mLayoutSystem->mProjection, sIdentityMatrix34, 5);
}

void nngxUpdateState(s32 stateMask)
{
    nngx::ContextState* sContextState2 = sContextState;
    s32 dirtyMask = stateMask & ~sContextState2->mExcludedStateMask;
    if ((dirtyMask & 1) != 0) sContextState2->mDirtyFlags |= 0x100000;
    if ((dirtyMask & 2) != 0) sContextState2->mDirtyFlags |= 0x10000;
    if ((dirtyMask & 4) != 0) sContextState2->mDirtyFlags |= 0x1800000;
    if ((dirtyMask & 8) != 0) sContextState2->mDirtyFlags |= 0x600000;
    if ((dirtyMask & 16) != 0) sContextState2->mDirtyFlags |= 0x10000;
    if ((dirtyMask & 32) != 0) sContextState2->mDirtyFlags |= 0x80000;
    if ((dirtyMask & 64) == 0) {
        if ((dirtyMask & 128) == 0) goto L33;
    } else {
        s32* p = &sContextState2->mLoadedLuts[0];
        s32* p2 = &sContextState2->mLutUpdateNums[0];
        sContextState2->mDirtyFlags |= 0x2004038;
        sContextState2->mLoadedLuts[0] = 0;
        s32 i = 16;
        sContextState2->mLutUpdateNums[0] = 0;
        do {
            p[1] = 0;
            p2[1] = 0;
            p[2] = 0;
            p = &p[2];
            i--;
            p2[2] = 0;
            p2 = &p2[2];
        } while (i != 0);
        if ((dirtyMask & 128) == 0) goto L33;
    }
    sContextState2->mDirtyFlags |= 0x1C00;
L33:;
    if ((dirtyMask & 0x100) != 0) sContextState2->mDirtyFlags |= 1;
    if ((dirtyMask & 0x200) != 0) sContextState2->mDirtyFlags |= 0x80C2;
    if ((dirtyMask & 0x400) != 0) sContextState2->mDirtyFlags |= 4;
    if ((dirtyMask & 0x800) != 0) sContextState2->mDirtyFlags |= 0x100;
    if ((dirtyMask & 0x1000) != 0) sContextState2->mDirtyFlags |= 0x200;
    sContextState2->mInvalidStateMask |= dirtyMask;
}

StockItem rp::getStockItem()
{
    PlaySession* playSession = getPlaySession();
    if (!playSession->mDemoStageName) {
        GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
        return (StockItem)currentFile->mStockItem;
    }
    PlaySession* playSession2 = getPlaySession();
    return (StockItem)playSession2->mStockItem;
}

void al::Scene::drawBottomScreenBaseLayout()
{
    mLayoutKit->endInit();
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\170\201\133\203\130\201\151\211\272\211\346\226\312\201\152" /* ２Ｄベース（下画面） */);
    mLiveActorKit->mEffectSystem->drawGroup(mLayoutKit->mLayoutSystem->mProjection, sIdentityMatrix34, 4);
}

void al::Scene::appear()
{
    if (!mIsAlive) mIsAlive = true;
}

void al::LiveActorKit::endInit()
{
    s32 functor[3];
    field<s32>(functor, 0x4) = (s32)&rp::fillPlayerShadowVolume;
    field<s32>(functor, 0x0) = (s32)data_003D5A2C;
    al::registerExecutorFunctorDraw("\203\166\203\214\203\103\203\204\201\133\211\145\203\173\203\212\203\205\201\133\203\200\202\314\203\164\203\102\203\213" /* プレイヤー影ボリュームのフィル */, *(al::FunctorBase*)functor);
    field<s32>(functor, 0x0) = (s32)data_003D5A2C;
    field<s32>(functor, 0x4) = (s32)&rp::fillShadowVolume;
    al::registerExecutorFunctorDraw("\211\145\203\173\203\212\203\205\201\133\203\200\202\314\203\164\203\102\203\213" /* 影ボリュームのフィル */, *(al::FunctorBase*)functor);
    mEffectSystem->registerExecutor();
    mExecuteDirector->createExecutorListTable();
    mCollisionDirector->endInit();
    mFogDirector->endInit();
    mClippingDirector->endInit();
    s32 i = 0;
    for (;;) {
        al::LiveActorGroup* allActors = mAllActors;
        if (allActors->mActorNum <= i) break;
        al::LiveActor* actor = allActors->mActors[i];
        actor->initAfterPlacement();
        i++;
    }
}

void al::Scene::endInit(const al::ActorInitInfo& info)
{
    al::SceneObjHolder* sceneObjHolder = mSceneObjHolder;
    if (!sceneObjHolder) return;
    sceneObjHolder->initAfterPlacementSceneObj(info);
}

bool CourseId::isChampionship()
{
    s32 isResult;
    if (getCourseType() == cCourseType_Championship) {
        isResult = 1;
    } else {
        isResult = 0;
    }
    return isResult;
}

void CommonLayoutHolder::createLayouts(const al::LayoutInitInfo& info)
{
    if (mIsUseSpotLight) {
        mSpotLight = new Spotlight("\203\130\203\174\203\142\203\147\203\211\203\103\203\147" /* スポットライト */, info);
    }
    if (mIsUseCannonScope) {
        mCannonScope = new GameCannonScope(info);
    }
    if (mIsUseMessageWindow) {
        mMessageWindow = new WindowMessage("\203\201\203\142\203\132\201\133\203\127\203\105\203\103\203\223\203\150\203\105" /* メッセージウインドウ */, (al::LayoutInitInfo*)&info);
    }
    if (mIsUseLetterWindow) {
        mLetterWindow = new al::SimpleLayoutAppearWait("\216\350\216\206\203\105\203\102\203\223\203\150\203\105" /* 手紙ウィンドウ */, "PhotoOpening", info);
    }
    if (mIsUseChangeCover) {
        mChangeCover = new ChangeCover("\203\126\201\133\203\223\220\330\202\350\221\326\202\246\203\112\203\157\201\133" /* シーン切り替えカバー */, info);
    }
    if (mIsUseGuideView3D) {
        mGuideView3D = new GuideView3D(info);
    }
    m1UpLayout = new GameOneUp("1UP", info);
    void* countUp = operator new(64);
    if (countUp) {
        new (countUp) GameCountUp(info);
        field<s32>(countUp, 0x0) = (s32)data_003C9EF4;
        field<s32>(countUp, 0x4) = (s32)data_003C9F30;
        field<s32>(countUp, 0x8) = (s32)data_003C9F44;
    }
    mCountUp = (GameCountUp*)countUp;
    mWhiteFadeUpper = new al::WipeSimple("\224\222\203\164\203\106\201\133\203\150(\217\343\211\346\226\312)" /* 白フェード(上画面) */, "WipeFadeWhite", info, NULL);
    mWhiteFadeLower = new al::WipeSimple("\224\222\203\164\203\106\201\133\203\150(\211\272\211\346\226\312)" /* 白フェード(下画面) */, "WipeFadeWhiteD", info, NULL);
    mGuide3D = new Guide3D(info);
    mConfirmWindow = new WindowConfirm("\212\155\224\106\203\105\203\103\203\223\203\150\203\105" /* 確認ウインドウ */, (al::LayoutInitInfo*)&info);
}

void al::Scene::initCamera(al::Resource* stageResource)
{
    al::ByamlIter cameraParam;
    al::ByamlIter railInfo;
    if (stageResource) {
        if (stageResource->isExistFile("CameraParam.byml")) {
            al::ByamlIter cameraParamByml(stageResource->getByml("CameraParam"));
            cameraParam = cameraParamByml;
        }
        al::ByamlIter stageData(stageResource->getByml("StageData"));
        al::ByamlIter allRailInfos;
        stageData.tryGetIterByKey(&allRailInfos, "AllRailInfos");
        allRailInfos.tryGetIterByKey(&railInfo, "RailInfo");
    }
    mCameraDirector->init(cameraParam, railInfo);
}

void PlayerHolder::setPlayer(al::LiveActor* player)
{
    if (!player) return;
    mEntry = new PlayerHolderEntry(player);
}

al::Resource* al::StageResourceKeeper::getResourceSound()
{
    return mResources[2];
}

void al::initPlacementMap(al::Scene* scene, al::Resource* stageResource, const al::ActorInitInfo& info, const char* listName)
{
    const char* objectName;
    al::ByamlIter placementInfos;
    if (stageResource) {
        al::ByamlIter stageData(stageResource->getByml("StageData"));
        al::ByamlIter actorInfo;
        if (stageData.tryGetIterByKey(&actorInfo, "AllInfos")) {
            al::ByamlIter byamlIter;
            if (actorInfo.tryGetIterByKey(&placementInfos, listName) && scene->mActorFactory) {
                s32 size = placementInfos.getSize();
                for (s32 i = 0; i < size; i++) {
                    al::ByamlIter placementInfo;
                    placementInfos.tryGetIterByIndex(&placementInfo, i);
                    objectName = NULL;
                    if (al::tryGetObjectName(&objectName, placementInfo)) {
                        void* creator = scene->mActorFactory->findCreator(objectName);
                        if (creator) {
                            al::ActorInitInfo allInfos;
                            al::initActorInitInfo(&allInfos, &placementInfo, info);
                            al::initCreateActorWithPlacementInfo((al::LiveActor*)((s32 (*)(s32))creator)((s32)objectName), allInfos);
                        }
                    }
                }
            }
        }
    }
}

al::Resource* al::StageResourceKeeper::getResourceMap()
{
    return *mResources;
}

void al::Scene::initLight(al::Resource* stageResource, s32 scenario)
{
    s32 paramName[47];
    new ((void*)((s32)paramName + 0x50)) al::ByamlIter();
    if (stageResource) {
        if (!stageResource->isExistFile("LightParam.byml")) {
            new (paramName) sead::FormatFixedSafeString<64>("LightParam%d", scenario);
            new ((void*)((s32)paramName + 0x60)) sead::FormatFixedSafeString<64>("%s.byml", ((sead::SafeString*)paramName)->cstr());
            if (stageResource->isExistFile(*(sead::SafeString*)((s32)paramName + 0x60))) {
                new ((void*)((s32)paramName + 0xB0)) al::ByamlIter(stageResource->getByml(*(sead::SafeString*)paramName));
                copy<2>((void*)((s32)paramName + 0x50), (void*)((s32)paramName + 0xB0));
            }
        } else {
            new ((void*)((s32)paramName + 8)) al::ByamlIter(stageResource->getByml("LightParam"));
            copy<2>((void*)((s32)paramName + 0x50), (void*)((s32)paramName + 8));
        }
    }
    mLiveActorKit->mLightDirector->initStageLight(*(al::ByamlIter*)((s32)paramName + 0x50));
    if (stageResource) {
        if (!stageResource->isExistFile("AreaIdToLightNameTable.byml")) {
            new (paramName) sead::FormatFixedSafeString<64>("AreaIdToLightNameTable%d", scenario);
            new ((void*)((s32)paramName + 0x58)) sead::FormatFixedSafeString<64>("%s.byml", ((sead::SafeString*)paramName)->cstr());
            if (stageResource->isExistFile(*(sead::SafeString*)((s32)paramName + 0x58))) {
                new ((void*)((s32)paramName + 0xB0)) al::ByamlIter(stageResource->getByml(*(sead::SafeString*)paramName));
                copy<2>((void*)((s32)paramName + 0x50), (void*)((s32)paramName + 0xB0));
            }
        } else {
            new ((void*)((s32)paramName + 8)) al::ByamlIter(stageResource->getByml("AreaIdToLightNameTable"));
            copy<2>((void*)((s32)paramName + 0x50), (void*)((s32)paramName + 8));
        }
    }
    mLiveActorKit->mLightDirector->initAreaLightNameTable(*(al::ByamlIter*)((s32)paramName + 0x50));
    if (stageResource) {
        if (!stageResource->isExistFile("ModelToMapLightNameTable.byml")) {
            new (paramName) sead::FormatFixedSafeString<64>("ModelToMapLightNameTable%d", scenario);
            new ((void*)((s32)paramName + 0x60)) sead::FormatFixedSafeString<64>("%s.byml", ((sead::SafeString*)paramName)->cstr());
            if (stageResource->isExistFile(*(sead::SafeString*)((s32)paramName + 0x60))) {
                new ((void*)((s32)paramName + 0xB0)) al::ByamlIter(stageResource->getByml(*(sead::SafeString*)paramName));
                copy<2>((void*)((s32)paramName + 0x50), (void*)((s32)paramName + 0xB0));
            }
        } else {
            new ((void*)((s32)paramName + 8)) al::ByamlIter(stageResource->getByml("ModelToMapLightNameTable"));
            copy<2>((void*)((s32)paramName + 0x50), (void*)((s32)paramName + 8));
        }
    }
    mLiveActorKit->mLightDirector->initMapLightNameTable(*(al::ByamlIter*)((s32)paramName + 0x50));
    mLiveActorKit->mLightDirector->initAreaLightIds();
}

void al::Scene::initFog(al::Resource* stageResource, s32 scenario)
{
    s32 bd0[47];
    new ((void*)((s32)bd0 + 0xA8)) al::ByamlIter();
    if (stageResource) {
        if (!stageResource->isExistFile("FogParam.byml")) {
            new (bd0) sead::FormatFixedSafeString<64>("FogParam%d", scenario);
            new ((void*)((s32)bd0 + 0x58)) sead::FormatFixedSafeString<64>("%s.byml", ((sead::SafeString*)bd0)->cstr());
            if (stageResource->isExistFile(*(sead::SafeString*)((s32)bd0 + 0x58))) {
                new ((void*)((s32)bd0 + 0xB0)) al::ByamlIter(stageResource->getByml(*(sead::SafeString*)bd0));
                copy<2>((void*)((s32)bd0 + 0xA8), (void*)((s32)bd0 + 0xB0));
            }
        } else {
            new ((void*)((s32)bd0 + 16)) al::ByamlIter(stageResource->getByml("FogParam"));
            copy<2>((void*)((s32)bd0 + 0xA8), (void*)((s32)bd0 + 16));
        }
    }
    mLiveActorKit->mFogDirector->init(*(al::ByamlIter*)((s32)bd0 + 0xA8));
}

al::Resource* al::StageResourceKeeper::getResourceDesign()
{
    return mResources[1];
}

void al::Scene::initAreaObj()
{
    initAreaObjDirector(0, 0, 0);
    s32 i = 0;
    for (;;) {
        al::StageResourceKeeper* stageResourceKeeper = mStageResourceKeeper;
        if (i >= 3) break;
        al::Resource* resource = stageResourceKeeper->mResources[i];
        if (resource) {
            al::ByamlIter stageData(resource->getByml("StageData"));
            al::ByamlIter allInfos2;
            if (stageData.tryGetIterByKey(&allInfos2, "AllInfos")) al::createAreaObjGroups(allInfos2);
        }
        i++;
    }
    al::createAreaObjGroupBuffers();
    for (s32 j = 0; j < 3; j++) {
        al::Resource* resource2 = mStageResourceKeeper->mResources[j];
        if (resource2) {
            al::ByamlIter stageData2(resource2->getByml("StageData"));
            al::ByamlIter allInfos;
            if (stageData2.tryGetIterByKey(&allInfos, "AllInfos")) al::placeAreaObjs(allInfos);
        }
    }
}

void al::Scene::initSound(const char* stageName, s32 scenario, al::SoundListenerTarget* listenerTarget, const sead::SafeString& listenerPoserName, const char* seUserName, s32 maxSeNum)
{
    al::createSceneObj(cSceneObjId_SceneAudio);
    al::getSceneAudio()->init(stageName, scenario);
    if (listenerTarget) al::getSceneAudio()->initListenerUpdater(listenerTarget);
    al::getSceneAudio();
    al::SceneAudio* sceneAudio2 = al::getSceneAudio();
    sceneAudio2->getSceneObjName();
    if (seUserName) mAudioKeeper = al::createAudioKeeper(seUserName, maxSeNum);
    al::setSoundListenerPoser(listenerPoserName.cstr());
}

al::ISceneObj* al::createSceneObj(SceneObjId index)
{
    return al::getCurrentSceneObjHolder()->create(index);
}

void rp::createCameraShaker(sead::PerspectiveProjection* projection)
{
    CameraShaker* cameraShaker_ = new CameraShaker(projection);
    al::setSceneObj((al::ISceneObj*)cameraShaker_, cSceneObjId_CameraShaker);
}

void al::initActorInitInfo(al::ActorInitInfo* info, const al::ByamlIter& placementInfo, al::LayoutInitInfo* layoutInitInfo, al::LiveActorKit* kit)
{
    info->init(placementInfo, layoutInitInfo, kit->mExecuteDirector, kit->mEffectSystem);
}

void al::LayoutKit::createLayoutCameraInfo()
{
    void* cameraInfo = operator new(0x34);
    if (cameraInfo) {
        copy<3>(cameraInfo, (void*)&sead::Vector3f::zero);
        copy<3>((u8*)cameraInfo + 0xC, (void*)&sead::Vector3f::ez);
        s32 x5 = bits(sead::Vector3f::zero.x);
        s32 y = bits(sead::Vector3f::zero.y);
        field<s32>(cameraInfo, 0x20) = bits(sead::Vector3f::zero.z);
        field<s32>(cameraInfo, 0x18) = x5;
        field<s32>(cameraInfo, 0x1C) = y;
        field<f32>(cameraInfo, 0x24) = 0.0f;
        field<f32>(cameraInfo, 0x28) = 0.0f;
        field<f32>(cameraInfo, 0x2C) = 1.0f;
        field<f32>(cameraInfo, 0x30) = 45.0f;
    }
    mLayoutCameraInfo = (al::LayoutCameraInfo*)cameraInfo;
}

void al::Scene::initLayoutKit()
{
    void* kitMemory = operator new(0x18);
    void* layoutKit = kitMemory;
    if (layoutKit) {
        kitMemory = layoutKit;
        new (kitMemory) al::LayoutKit(rp::getFontHolder());
    }
    mLayoutKit = (al::LayoutKit*)kitMemory;
    field<s32>(kitMemory, 0x14) = (s32)al::getLayoutSystem();
}

void al::Scene::initLiveActorKit()
{
    al::LiveActorKit* newKit = new al::LiveActorKit(0x600);
    mLiveActorKit = newKit;
    al::initLiveActorKit(newKit);
    al::LiveActorKit* liveActorKit = mLiveActorKit;
    liveActorKit->mEffectDataTable = al::getEffectDataTable();
    al::LiveActorKit* liveActorKit2 = mLiveActorKit;
    liveActorKit2->mLayoutSystem = al::getLayoutSystem();
    mLiveActorKit->init();
    al::ModelRenderer* modelRenderer = mLiveActorKit->mModelRenderer;
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    f32 commandListCaches = flt((s32)systemKit->mCommandListCaches[0]);
    al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
    f32 commandListCaches2 = flt((s32)systemKit2->mCommandListCaches[1]);
    (f32&)modelRenderer->mCommandListCaches[0] = commandListCaches;
    (f32&)modelRenderer->mCommandListCaches[1] = commandListCaches2;
}

void al::Scene::initActorFactory()
{
    void* actorFactory = operator new(8);
    if (actorFactory) new (actorFactory) al::ActorFactory();
    mActorFactory = (al::ActorFactory*)actorFactory;
}

void al::initRandomSeed(u32 seed)
{
    initRandom(sGlobalRandom, seed);
}

void al::Scene::setCurrentScene()
{
    al::getApplication()->mCurrentScene = this;
}

void al::Scene::drawTopScreenLayout(bool isLeftEye)
{
    al::LayoutStereoCamera* layoutStereoCamera = rp::getUpperLayoutCamera(mLayoutKit);
    rp::setLayoutProjection(mLayoutKit, isLeftEye, 1);
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\101\203\103\203\122\203\223\201\151\217\343\211\346\226\312\201\152" /* ２Ｄアイコン（上画面） */);
    if (!isLeftEye) {
        mLiveActorKit->mEffectSystem->drawGroup(layoutStereoCamera->mProjectionRight, layoutStereoCamera->mViewRight, 2);
    } else {
        mLiveActorKit->mEffectSystem->drawGroup(layoutStereoCamera->mProjectionLeft, layoutStereoCamera->mViewLeft, 2);
    }
    rp::setLayoutProjection(mLayoutKit, isLeftEye, 0);
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\170\201\133\203\130\201\151\217\343\211\346\226\312\201\152" /* ２Ｄベース（上画面） */);
    al::drawKit(mLiveActorKit, (const char*)data_003B786C);
    if (!isLeftEye) {
        mLiveActorKit->mEffectSystem->drawGroup(layoutStereoCamera->mProjectionRight, layoutStereoCamera->mViewRight, 3);
        return;
    }
    mLiveActorKit->mEffectSystem->drawGroup(layoutStereoCamera->mProjectionLeft, layoutStereoCamera->mViewLeft, 3);
}

al::LayoutStereoCamera* rp::getUpperLayoutCamera(al::LayoutKit* kit)
{
    return kit->mLayoutSystem->mUpperCamera;
}

void al::Scene::drawEffect(sead::Camera* camera, sead::Projection* projection)
{
    sead::Matrix44f* deviceProjectionMatrix = projection->getDeviceProjectionMatrix();
    mLiveActorKit->mEffectSystem->drawGroup(*deviceProjectionMatrix, camera->mMatrix, 0);
    sead::Matrix44f* deviceProjectionMatrix7 = projection->getDeviceProjectionMatrix();
    mLiveActorKit->mEffectSystem->drawGroup(*deviceProjectionMatrix7, camera->mMatrix, 1);
}

void al::EffectSystem::drawGroup(const sead::Matrix44f& projection, const sead::Matrix34f& view, s32 groupIndex)
{
    mDrawers[groupIndex]->draw(projection, view);
}

sead::Matrix44f* sead::Projection::getDeviceProjectionMatrix()
{
    if (mIsDirty) {
        updateMatrix(&mMatrix);
        mIsDirty = false;
        mIsDeviceDirty = true;
    }
    if (mIsDeviceDirty) {
        updateDeviceMatrix(&mDeviceMatrix, mMatrix, mDevicePosture);
        mIsDeviceDirty = false;
    }
    return &mDeviceMatrix;
}

sead::Viewport* al::getUpperViewport()
{
    return &al::getApplication()->mUpperViewport;
}

void al::Scene::drawModel(sead::Camera* camera, sead::Projection* projection, bool isLeftEye)
{
    sGraphics->lockDrawContext();
    if (isLeftEye) {
        mLiveActorKit->mModelRenderer->startRecord(camera, projection);
        mLiveActorKit->mModelRenderer->beginRecordCache();
        drawCachedModel();
        mLiveActorKit->mModelRenderer->endRecordCache();
    }
    mLiveActorKit->mModelRenderer->drawCache(camera, projection);
    nngxUpdateState(0x3FFF);
    sead::GraphicsCtr* sGraphics2 = sGraphics;
    sGraphics2->setCullingModeImpl_(1);
    sead::GraphicsCtr* sGraphics3 = sGraphics;
    sGraphics3->setDepthTestEnableImpl_(true);
    sGraphics3->setDepthWriteEnableImpl_(true);
    sead::GraphicsCtr* sGraphics4 = sGraphics;
    sGraphics4->setBlendEnableImpl_(true);
    sead::GraphicsCtr* sGraphics5 = sGraphics;
    sGraphics5->setBlendFactorImpl_(6, 7, 6, 7);
    sead::GraphicsCtr* sGraphics6 = sGraphics;
    sGraphics6->setBlendEquationImpl_(0, 0);
    sead::GraphicsCtr* sGraphics7 = sGraphics;
    sGraphics7->setStencilTestEnableImpl_(false);
    drawEffect(camera, projection);
    sGraphics->unlockDrawContext();
}

s32 rp::getCurrentPlayerLeftNum()
{
    return rp::getPlayerLeftNum();
}

bool rp::tryKill(al::LayoutActor* actor)
{
    if (!actor->mIsAlive) return false;
    actor->kill();
    return true;
}

al::LiveActorKit* al::getLiveActorKit()
{
    Application* application = al::getApplication();
    return application->mLiveActorKit;
}

void nw::eft::initRandomTables(sead::Heap* heap)
{
    sead::Random random;
    initRandom(&random, 0xBC614F);
    void* p = allocFromHeap(0x1800, heap, 4);
    if (p) constructArray(p, (void*)&constructVector3f, 0xC, 0x200);
    sEmitterRandomVectors = (sead::Vector3f*)p;
    void* p3 = allocFromHeap(0x1800, heap, 4);
    if (p3) constructArray(p3, (void*)&constructVector3f, 0xC, 0x200);
    sEmitterRandomDirections = (sead::Vector3f*)p3;
    for (s32 i = 0; i < 0x200; i++) {
        s32 v7 = i * 3;
        field<f32>(sEmitterRandomVectors, v7 * 4) = random.getF32() * 2.0f - 1.0f;
        field<f32>(sEmitterRandomVectors, v7 * 4 + 0x4) = random.getF32() * 2.0f - 1.0f;
        field<f32>(sEmitterRandomVectors, v7 * 4 + 0x8) = random.getF32() * 2.0f - 1.0f;
        field<f32>(sEmitterRandomDirections, v7 * 4) = random.getF32() * 2.0f - 1.0f;
        field<f32>(sEmitterRandomDirections, v7 * 4 + 0x4) = random.getF32() * 2.0f - 1.0f;
        f32 x17 = random.getF32();
        sead::Vector3f* vector3f = (sead::Vector3f*)((u8*)sEmitterRandomDirections + v7 * 4);
        vector3f->z = x17 * 2.0f - 1.0f;
        vector3f->normalize();
    }
}

void al::EffectSystem::finalize()
{
    mSystem->reset();
}

nw::eft::System::System(nw::eft::Config* config)
{
    sead::Heap* heap2;
    s32 v30;
    sead::Heap* heap = config->mHeap;
    mHeap = heap;
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    s32 v3 = config->unkC + 1;
    mResourceNum = v3;
    void* p2 = operator new[](v3 << 2);
    mResources = (nw::eft::Resource**)p2;
    __aeabi_memclr(p2, mResourceNum << 2);
    s32 v7 = lsl(1, config->unk9);
    mMaxEmitterNum = v7;
    s32 v8 = lsl(1, config->unkA);
    mMaxParticleNum = v8;
    s32 v9 = lsl(1, config->unkB);
    mMaxEmitterSetNum = v9;
    u8 v10 = config->unkD;
    mEmitterSetNumMask = v9 - 1;
    mMaxStripeNum = lsl(1, v10);
    mEmitterNumMask = v7 - 1;
    mParticleNumMask = v8 - 1;
    mStripeNumMask = lsl(1, v10) - 1;
    nw::eft::initRandomTables(mHeap);
    __aeabi_memclr((void*)mEmitterGroups, 0x400);
    __aeabi_memclr((void*)mStripeGroups, 0x400);
    s32 maxEmitterNum = mMaxEmitterNum;
    void* p3 = operator new[](maxEmitterNum * 0xB4);
    if (p3) constructArray(p3, (void*)&construct<nw::eft::EmitterInstance>, 0xB4, maxEmitterNum);
    mEmitters = (nw::eft::EmitterInstance*)p3;
    s32 maxParticleNum = mMaxParticleNum;
    void* p5 = operator new[](maxParticleNum * 0x124 + 8);
    if (p5) {
        field<s32>(p5, 0x0) = 0x124;
        field<s32>(p5, 0x4) = maxParticleNum;
        constructArray((u8*)p5 + 0x8, (void*)&construct<nw::eft::PtclInstance>, 0x124, maxParticleNum);
        p5 = (u8*)p5 + 0x8;
    }
    mParticles = (nw::eft::PtclInstance*)p5;
    s32 maxEmitterSetNum = mMaxEmitterSetNum;
    void* p7 = operator new[](maxEmitterSetNum * 0x1D0 + 8);
    if (p7) {
        field<s32>(p7, 0x0) = 0x1D0;
        field<s32>(p7, 0x4) = maxEmitterSetNum;
        constructArray((u8*)p7 + 0x8, (void*)&construct<nw::eft::EmitterSet>, 0x1D0, maxEmitterSetNum);
        p7 = (u8*)p7 + 0x8;
    }
    mEmitterSets = (nw::eft::EmitterSet*)p7;
    s32 maxStripeNum = mMaxStripeNum;
    void* p9 = operator new[]((maxStripeNum * 0x4D1 << 3) + 8);
    if (p9) {
        field<s32>(p9, 0x0) = 0x2688;
        field<s32>(p9, 0x4) = maxStripeNum;
        constructArray((u8*)p9 + 0x8, (void*)&construct<nw::eft::PtclStripe>, 0x2688, maxStripeNum);
        p9 = (u8*)p9 + 0x8;
    }
    mStripes = (nw::eft::PtclStripe*)p9;
    void* p11 = newFromHeap(0x6077C, mHeap, 4);
    if (p11) new (p11) nw::eft::Renderer(mHeap, mMaxParticleNum, this, config);
    mRenderer = (nw::eft::Renderer*)p11;
    void* p13 = operator new(4);
    if (p13) {
        nw::eft::Renderer* renderer = mRenderer;
        sEmitterCalcSystem = this;
        sEmitterCalcRenderer = renderer;
        field<s32>(p13, 0x0) = (s32)data_003DA820;
    }
    mEmitterCalcs[0] = p13;
    void* p14 = operator new(4);
    if (p14) {
        nw::eft::Renderer* renderer2 = mRenderer;
        sEmitterCalcSystem = this;
        sEmitterCalcRenderer = renderer2;
        field<s32>(p14, 0x0) = (s32)data_003DA82C;
    }
    mEmitterCalcs[1] = p14;
    void* p15 = operator new(4);
    if (p15) {
        nw::eft::Renderer* renderer3 = mRenderer;
        sEmitterCalcSystem = this;
        sEmitterCalcRenderer = renderer3;
        field<s32>(p15, 0x0) = (s32)data_003DA838;
    }
    mEmitterCalcs[2] = p15;
    s32 maxEmitterSetNum2 = mMaxEmitterSetNum;
    if (maxEmitterSetNum2 <= 0) {
        v30 = 0;
    } else {
        v30 = maxEmitterSetNum2 & 1;
        if (v30 == 1) mEmitterSets->mSystem = this;
    }
    while (mMaxEmitterSetNum > v30) {
        s32 v31 = v30 * 0x1D;
        v30 += 2;
        field<s32>(mEmitterSets, v31 * 16) = (s32)this;
        field<s32>(mEmitterSets, v31 * 16 + 0x1D0) = (s32)this;
    }
    void* p16 = NULL;
    mLastEmitterIndex = (s32)p16;
    mLastParticleIndex = (s32)p16;
    mLastStripeIndex = (s32)p16;
    mRenderedEmitterNum = (s32)p16;
    mRenderedStripeEmitterNum = (s32)p16;
    mRenderedParticleNum = (s32)p16;
    mRenderedStripeParticleNum = (s32)p16;
    mCreateId = (s32)p16;
    s32 maxEmitterNum2 = mMaxEmitterNum;
    mLastEmitterSetIndex = (s32)p16;
    mCreatedEmitterSetNum = (s32)p16;
    field<s32>(this, 0x8B0) = (s32)p16;
    mRenderedStripeNum = (s32)p16;
    mRenderedStripeVertexNum = (s32)p16;
    unk828 = (s32)p16;
    mFreeEmitterNum = maxEmitterNum2;
    if (maxEmitterNum2 > 0) {
        s32 v32 = maxEmitterNum2 & 1;
        s32 v33 = 0;
        if (v32 == 1) {
            v33 = 1;
            mEmitters->mCalc = p16;
        }
        while (mMaxEmitterNum > v32) {
            v32 += 2;
            mEmitters[v33].mCalc = p16;
            s32 v34 = (v33 + 1) * 0xF;
            v33 += 2;
            field<s32>(mEmitters, v34 * 12 + 0xA4) = (s32)p16;
        }
    }
    s32 maxParticleNum2 = mMaxParticleNum;
    if (maxParticleNum2 > 0) {
        s32 v35 = maxParticleNum2 & 1;
        s32 v36 = 0;
        if (v35 == 1) {
            v36 = 1;
            mParticles->mData = (nw::eft::EmitterData*)p16;
        }
        while (mMaxParticleNum > v35) {
            v35 += 2;
            mParticles[v36].mData = (nw::eft::EmitterData*)p16;
            s32 v37 = v36 + (v36 + 1) * 8 + (v36 + 1) * 64 + 1;
            v36 += 2;
            field<s32>(mParticles, v37 * 4 + 0x114) = (s32)p16;
        }
    }
    s32 maxStripeNum2 = mMaxStripeNum;
    if (maxStripeNum2 > 0) {
        s32 i = 0;
        do {
            maxStripeNum2--;
            s32 v38 = i * 0x4D1;
            i++;
            field<s32>(mStripes, v38 * 8 + 0x2614) = (s32)p16;
            field<s32>(mStripes, v38 * 8 + 0x4) = (s32)p16;
            field<s32>(mStripes, v38 * 8 + 0x8) = (s32)p16;
        } while (maxStripeNum2 != 0);
    }
    if (config->mDynamicHeap) {
        mEditor = (nw::eft::Editor*)p16;
        p16 = new nw::eft::Editor(config->mDynamicHeap, this, config->unkC);
    }
    mEditor = (nw::eft::Editor*)p16;
    copyMatrix(&mTransMtx, &sIdentityMatrix34);
    nw::eft::initCosineTable(mHeap);
    sead::Heap* heap3 = heap2;
    if ((u32)(s32)heap3 != (u32)1) sHeapMgr->setCurrentHeap(heap3);
}

void nw::eft::initCosineTable(sead::Heap* heap)
{
    s32 i = 0;
    sEmitterCosineTable = (f32*)allocFromHeap(0x200, heap, 4);
    do {
        f32 x5 = cosF((f32)i * 0.0078125f * 2.0f * 3.14159f);
        f32* p = &sEmitterCosineTable[i];
        i++;
        *p = 0.5f + x5 * 0.5f;
    } while (i < 128);
}

u32* nw::eft::System::endRender(u32* command)
{
    u32* nextCommand;
    s32 i = 0;
    nn::gr::Vertex* vertexStreams = &mRenderer->mVertex;
    s32 empty = i;
    do {
        s32 registerOffset = i * 3;
        if ((s32)vertexStreams->mStreams[i].mAddress == 0) {
            *command = empty;
            nextCommand = &command[1];
            *nextCommand = registerOffset + 0x205 | 0xF0000;
        } else {
            *command = empty;
            command[1] = registerOffset + 0x203 | (s32)0x802F0000;
            command[2] = empty;
            nextCommand = &command[3];
            *nextCommand = empty;
        }
        command = &nextCommand[1];
        if (vertexStreams->mConstants[i].mIsEnabled) {
            *command = i;
            command[1] = (s32)(s32)0x803F0232;
            command[2] = empty;
            command[3] = empty;
            command[4] = empty;
            command[5] = empty;
            command = &command[6];
        }
        i++;
    } while (i < 0xC);
    *command = 1;
    command[1] = 0xF0231;
    return &command[2];
}

nw::eft::Renderer::Renderer(sead::Heap* heap, s32 particleNum, nw::eft::System* system, nw::eft::Config* config)
{
    void* b1140;
    void* b148;
    void* b140;
    nn::gr::BindSymbol bindSymbol;
    sead::Heap* heap2;
    void* p6;
    s32 v52;
    void* p9;
    s32 v74;
    constructArray((void*)mVertex.mStreams, (void*)&constructWord70, 0x70, 0xC);
    constructArray((void*)mVertex.mConstants, (void*)&constructFlag14, 0x14, 0xC);
    mVertex.mEnableCommandNum = 0;
    __aeabi_memclr((void*)mVertex.mEnableCommand, 0x150);
    s32 i = 0;
    do {
        mVertex.mIsEnabled[i] = false;
        mVertex.mStreams[i].reset();
        s32 v8 = i * 5;
        i++;
        s32 v9 = (s32)((u8*)this + v8 * 4 + 0x39AAC);
        field<u8>(v9, 0x6A0) = 0;
        field<f32>(v9, 0x6A4) = 0.0f;
        field<f32>(v9, 0x6A8) = 0.0f;
        field<f32>(v9, 0x6AC) = 0.0f;
        field<f32>(v9, 0x6B0) = 0.0f;
    } while ((u32)i < 0xC);
    mIndexStream.mAddress = 0;
    mIndexStream.mCount = 0;
    mIndexStream.mIsByte = false;
    mProjSymbol.mShaderType = 0;
    mProjSymbol.mSymbolType = 2;
    mProjSymbol.mStart = 0xFF;
    mProjSymbol.mEnd = 0xFF;
    mProjSymbol.mName = NULL;
    mViewSymbol.mShaderType = 0;
    mViewSymbol.mSymbolType = 2;
    mViewSymbol.mStart = 0xFF;
    mViewSymbol.mEnd = 0xFF;
    mViewSymbol.mName = NULL;
    field<u8>(this, 0x4CB48) = 0;
    field<u8>(this, 0x4CB49) = 1;
    field<u8>(this, 0x4CB4A) = 0xFF;
    field<u8>(this, 0x4CB4B) = 0xFF;
    field<s32>(this, 0x4CB4C) = 0;
    field<u8>(this, 0x4CB50) = 0;
    field<u8>(this, 0x4CB51) = 1;
    field<u8>(this, 0x4CB52) = 0xFF;
    field<u8>(this, 0x4CB53) = 0xFF;
    field<s32>(this, 0x4CB54) = 0;
    field<u8>(this, 0x4CB58) = 0;
    field<u8>(this, 0x4CB59) = 1;
    field<u8>(this, 0x4CB5A) = 0xFF;
    field<u8>(this, 0x4CB5B) = 0xFF;
    field<s32>(this, 0x4CB5C) = 0;
    nn::gr::Shader* shader = (nn::gr::Shader*)((u8*)this + (0x4CB58 >> 0x13) + 0x4CB60);
    new (shader) nn::gr::Shader();
    constructArray((u8*)shader + 0x12A64, (void*)&constructWord70, 0x70, 0xC);
    constructArray((u8*)shader + 0x12FA4, (void*)&constructFlag14, 0x14, 0xC);
    field<s32>(shader, 0x12904) = 0;
    __aeabi_memclr((u8*)shader + 0x12908, 0x150);
    s32 j = 0;
    do {
        field<u8>(shader, j + 0x12A58) = 0;
        ((nn::gr::VertexStream*)((u8*)shader + j * 112 + 0x12A64))->reset();
        s32 v18 = j * 5;
        j++;
        s32 v19 = (s32)((u8*)shader + v18 * 4 + 0x12904);
        field<u8>(v19, 0x6A0) = 0;
        field<f32>(v19, 0x6A4) = 0.0f;
        field<f32>(v19, 0x6A8) = 0.0f;
        field<f32>(v19, 0x6AC) = 0.0f;
        field<f32>(v19, 0x6B0) = 0.0f;
    } while ((u32)j < 0xC);
    field<s32>(shader, 0x13094) = 0;
    field<s32>(shader, 0x13098) = 0;
    field<u8>(shader, 0x1309C) = 0;
    field<s32>(shader, -0x1C) = (s32)system;
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    field<s32>(shader, -0x130B8) = (s32)heap;
    sEmitterFogMode = 5;
    ((nn::gr::Shader*)((u8*)shader + -0x12914))->setupBinary((nn::gr::ShaderBinary*)data_003AC800, 0, -1);
    ((nn::gr::Shader*)((u8*)shader + -0x12914))->searchBindSymbol((nn::gr::BindSymbol*)((u8*)shader + -0x2C), "proj");
    ((nn::gr::Shader*)((u8*)shader + -0x12914))->searchBindSymbol((nn::gr::BindSymbol*)((u8*)shader + -0x24), "view");
    shader->setupBinary((nn::gr::ShaderBinary*)data_003ACC00, 0, -1);
    shader->searchBindSymbol((nn::gr::BindSymbol*)((u8*)shader + -0x18), "Position");
    shader->searchBindSymbol((nn::gr::BindSymbol*)((u8*)shader + -0x10), "TexCoord0");
    shader->searchBindSymbol((nn::gr::BindSymbol*)((u8*)shader + -0x8), "Dir");
    field<s32>(shader, 0x128EC) = 0;
    field<s32>(shader, 0x128E8) = 0;
    field<s32>(shader, 0x128F8) = 0;
    field<s32>(shader, 0x128FC) = 0;
    field<s32>(shader, 0x12900) = 0;
    field<s32>(shader, 0x128F4) = 0;
    ((nw::eft::CompactRenderer*)((u8*)shader + -0x4CB60))->init((nw::eft::Renderer*)((u8*)shader + -0x4CB60), (nn::gr::ShaderBinary*)data_003ACE80, 0, 1);
    bindSymbol.mShaderType = 0;
    bindSymbol.mSymbolType = 1;
    bindSymbol.mStart = 0xFF;
    bindSymbol.mEnd = 0xFF;
    bindSymbol.mName = NULL;
    void* p5 = newFromHeap(0x330, heap, 128);
    if (!p5) {
        p6 = NULL;
    } else {
        constructArray(p5, (void*)&constructVector3f, 0xC, 32);
        constructArray((u8*)p5 + 0x180, (void*)&constructVector3f, 0xC, 32);
        p6 = p5;
    }
    s32 k = 0;
    do {
        s32 v40 = k * 9;
        s32 v41 = k * 3;
        s32 v42 = (k << 2) + 2;
        s32 v43 = (s32)((u8*)p6 + v41 * 16);
        field<f32>(v43, 0x0) = -0.5f;
        field<f32>(v43, 0x4) = 0.5f;
        field<f32>(v43, 0x8) = 0.0f;
        s32 v44 = (k << 2) + 1;
        s32 v45 = (k << 2) + 3;
        s32 v46 = k << 2;
        field<f32>(v43, 0xC) = 0.5f;
        k++;
        field<f32>(v43, 0x10) = 0.5f;
        field<f32>(v43, 0x14) = 0.0f;
        field<f32>(v43, 0x18) = -0.5f;
        field<f32>(v43, 0x1C) = -0.5f;
        field<f32>(v43, 0x20) = 0.0f;
        field<f32>(v43, 0x24) = 0.5f;
        field<f32>(v43, 0x28) = -0.5f;
        field<f32>(v43, 0x2C) = 0.0f;
        field<f32>(v43, 0x180) = 0.0f;
        field<f32>(v43, 0x184) = 0.0f;
        field<f32>(v43, 0x188) = (f32)v40;
        field<f32>(v43, 0x18C) = 1.0f;
        field<f32>(v43, 0x190) = 0.0f;
        field<f32>(v43, 0x194) = (f32)v40;
        field<f32>(v43, 0x198) = 0.0f;
        field<f32>(v43, 0x19C) = 1.0f;
        field<f32>(v43, 0x1A0) = (f32)v40;
        field<f32>(v43, 0x1A4) = 1.0f;
        s32 v47 = (s32)((u8*)p6 + v41 * 2);
        field<f32>(v43, 0x1A8) = 1.0f;
        field<f32>(v43, 0x1AC) = (f32)v40;
        field<u8>(v47, 0x300) = v42;
        field<u8>(v47, 0x301) = v44;
        field<u8>(v47, 0x302) = v46;
        field<u8>(v47, 0x303) = v42;
        field<u8>(v47, 0x304) = v45;
        field<u8>(v47, 0x305) = v44;
    } while (k < 8);
    u8 v48 = config->unk8;
    flushDataCache(p6, 0x330);
    if (v48 == 1) {
        nngxGetAllocator(&b148, &b140);
        v52 = 0x20000;
    } else {
        if (v48 != 2) goto L172;
        nngxGetAllocator(&b148, &b1140);
        v52 = 0x30000;
    }
    p9 = (void*)((s32 (*)(s32, s32, s32, s32))b148)(v52, 0x102, 0, 0x330);
    nngxAddVramDmaCommand(p6, p9, 0x330);
    p6 = p9;
L172:;
    field<s32>(shader, 0x13C10) = (s32)p6;
    ((nn::gr::Shader*)((u8*)shader + -0x12914))->searchBindSymbol(&bindSymbol, "Position");
    ((nn::gr::Vertex*)((u8*)shader + -0x130B4))->enableAttribute(bindSymbol, nngxGetPhysicalAddr((void*)field<s32>(shader, 0x13C10)), 0xB);
    ((nn::gr::Shader*)((u8*)shader + -0x12914))->searchBindSymbol(&bindSymbol, "TexCoord0");
    ((nn::gr::Vertex*)((u8*)shader + -0x130B4))->enableAttribute(bindSymbol, nngxGetPhysicalAddr((void*)(field<s32>(shader, 0x13C10) + 0x180)), 0xB);
    field<s32>(shader, -0x12924) = nngxGetPhysicalAddr((void*)(field<s32>(shader, 0x13C10) + 0x300));
    field<s32>(shader, -0x12920) = 0x30;
    field<u8>(shader, -0x1291C) = 1;
    u32* p10 = nn::gr::makeInitialStateCommand((u32*)((u8*)shader + 0x130A0));
    nn::gr::Combiner combiner;
    combiner.setModulateTexture();
    u32* p12 = combiner.makeCommand(p10);
    *p12 = 1;
    p12[1] = 0xF0245;
    u32* p13 = ((nn::gr::Shader*)((u8*)shader + -0x12914))->makeFullCommand(&p12[2]);
    s32 v73 = field<s32>(shader, -0x130B4);
    u32* p14 = p13;
    if (v73 != 0) {
        v74 = v73;
    } else {
        v74 = (s32)((u8*)((nn::gr::Vertex*)((u8*)shader + -0x130B4))->makeEnableCommand((u32*)((u8*)shader + -0x130B0)) + -(s32)shader + 0x130B0) >> 2;
        field<s32>(shader, -0x130B4) = v74;
    }
    memcpy(p14, (u8*)shader + -0x130B0, v74 << 2);
    u32* p16 = &p14[field<s32>(shader, -0x130B4)];
    nn::gr::RenderState renderState;
    renderState.mBlend.mIsEnabled = true;
    renderState.mBlend.mDstFactorRgb = 7;
    renderState.mBlend.mEquationRgb = 0;
    renderState.mBlend.mSrcFactorAlpha = 7;
    renderState.mBlend.mSrcFactorRgb = 6;
    renderState.mBlend.mEquationAlpha = 0;
    renderState.mBlend.mDstFactorAlpha = 1;
    u32* p17 = ((nn::gr::Blend*)&renderState)->makeCommand(p16, false);
    renderState.mDepthTest.mIsEnabled = true;
    renderState.mDepthTest.mIsWriteEnabled = false;
    u32* p18 = renderState.mDepthTest.makeCommand(p17, false);
    renderState.mAlphaTest.mIsEnabled = true;
    renderState.mAlphaTest.mFunction = 6;
    u32* p19 = renderState.mAlphaTest.makeCommand(p18, false);
    renderState.mCullFace.mIsEnabled = false;
    u32* p20 = renderState.mFrameBufferAccess.makeCommand(renderState.mCullFace.makeCommand(p19, false), true);
    *p20 = 0;
    p20[1] = 0xF0081;
    s32 v83 = nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000));
    p20[2] = field<s32>(shader, -0x12924) + (-((u32)v83 >> 3) << 3) | (s32)(field<u8>(shader, -0x1291C) != 0 ? NULL : (void*)(s32)0x80000000);
    p20[3] = 0xF0227;
    p20[4] = 0;
    p20[5] = 0xF0231;
    field<s32>(shader, 0x13A00) = (s32)((u8*)p20 + -(s32)shader - 0x13088) >> 2;
    nn::gr::RenderState renderState2;
    renderState2.mBlend.mIsEnabled = false;
    u32* p21 = renderState2.mFrameBufferAccess.makeCommand(((nn::gr::Blend*)&renderState2)->makeCommand((u32*)((u8*)shader + 0x13A04), true), true);
    *p21 = 0;
    p21[1] = 0x500E0;
    field<s32>(shader, 0x13C04) = (s32)((u8*)p21 + -(s32)shader - 0x139FC) >> 2;
    sead::Heap* heap3 = heap2;
    if ((u32)(s32)heap3 != (u32)1) sHeapMgr->setCurrentHeap(heap3);
}

void insertListNodeFirst(sead::ListImpl* list, sead::ListNode* node)
{
    sead::ListNode* next = list->mStartEnd.mNext;
    list->mStartEnd.mNext = node;
    node->mPrev = &list->mStartEnd;
    node->mNext = next;
    if (next) next->mPrev = node;
}

bool al::Scene::isStop()
{
    return mStopCounter > 0 ? 1 : 0;
}

bool al::Scene::isFirstStepStop()
{
    s32 stopCounter = mStopCounter;
    return stopCounter > 0 && mStopFrame == stopCounter ? 1 : 0;
}

bool al::CameraTicketId::isEqual(const al::CameraTicketId& other)
{
    if ((s32)&other == 0 || other.mPlacementCameraId != mPlacementCameraId || other.mKind != mKind) return false;
    bool isSameName = al::isEqualString(other.mName, mName);
    if (isSameName) isSameName = true;
    return isSameName;
}

al::CameraTicket* al::CameraTicketHolder::getTicket(s32 index)
{
    return mTickets[index];
}

al::SoundListenerPoser* al::SoundListener::getCurrentPoser()
{
    s32 poserIndex = mPoserIndex;
    return mPosers.at(poserIndex);
}

void al::insertionSortAreaLight(al::AreaLight* begin, al::AreaLight* end, void* isLess)
{
    s32 b280[2];
    s32 b278[24];
    s32 b218[24];
    s32 b1b8[24];
    s32 areaLight[74];
    f32 x;
    s32 v16;
    if (begin != end) {
        s32 v = (s32)((u8*)begin + 0x128);
        s32 v2 = v;
        while ((u32)v != (u32)(s32)end) {
            al::AreaLight* areaLight2 = (al::AreaLight*)v;
            field<s32>(b280, 0x0) = field<s32>(v, 0x0);
            field<s32>(b280, 0x4) = areaLight2->mInterpolateStep;
            new (b278) al::LightParam(areaLight2->mPlayerLight);
            new (b218) al::LightParam(areaLight2->mCharaLight);
            new (b1b8) al::LightParam(areaLight2->mObjLight);
            if (((s32 (*)(s32, s32))isLess)((s32)b280, (s32)begin) == 0) {
                ((al::AreaLight*)areaLight)->mName = (const char*)field<s32>(b280, 0x0);
                ((al::AreaLight*)areaLight)->mInterpolateStep = field<s32>(b280, 0x4);
                new (&((al::AreaLight*)areaLight)->mPlayerLight) al::LightParam(*(al::LightParam*)b278);
                new (&((al::AreaLight*)areaLight)->mCharaLight) al::LightParam(*(al::LightParam*)b218);
                new (&((al::AreaLight*)areaLight)->mObjLight) al::LightParam(*(al::LightParam*)b1b8);
                al::insertAreaLight(areaLight2, (*(al::AreaLight*)areaLight), isLess);
            } else {
                s32 v12 = (s32)((u8*)areaLight2 + -(s32)begin);
                s32 i = 1;
                s32 v13 = (s32)((join(0, (s32)((u8*)areaLight2 + -(s32)begin)) + (s64)(s32)(s32)0xDD67C8A7 * v12) >> 32);
                s32 v14 = (s32)((u8*)areaLight2 + 0x128);
                if ((v13 >> 8) - (v13 >> 0x1F) + 1 > 1) {
                    do {
                        s32 v15 = field<s32>(areaLight2, -0x128);
                        areaLight2 = (al::AreaLight*)((u8*)areaLight2 + -0x128);
                        v14 -= 0x128;
                        field<s32>(v14, 0x0) = v15;
                        v16 = (s32)((join(0, v12) + (s64)(s32)(s32)0xDD67C8A7 * v12) >> 32);
                        field<s32>(v14, 0x4) = areaLight2->mInterpolateStep;
                        f32 colors = areaLight2->mPlayerLight.mColors[1];
                        f32 colors2 = areaLight2->mPlayerLight.mColors[2];
                        f32 colors3 = areaLight2->mPlayerLight.mColors[3];
                        field<f32>(v14, 0x8) = areaLight2->mPlayerLight.mColors[0];
                        field<f32>(v14, 0xC) = colors;
                        field<f32>(v14, 0x10) = colors2;
                        field<f32>(v14, 0x14) = colors3;
                        f32 colors4 = areaLight2->mPlayerLight.mColors[7];
                        f32 colors5 = areaLight2->mPlayerLight.mColors[5];
                        f32 colors6 = areaLight2->mPlayerLight.mColors[6];
                        field<f32>(v14, 0x18) = areaLight2->mPlayerLight.mColors[4];
                        field<f32>(v14, 0x1C) = colors5;
                        field<f32>(v14, 0x20) = colors6;
                        field<f32>(v14, 0x24) = colors4;
                        i++;
                        f32 colors7 = areaLight2->mPlayerLight.mColors[11];
                        f32 colors8 = areaLight2->mPlayerLight.mColors[9];
                        f32 colors9 = areaLight2->mPlayerLight.mColors[10];
                        field<f32>(v14, 0x28) = areaLight2->mPlayerLight.mColors[8];
                        field<f32>(v14, 0x2C) = colors8;
                        field<f32>(v14, 0x30) = colors9;
                        field<f32>(v14, 0x34) = colors7;
                        f32 colors10 = areaLight2->mPlayerLight.mColors[15];
                        f32 colors11 = areaLight2->mPlayerLight.mColors[13];
                        f32 colors12 = areaLight2->mPlayerLight.mColors[14];
                        field<f32>(v14, 0x38) = areaLight2->mPlayerLight.mColors[12];
                        field<f32>(v14, 0x3C) = colors11;
                        field<f32>(v14, 0x40) = colors12;
                        field<f32>(v14, 0x44) = colors10;
                        f32 colors13 = areaLight2->mPlayerLight.mColors[19];
                        f32 colors14 = areaLight2->mPlayerLight.mColors[17];
                        f32 colors15 = areaLight2->mPlayerLight.mColors[18];
                        field<f32>(v14, 0x48) = areaLight2->mPlayerLight.mColors[16];
                        field<f32>(v14, 0x4C) = colors14;
                        field<f32>(v14, 0x50) = colors15;
                        field<f32>(v14, 0x54) = colors13;
                        field<s32>(v14, 0x58) = bits(areaLight2->mPlayerLight.mDirection.x);
                        field<s32>(v14, 0x5C) = bits(areaLight2->mPlayerLight.mDirection.y);
                        field<s32>(v14, 0x60) = bits(areaLight2->mPlayerLight.mDirection.z);
                        field<u8>(v14, 0x64) = (u8&)areaLight2->mPlayerLight.mIsCameraFollow;
                        copy<4>((void*)(v14 + 0x68), &areaLight2->mCharaLight);
                        copy<4>((void*)(v14 + 0x78), &areaLight2->mCharaLight.mColors[4]);
                        s32 colors17 = bits(areaLight2->mCharaLight.mColors[9]);
                        s32 colors18 = bits(areaLight2->mCharaLight.mColors[10]);
                        s32 colors16 = bits(areaLight2->mCharaLight.mColors[11]);
                        field<s32>(v14, 0x88) = bits(areaLight2->mCharaLight.mColors[8]);
                        field<s32>(v14, 0x94) = colors16;
                        field<s32>(v14, 0x8C) = colors17;
                        field<s32>(v14, 0x90) = colors18;
                        f32 colors19 = areaLight2->mCharaLight.mColors[13];
                        f32 colors20 = areaLight2->mCharaLight.mColors[14];
                        f32 colors21 = areaLight2->mCharaLight.mColors[15];
                        field<f32>(v14, 0x98) = areaLight2->mCharaLight.mColors[12];
                        field<f32>(v14, 0x9C) = colors19;
                        field<f32>(v14, 0xA0) = colors20;
                        field<f32>(v14, 0xA4) = colors21;
                        f32 colors22 = areaLight2->mCharaLight.mColors[17];
                        f32 colors23 = areaLight2->mCharaLight.mColors[18];
                        f32 colors24 = areaLight2->mCharaLight.mColors[19];
                        field<f32>(v14, 0xA8) = areaLight2->mCharaLight.mColors[16];
                        field<f32>(v14, 0xAC) = colors22;
                        field<f32>(v14, 0xB0) = colors23;
                        field<f32>(v14, 0xB4) = colors24;
                        field<s32>(v14, 0xB8) = bits(areaLight2->mCharaLight.mDirection.x);
                        field<s32>(v14, 0xBC) = bits(areaLight2->mCharaLight.mDirection.y);
                        field<s32>(v14, 0xC0) = bits(areaLight2->mCharaLight.mDirection.z);
                        field<u8>(v14, 0xC4) = (u8&)areaLight2->mCharaLight.mIsCameraFollow;
                        copy<4>((void*)(v14 + 0xC8), &areaLight2->mObjLight);
                        s32 colors26 = bits(areaLight2->mObjLight.mColors[5]);
                        s32 colors27 = bits(areaLight2->mObjLight.mColors[6]);
                        s32 colors25 = bits(areaLight2->mObjLight.mColors[7]);
                        field<s32>(v14, 0xD8) = bits(areaLight2->mObjLight.mColors[4]);
                        field<s32>(v14, 0xDC) = colors26;
                        field<s32>(v14, 0xE0) = colors27;
                        field<s32>(v14, 0xE4) = colors25;
                        s32 colors29 = bits(areaLight2->mObjLight.mColors[9]);
                        s32 colors30 = bits(areaLight2->mObjLight.mColors[10]);
                        s32 colors28 = bits(areaLight2->mObjLight.mColors[11]);
                        field<s32>(v14, 0xE8) = bits(areaLight2->mObjLight.mColors[8]);
                        field<s32>(v14, 0xEC) = colors29;
                        field<s32>(v14, 0xF0) = colors30;
                        field<s32>(v14, 0xF4) = colors28;
                        s32 colors32 = bits(areaLight2->mObjLight.mColors[13]);
                        s32 colors33 = bits(areaLight2->mObjLight.mColors[14]);
                        s32 colors31 = bits(areaLight2->mObjLight.mColors[15]);
                        field<s32>(v14, 0xF8) = bits(areaLight2->mObjLight.mColors[12]);
                        field<s32>(v14, 0xFC) = colors32;
                        field<s32>(v14, 0x100) = colors33;
                        field<s32>(v14, 0x104) = colors31;
                        s32 colors35 = bits(areaLight2->mObjLight.mColors[17]);
                        s32 colors36 = bits(areaLight2->mObjLight.mColors[18]);
                        s32 colors34 = bits(areaLight2->mObjLight.mColors[19]);
                        field<s32>(v14, 0x108) = bits(areaLight2->mObjLight.mColors[16]);
                        field<s32>(v14, 0x10C) = colors35;
                        field<s32>(v14, 0x110) = colors36;
                        field<s32>(v14, 0x114) = colors34;
                        field<s32>(v14, 0x118) = bits(areaLight2->mObjLight.mDirection.x);
                        field<s32>(v14, 0x11C) = bits(areaLight2->mObjLight.mDirection.y);
                        field<s32>(v14, 0x120) = bits(areaLight2->mObjLight.mDirection.z);
                        field<u8>(v14, 0x124) = (u8&)areaLight2->mObjLight.mIsCameraFollow;
                    } while ((v16 >> 8) - (v16 >> 0x1F) + 1 > i);
                }
                begin->mName = (const char*)field<s32>(b280, 0x0);
                begin->mInterpolateStep = field<s32>(b280, 0x4);
                copy<4>(&begin->mPlayerLight, b278);
                copy<4>(&begin->mPlayerLight.mColors[4], (void*)((s32)b278 + 16));
                copy<4>(&begin->mPlayerLight.mColors[8], (void*)((s32)b278 + 32));
                copy<4>(&begin->mPlayerLight.mColors[12], (void*)((s32)b278 + 0x30));
                copy<4>(&begin->mPlayerLight.mColors[16], (void*)((s32)b278 + 64));
                begin->mPlayerLight.mDirection.x = field<f32>(b278, 0x50);
                begin->mPlayerLight.mDirection.y = field<f32>(b278, 0x54);
                begin->mPlayerLight.mDirection.z = field<f32>(b278, 0x58);
                (u8&)begin->mPlayerLight.mIsCameraFollow = field<u8>(b278, 0x5C);
                copy<4>(&begin->mCharaLight, b218);
                copy<4>(&begin->mCharaLight.mColors[4], (void*)((s32)b218 + 16));
                copy<4>(&begin->mCharaLight.mColors[8], (void*)((s32)b218 + 32));
                copy<4>(&begin->mCharaLight.mColors[12], (void*)((s32)b218 + 0x30));
                copy<4>(&begin->mCharaLight.mColors[16], (void*)((s32)b218 + 64));
                begin->mCharaLight.mDirection.x = field<f32>(b218, 0x50);
                begin->mCharaLight.mDirection.y = field<f32>(b218, 0x54);
                begin->mCharaLight.mDirection.z = field<f32>(b218, 0x58);
                (u8&)begin->mCharaLight.mIsCameraFollow = field<u8>(b218, 0x5C);
                copy<4>(&begin->mObjLight, b1b8);
                copy<4>(&begin->mObjLight.mColors[4], (void*)((s32)b1b8 + 16));
                copy<4>(&begin->mObjLight.mColors[8], (void*)((s32)b1b8 + 32));
                copy<4>(&begin->mObjLight.mColors[12], (void*)((s32)b1b8 + 0x30));
                copy<4>(&begin->mObjLight.mColors[16], (void*)((s32)b1b8 + 64));
                begin->mObjLight.mDirection.x = field<f32>(b1b8, 0x50);
                begin->mObjLight.mDirection.y = field<f32>(b1b8, 0x54);
                begin->mObjLight.mDirection.z = field<f32>(b1b8, 0x58);
                (u8&)begin->mObjLight.mIsCameraFollow = field<u8>(b1b8, 0x5C);
            }
            v = v2 + 0x128;
            v2 = v;
        }
    }
}

void al::insertionSortMapLight(al::MapLight* begin, al::MapLight* end, void* isLess)
{
    bool (*less)(const al::MapLight&, const al::MapLight&) = (bool (*)(const al::MapLight&, const al::MapLight&))isLess;
    if (begin == end) return;
    for (al::MapLight* next = begin + 1; next != end; next++) {
        al::MapLight value = *next;
        if (less(value, *begin)) {
            // It is the smallest so far: all others go one up.
            al::MapLight* to = next + 1;
            al::MapLight* from = next;
            for (s32 i = next - begin; i > 0; i--) {
                --to;
                --from;
                copyLight(to, *from);
            }
            copyLight(begin, value);
        } else {
            al::MapLight inserted = value;
            al::MapLight* hole = next;
            for (al::MapLight* previous = next - 1; less(inserted, *previous); previous--) {
                copyLight(hole, *previous);
                hole = previous;
            }
            copyLight(hole, inserted);
        }
    }
}

// A copy of std::sort (quicksort that ends in a heap sort).
typedef bool (*IsLessHitInfo)(const al::SphereMoveHitInfo&, const al::SphereMoveHitInfo&);

static inline s32 countHitInfo(const al::SphereMoveHitInfo* begin, const al::SphereMoveHitInfo* end)
{
    return ((const u8*)end - (const u8*)begin) / (s32)sizeof(al::SphereMoveHitInfo);
}

static inline const al::SphereMoveHitInfo& medianHitInfo(const al::SphereMoveHitInfo& a, const al::SphereMoveHitInfo& b, const al::SphereMoveHitInfo& c, IsLessHitInfo isLess)
{
    if (isLess(a, b)) {
        if (isLess(b, c)) return b;
        return isLess(a, c) ? c : a;
    }
    if (isLess(a, c)) return a;
    return isLess(b, c) ? c : b;
}

// Puts what is less than the pivot in front; returns where the others begin.
static inline al::SphereMoveHitInfo* partitionHitInfo(al::SphereMoveHitInfo* begin, al::SphereMoveHitInfo* end, al::SphereMoveHitInfo pivot, IsLessHitInfo isLess)
{
    for (;;) {
        while (isLess(*begin, pivot)) begin++;
        do {
            end--;
        } while (isLess(pivot, *end));
        if (begin >= end) return begin;
        al::SphereMoveHitInfo swapped = *begin;
        *begin = *end;
        *end = swapped;
        begin++;
    }
}

static inline void heapSortHitInfo(al::SphereMoveHitInfo* begin, al::SphereMoveHitInfo* end, void* isLess)
{
    s32 num = countHitInfo(begin, end);
    for (s32 i = num / 2 - 1; i >= 0; i--) al::adjustSphereMoveHitInfoHeap(begin, i, num, begin[i], isLess);
    while (countHitInfo(begin, end) > 1) {
        end--;
        al::SphereMoveHitInfo last = *end;
        *end = *begin;
        al::adjustSphereMoveHitInfoHeap(begin, 0, countHitInfo(begin, end), last, isLess);
    }
}

void al::sortSphereMoveHitInfo(al::SphereMoveHitInfo* begin, al::SphereMoveHitInfo* end, s32 depthLimit, void* isLess)
{
    // Up to 16 are left to the insertion sort that follows.
    while (countHitInfo(begin, end) > 16) {
        if (depthLimit == 0) {
            heapSortHitInfo(begin, end, isLess);
            return;
        }
        const al::SphereMoveHitInfo& pivot = medianHitInfo(begin[0], begin[countHitInfo(begin, end) / 2], end[-1], (IsLessHitInfo)isLess);
        al::SphereMoveHitInfo* middle = partitionHitInfo(begin, end, pivot, (IsLessHitInfo)isLess);
        al::sortSphereMoveHitInfo(middle, end, depthLimit, isLess);
        end = middle;
        depthLimit /= 2;
    }
}

// A copy of std::sort (quicksort that ends in a heap sort) for the lights of the areas.
typedef bool (*IsLessAreaLight)(const al::AreaLight&, const al::AreaLight&);

static inline s32 countAreaLight(const al::AreaLight* begin, const al::AreaLight* end)
{
    return ((const u8*)end - (const u8*)begin) / (s32)sizeof(al::AreaLight);
}

static inline const al::AreaLight& medianAreaLight(const al::AreaLight& a, const al::AreaLight& b, const al::AreaLight& c, IsLessAreaLight isLess)
{
    if (isLess(a, b)) {
        if (isLess(b, c)) return b;
        return isLess(a, c) ? c : a;
    }
    if (isLess(a, c)) return a;
    return isLess(b, c) ? c : b;
}

// Puts what is less than the pivot in front; returns where the others begin.
static inline al::AreaLight* partitionAreaLight(al::AreaLight* begin, al::AreaLight* end, al::AreaLight pivot, IsLessAreaLight isLess)
{
    for (;;) {
        while (isLess(*begin, pivot)) begin++;
        do {
            end--;
        } while (isLess(pivot, *end));
        if (begin >= end) return begin;
        al::AreaLight swapped = *begin;
        copyLight(begin, *end);
        copyLight(end, swapped);
        begin++;
    }
}

static inline void heapSortAreaLight(al::AreaLight* begin, al::AreaLight* end, void* isLess)
{
    s32 num = countAreaLight(begin, end);
    for (s32 i = num / 2 - 1; i >= 0; i--) al::adjustAreaLightHeap(begin, i, num, begin[i], isLess);
    while (countAreaLight(begin, end) > 1) {
        end--;
        al::AreaLight last = *end;
        copyLight(end, *begin);
        al::adjustAreaLightHeap(begin, 0, countAreaLight(begin, end), last, isLess);
    }
}

void al::sortAreaLight(al::AreaLight* begin, al::AreaLight* end, s32 depthLimit, void* isLess)
{
    // Up to 16 are left to the insertion sort that follows.
    while (countAreaLight(begin, end) > 16) {
        if (depthLimit == 0) {
            heapSortAreaLight(begin, end, isLess);
            return;
        }
        const al::AreaLight& pivot = medianAreaLight(begin[0], begin[countAreaLight(begin, end) / 2], end[-1], (IsLessAreaLight)isLess);
        al::AreaLight* middle = partitionAreaLight(begin, end, pivot, (IsLessAreaLight)isLess);
        al::sortAreaLight(middle, end, depthLimit, isLess);
        end = middle;
        depthLimit /= 2;
    }
}

// A copy of std::sort (quicksort that ends in a heap sort) for the lights of the terrain.
void al::sortMapLight(al::MapLight* begin, al::MapLight* end, s32 depthLimit, void* isLess)
{
    s32 b1c4[104];
    al::MapLight* mapLight = end;
    s32 v = depthLimit;
    if ((s32)((u8*)end + -(s32)begin) > 0x6A3) {
        while (v != 0) {
            al::MapLight* mapLight5 = begin;
            al::MapLight* mapLight6 = mapLight;
            s32 v21 = (s32)(((s64)0x51EB851F * (s32)((u8*)mapLight + -(s32)begin)) >> 32);
            s32 v22 = (v21 >> 6) - (v21 >> 0x1F);
            al::MapLight* mapLight7 = &begin[v22];
            s32 v24 = (s32)((u8*)mapLight + -0x64);
            if (((s32 (*)(s32, s32))isLess)((s32)mapLight5, (s32)mapLight7) == 0) {
                if (((s32 (*)(s32, s32))isLess)((s32)begin, v24) != 0) goto LC9;
                if (((s32 (*)(s32, s32))isLess)((s32)mapLight7, (s32)((u8*)mapLight + -0x64)) == 0) goto LD1;
            } else {
                if (((s32 (*)(s32, s32))isLess)((s32)mapLight7, v24) != 0) goto LD1;
                if (((s32 (*)(s32, s32))isLess)((s32)begin, (s32)((u8*)mapLight + -0x64)) == 0) goto LC9;
            }
            mapLight7 = (al::MapLight*)((u8*)mapLight + -0x64);
            goto LD1;
        LC9:;
            mapLight7 = begin;
        LD1:;
            field<s32>(b1c4, 0xD4) = (s32)mapLight7->mName;
            new ((void*)((s32)b1c4 + 0xD8)) al::LightParam(mapLight7->mLight);
            for (;;) {
                if (((s32 (*)(s32, s32))isLess)((s32)mapLight5, (s32)b1c4 + 0xD4) != 0) {
                    do {
                        mapLight5 = (al::MapLight*)((u8*)mapLight5 + 0x64);
                    } while (((s32 (*)(s32, s32))isLess)((s32)mapLight5, (s32)b1c4 + 0xD4) != 0);
                }
                do {
                    mapLight6 = (al::MapLight*)((u8*)mapLight6 + -0x64);
                } while (((s32 (*)(s32, s32))isLess)((s32)b1c4 + 0xD4, (s32)mapLight6) != 0);
                if (mapLight5 >= mapLight6) break;
                const char* p = mapLight5->mName;
                new (b1c4) al::LightParam(mapLight5->mLight);
                mapLight5->mName = mapLight6->mName;
                al::LightParam* lightParam = &mapLight5->mLight;
                copy<4>(lightParam, &mapLight6->mLight);
                copy<4>(&mapLight5->mLight.mColors[4], &mapLight6->mLight.mColors[4]);
                copy<4>(&mapLight5->mLight.mColors[8], &mapLight6->mLight.mColors[8]);
                f32* p2 = &mapLight5->mLight.mColors[12];
                mapLight5 = (al::MapLight*)((u8*)mapLight5 + 0x64);
                copy<4>(p2, &mapLight6->mLight.mColors[12]);
                f32 colors4 = mapLight6->mLight.mColors[17];
                f32 colors5 = mapLight6->mLight.mColors[18];
                f32 colors6 = mapLight6->mLight.mColors[19];
                lightParam->mColors[16] = mapLight6->mLight.mColors[16];
                lightParam->mColors[17] = colors4;
                lightParam->mColors[18] = colors5;
                lightParam->mColors[19] = colors6;
                lightParam->mDirection = mapLight6->mLight.mDirection;
                lightParam->mIsCameraFollow = mapLight6->mLight.mIsCameraFollow;
                mapLight6->mName = p;
                copy<4>(&mapLight6->mLight, b1c4);
                copy<4>(&mapLight6->mLight.mColors[4], (void*)((s32)b1c4 + 16));
                copy<4>(&mapLight6->mLight.mColors[8], (void*)((s32)b1c4 + 32));
                copy<4>(&mapLight6->mLight.mColors[12], (void*)((s32)b1c4 + 0x30));
                copy<4>(&mapLight6->mLight.mColors[16], (void*)((s32)b1c4 + 64));
                mapLight6->mLight.mDirection.x = field<f32>(b1c4, 0x50);
                mapLight6->mLight.mDirection.y = field<f32>(b1c4, 0x54);
                mapLight6->mLight.mDirection.z = field<f32>(b1c4, 0x58);
                mapLight6->mLight.mIsCameraFollow = field<u8>(b1c4, 0x5C);
            }
            al::sortMapLight(mapLight5, mapLight, v, isLess);
            v = (s32)(v + ((u32)v >> 0x1F)) >> 1;
            mapLight = mapLight5;
            if ((s32)((u8*)mapLight5 + -(s32)begin) <= 0x6A3) return;
        }
        s32 v2 = (s32)((u8*)mapLight + -(s32)begin);
        if (v2 >= 0xC8) {
            s32 v3 = (s32)(((s64)0x51EB851F * v2) >> 32);
            s32 v4 = (v3 >> 5) - (v3 >> 0x1F);
            s32 v5 = (s32)((s32)(v4 + ((u32)(v4 - 2) >> 0x1F)) - 2) >> 1;
            for (;;) {
                s32 v6 = v5 * 0x19;
                field<s32>(b1c4, 0x1C) = field<s32>(begin, v6 * 4);
                new ((void*)((s32)b1c4 + 32)) al::LightParam(*(al::LightParam*)&begin->mLight.mColors[v6]);
                al::adjustMapLightHeap(begin, v5, v4, *(al::MapLight*)((s32)b1c4 + 0x1C), NULL);
                if (v5 == 0) break;
                v5--;
            }
        }
        al::MapLight* mapLight2 = mapLight;
        al::MapLight* mapLight3 = mapLight2;
        if (mapLight < mapLight2) {
            s32 v10 = (s32)(((s64)0x51EB851F * v2) >> 32);
            do {
                if (((s32 (*)(s32, s32))isLess)((s32)mapLight2, (s32)begin) != 0) {
                    field<s32>(b1c4, 0x70) = (s32)mapLight2->mName;
                    new ((void*)((s32)b1c4 + 0x74)) al::LightParam(mapLight2->mLight);
                    mapLight2->mName = begin->mName;
                    copy<4>(&mapLight2->mLight, &begin->mLight);
                    copy<4>(&mapLight2->mLight.mColors[4], &begin->mLight.mColors[4]);
                    copy<4>(&mapLight2->mLight.mColors[8], &begin->mLight.mColors[8]);
                    copy<4>(&mapLight2->mLight.mColors[12], &begin->mLight.mColors[12]);
                    f32 colors = begin->mLight.mColors[17];
                    f32 colors2 = begin->mLight.mColors[18];
                    f32 colors3 = begin->mLight.mColors[19];
                    mapLight2->mLight.mColors[16] = begin->mLight.mColors[16];
                    mapLight2->mLight.mColors[17] = colors;
                    mapLight2->mLight.mColors[18] = colors2;
                    mapLight2->mLight.mColors[19] = colors3;
                    mapLight2->mLight.mDirection = begin->mLight.mDirection;
                    mapLight2->mLight.mIsCameraFollow = begin->mLight.mIsCameraFollow;
                    field<s32>(b1c4, 0xC) = field<s32>(b1c4, 0x70);
                    new ((void*)((s32)b1c4 + 16)) al::LightParam(*(al::LightParam*)((s32)b1c4 + 0x74));
                    al::adjustMapLightHeap(begin, 0, (v10 >> 5) - (v10 >> 0x1F), *(al::MapLight*)((s32)b1c4 + 0xC), NULL);
                }
                mapLight2 = (al::MapLight*)((u8*)mapLight2 + 0x64);
                mapLight3 = mapLight;
            } while (mapLight2 < mapLight);
        }
        al::MapLight* mapLight4 = mapLight3;
        if (v2 > 0xC7) {
            do {
                if (begin != mapLight4) {
                    field<s32>(b1c4, 0x4) = field<s32>(mapLight4, -0x64);
                    new ((void*)((s32)b1c4 + 8)) al::LightParam(*(al::LightParam*)((u8*)mapLight4 + -0x60));
                    field<s32>(mapLight4, -0x64) = (s32)begin->mName;
                    copy<4>((u8*)mapLight4 + -0x60, &begin->mLight);
                    copy<4>((u8*)mapLight4 + -0x50, &begin->mLight.mColors[4]);
                    copy<4>((u8*)mapLight4 + -0x40, &begin->mLight.mColors[8]);
                    copy<4>((u8*)mapLight4 + -0x30, &begin->mLight.mColors[12]);
                    copy<4>((u8*)mapLight4 + -0x20, &begin->mLight.mColors[16]);
                    field<s32>(mapLight4, -0x10) = bits(begin->mLight.mDirection.x);
                    field<s32>(mapLight4, -0xC) = bits(begin->mLight.mDirection.y);
                    field<s32>(mapLight4, -0x8) = bits(begin->mLight.mDirection.z);
                    field<u8>(mapLight4, -0x4) = begin->mLight.mIsCameraFollow;
                    field<s32>(b1c4, 0x138) = field<s32>(b1c4, 0x4);
                    new ((void*)((s32)b1c4 + 0x13C)) al::LightParam(*(al::LightParam*)((s32)b1c4 + 8));
                    s32 v18 = (s32)(((s64)0x51EB851F * (s32)((u8*)mapLight4 + -(s32)begin - 0x64)) >> 32);
                    al::adjustMapLightHeap(begin, 0, (v18 >> 5) - (v18 >> 0x1F), *(al::MapLight*)((s32)b1c4 + 0x138), NULL);
                }
                mapLight4 = (al::MapLight*)((u8*)mapLight4 + -0x64);
            } while ((s32)((u8*)mapLight4 + -(s32)begin) > 0xC7);
        }
    }
}

void al::insertAreaLight(al::AreaLight* last, const al::AreaLight& value, void* isLess)
{
    f32 x;
    al::AreaLight* destLight;
    s32 y;
    al::AreaLight* currentLight = last;
    s32 prevLight = (s32)((u8*)last + -0x128);
    if (((s32 (*)(s32, s32, s32))isLess)((s32)&value, (s32)((u8*)last + -0x128), (s32)isLess) != 0) {
        do {
            destLight = currentLight;
            destLight->mName = (const char*)field<s32>(prevLight, 0x0);
            al::LightParam* lightParam = &currentLight->mPlayerLight;
            destLight->mInterpolateStep = field<s32>(prevLight, 0x4);
            f32 x5 = field<f32>(prevLight, 0xC);
            f32 x6 = field<f32>(prevLight, 0x10);
            f32 x7 = field<f32>(prevLight, 0x14);
            currentLight = (al::AreaLight*)prevLight;
            lightParam->mColors[0] = field<f32>(prevLight, 0x8);
            lightParam->mColors[1] = x5;
            lightParam->mColors[2] = x6;
            lightParam->mColors[3] = x7;
            f32 x8 = field<f32>(prevLight, 0x1C);
            f32 x9 = field<f32>(prevLight, 0x20);
            f32 x10 = field<f32>(prevLight, 0x24);
            lightParam->mColors[4] = field<f32>(prevLight, 0x18);
            lightParam->mColors[5] = x8;
            lightParam->mColors[6] = x9;
            lightParam->mColors[7] = x10;
            f32 x11 = field<f32>(prevLight, 0x2C);
            f32 x12 = field<f32>(prevLight, 0x30);
            f32 x13 = field<f32>(prevLight, 0x34);
            lightParam->mColors[8] = field<f32>(prevLight, 0x28);
            lightParam->mColors[9] = x11;
            lightParam->mColors[10] = x12;
            lightParam->mColors[11] = x13;
            f32 x14 = field<f32>(prevLight, 0x3C);
            f32 x15 = field<f32>(prevLight, 0x40);
            f32 x16 = field<f32>(prevLight, 0x44);
            lightParam->mColors[12] = field<f32>(prevLight, 0x38);
            lightParam->mColors[13] = x14;
            lightParam->mColors[14] = x15;
            lightParam->mColors[15] = x16;
            f32 x17 = field<f32>(prevLight, 0x4C);
            f32 x18 = field<f32>(prevLight, 0x50);
            f32 x19 = field<f32>(prevLight, 0x54);
            lightParam->mColors[16] = field<f32>(prevLight, 0x48);
            lightParam->mColors[17] = x17;
            lightParam->mColors[18] = x18;
            lightParam->mColors[19] = x19;
            lightParam->mDirection.x = field<f32>(prevLight, 0x58);
            lightParam->mDirection.y = field<f32>(prevLight, 0x5C);
            lightParam->mDirection.z = field<f32>(prevLight, 0x60);
            (u8&)lightParam->mIsCameraFollow = field<u8>(prevLight, 0x64);
            copy<4>(&destLight->mCharaLight, (void*)(prevLight + 0x68));
            f32 x20 = field<f32>(prevLight, 0x7C);
            f32 x22 = field<f32>(prevLight, 0x80);
            f32 x21 = field<f32>(prevLight, 0x84);
            destLight->mCharaLight.mColors[4] = field<f32>(prevLight, 0x78);
            destLight->mCharaLight.mColors[5] = x20;
            destLight->mCharaLight.mColors[6] = x22;
            destLight->mCharaLight.mColors[7] = x21;
            f32 x23 = field<f32>(prevLight, 0x88);
            f32 x24 = field<f32>(prevLight, 0x8C);
            f32 x25 = field<f32>(prevLight, 0x94);
            destLight->mCharaLight.mColors[10] = field<f32>(prevLight, 0x90);
            destLight->mCharaLight.mColors[11] = x25;
            destLight->mCharaLight.mColors[8] = x23;
            destLight->mCharaLight.mColors[9] = x24;
            f32 x26 = field<f32>(prevLight, 0x9C);
            f32 x27 = field<f32>(prevLight, 0xA0);
            f32 x28 = field<f32>(prevLight, 0xA4);
            destLight->mCharaLight.mColors[12] = field<f32>(prevLight, 0x98);
            destLight->mCharaLight.mColors[13] = x26;
            destLight->mCharaLight.mColors[14] = x27;
            destLight->mCharaLight.mColors[15] = x28;
            f32 x29 = field<f32>(prevLight, 0xAC);
            f32 x30 = field<f32>(prevLight, 0xB0);
            f32 x31 = field<f32>(prevLight, 0xB4);
            destLight->mCharaLight.mColors[16] = field<f32>(prevLight, 0xA8);
            destLight->mCharaLight.mColors[17] = x29;
            destLight->mCharaLight.mColors[18] = x30;
            destLight->mCharaLight.mColors[19] = x31;
            destLight->mCharaLight.mDirection.x = field<f32>(prevLight, 0xB8);
            destLight->mCharaLight.mDirection.y = field<f32>(prevLight, 0xBC);
            destLight->mCharaLight.mDirection.z = field<f32>(prevLight, 0xC0);
            (u8&)destLight->mCharaLight.mIsCameraFollow = field<u8>(prevLight, 0xC4);
            copy<4>(&destLight->mObjLight, &currentLight->mObjLight);
            prevLight -= 0x128;
            copy<4>(&destLight->mObjLight.mColors[4], &currentLight->mObjLight.mColors[4]);
            copy<4>(&destLight->mObjLight.mColors[8], &currentLight->mObjLight.mColors[8]);
            copy<4>(&destLight->mObjLight.mColors[12], &currentLight->mObjLight.mColors[12]);
            copy<4>(&destLight->mObjLight.mColors[16], &currentLight->mObjLight.mColors[16]);
            destLight->mObjLight.mDirection.x = currentLight->mObjLight.mDirection.x;
            y = bits(currentLight->mObjLight.mDirection.y);
            destLight->mObjLight.mDirection.y = flt(y);
            destLight->mObjLight.mDirection.z = currentLight->mObjLight.mDirection.z;
            (u8&)destLight->mObjLight.mIsCameraFollow = (u8&)currentLight->mObjLight.mIsCameraFollow;
        } while (((s32 (*)(s32, s32, s32, s32))isLess)((s32)&value, prevLight, y, (s32)destLight) != 0);
    }
    currentLight->mName = value.mName;
    currentLight->mInterpolateStep = value.mInterpolateStep;
    currentLight->mPlayerLight.copy(value.mPlayerLight);
    currentLight->mCharaLight.copy(value.mCharaLight);
    currentLight->mObjLight.copy(value.mObjLight);
}
