#include "Library/LiveActor/LiveActor.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/SphereHitInfo.hpp"
#include "Enemy/BombHei.hpp"
#include "Enemy/Bug.hpp"
#include "Enemy/EnemyCounter.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Hoppun.hpp"
#include "Enemy/IUseEnemyCounter.hpp"
#include "Enemy/KillerTail.hpp"
#include "Enemy/RailPointList.hpp"
#include "Enemy/Utsubo.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/Collider.hpp"
#include "Item/ItemCountUpTimer.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Layout/ActionSeCtrl.hpp"
#include "Layout/CourseSelectLayoutUpdate.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Layout/Spotlight.hpp"
#include "Library/Action/ActionAnimCtrlPlayingAction.hpp"
#include "Library/Action/ActionAnimDataInfoTypes.hpp"
#include "Library/Action/ActionAnimType.hpp"
#include "Library/Action/ActionFlagState.hpp"
#include "Library/Action/ActionSe.hpp"
#include "Library/Anim/AnimResourceInit.hpp"
#include "Library/Animation/AnimInterpTableStart.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Camera/CameraVerticalAbsorberLoad.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDatabaseLoad.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabaseWrite.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Clipping/ClippingActorInfoIsGroup.hpp"
#include "Library/Clipping/ClippingDirector.hpp"
#include "Library/Clipping/ClippingFarClipFlag.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Collision/AlSphereInterpolator.hpp"
#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/CollisionMtxReset.hpp"
#include "Library/Collision/CollisionObj.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Collision/CollisionPolygon.hpp"
#include "Library/Collision/CollisionStrikeSphere.hpp"
#include "Library/Collision/JMapData.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Collision/KCollisionServerPrism.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Collision/SphereMoveHitInfoSort.hpp"
#include "Library/Collision/TriangleCode.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/Crt/Memory.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Effect/EffectDataTable.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Effect/EffectEmitEmitter.hpp"
#include "Library/Effect/EffectKeeperFind.hpp"
#include "Library/Execute/ExecuteRequest.hpp"
#include "Library/Execute/ExecuteRequestKeeper.hpp"
#include "Library/Execute/ExecuteTableHolderDrawRegisterUser.hpp"
#include "Library/Execute/ExecuteTableHolderUpdateRegister.hpp"
#include "Library/Execute/ExecutorActorExecuteBaseActors.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Execute/ExecutorActorModelDrawBase.hpp"
#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Library/Execute/ExecutorListActorExecuteBase.hpp"
#include "Library/Execute/ExecutorListActorModelDrawBase.hpp"
#include "Library/Execute/ExecutorUserRegister.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/HitSensorDirector.hpp"
#include "Library/HitSensor/HitSensorJointMtx.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/Layout/LayoutSoundInfo.hpp"
#include "Library/LiveActor/ActionBgmInfo.hpp"
#include "Library/LiveActor/ActionEffectInfo.hpp"
#include "Library/LiveActor/ActionFlagInfo.hpp"
#include "Library/LiveActor/ActionFlagSensorInfo.hpp"
#include "Library/LiveActor/ActionPadAndCameraInfo.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorLightType.hpp"
#include "Library/LiveActor/ActorMaterialProjTex.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSVTypes.hpp"
#include "Library/LiveActor/ActorPoseKeeperTQSVTypes.hpp"
#include "Library/LiveActor/ActorPoseKeeperTRSVTypes.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorSensorAdd.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityFast.hpp"
#include "Library/LiveActor/AlActorParamInfo.hpp"
#include "Library/LiveActor/AlHitReactionInfo.hpp"
#include "Library/LiveActor/EffectActionInfo.hpp"
#include "Library/LiveActor/HitReactionStopScene.hpp"
#include "Library/LiveActor/KeyPoseMoveType.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/LiveActor/MaterialCodeValidate.hpp"
#include "Library/LiveActor/NerveStateInfo.hpp"
#include "Library/LiveActor/SensorTypeByName.hpp"
#include "Library/LiveActor/SubActorInfo.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/FmodF.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/ScaleMtx.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Model/AnimEnd.hpp"
#include "Library/Model/AnimPlayerBase.hpp"
#include "Library/Model/AnimPlayerMat.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Model/EmptyResAnim.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Model/ProjTex1dCtrlFixed.hpp"
#include "Library/Model/SilhouetteModel.hpp"
#include "Library/Movement/WalkAndTurnToDirection.hpp"
#include "Library/Nerve/KuriboTowerChildNrvHipDropPressDown.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/CommandListCallback.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxLowRequest.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/AnimObjectType.hpp"
#include "Library/Nw/Billboard.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/LinkList.hpp"
#include "Library/Nw/MaterialBufferOption.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/RenderContext.hpp"
#include "Library/Nw/ResAnimGroupMember.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/ResSkeletalModel.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/SkeletalModel.hpp"
#include "Library/Nw/SkeletalModelDescription.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/SkeletonUpdater.hpp"
#include "Library/Nw/TransformAnimEvaluator.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Nw/WorldMatrixUpdater.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Rail/RailKeeperInitCamera.hpp"
#include "Library/Resource/ByamlHashIter.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/FileLoaderIsExist.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/ArchiveFileDevice.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/Path.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/SplitString.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sead/TreeMapNodeColor.hpp"
#include "Library/Shadow/ShadowMaskBase.hpp"
#include "Library/Shadow/ShadowMaskBlock.hpp"
#include "Library/Shadow/ShadowMaskConeCube.hpp"
#include "Library/Shadow/ShadowMaskPyramid.hpp"
#include "Library/Shadow/ShadowMaskSphere.hpp"
#include "Library/Shadow/ShadowVolume.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/JointMtxFinder.hpp"
#include "Library/Sound/MapSoundCode.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeDirectorGet.hpp"
#include "Library/Sound/SeEmitterSourceFactory.hpp"
#include "Library/Sound/SeList.hpp"
#include "Library/Sound/SePositionReset.hpp"
#include "Library/Sound/SoundActionInfo.hpp"
#include "Library/Sound/SoundActionInfoFind.hpp"
#include "Library/Sound/SoundPosition2D.hpp"
#include "Library/Sound/SoundPosition3DMtxPtr.hpp"
#include "Library/Sound/SoundPosition3DTransPtr.hpp"
#include "Library/Sound/SoundResourceLoader.hpp"
#include "Library/Sound/SoundUserInfo.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchDirector.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchInitKill.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Library/Stage/StageSwitchListener.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "Library/System/SystemKit.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Util/StructInits.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/EntranceCameraObj.hpp"
#include "MapObj/FireBar.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerCollisionTrigger.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerSoundNameWithMaterial.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/GameSystem.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"
#include <stdarg.h>

void* constructArray(void*, void*, s32, s32);
extern u8 data_003A2758[];
extern u8 data_003A275C[];
extern u8 data_003A2760[];
extern u8 data_003A2764[];
extern s32 data_003A2D5C;
extern u8 data_003A980C[];
extern s32 data_003A9828;
extern s32 data_003A982C;
extern u8 data_003A9858[];
extern u8 data_003A985C[];
extern s32 data_003A9890;
extern s32 data_003A9894;
extern s32 data_003A9898;
extern s32 data_003A989C;
extern s32 data_003A98A0;
extern s32 data_003A98A4;
extern u8 data_003AE9E0[];
extern u8 data_003AE9E4[];
extern u8 data_003D6258[];
extern u8 data_003D6264[];
extern u8 data_003D6278[];
extern u8 data_003D628C[];
extern u8 data_003D62AC[];
extern u8 data_003D7AD0[];
extern u8 data_003D7AF8[];
extern u8 data_003D8294[];
extern u8 data_003D94EC[];
extern u8 data_003DA190[];
extern s32 data_003DAEF0;
extern const char* data_003E2AF0;
extern s32 data_003E2AF4[];
extern u8 data_003EF5C0;
extern f32 data_003EF5C4;
extern u8 data_003EF5C8;
extern f32 data_003EF5CC;
extern u8 data_003EF5D0;
extern f32 data_003EF5D4;
extern u8 data_003EF5D8;
extern f32 data_003EF5DC;
extern u8 data_003EF5E0;
extern f32 data_003EF5E4;
extern const char* data_003EF600;
extern s32 data_003EF604[];
extern s32 data_003EF648[];
extern const char* data_003F0278;
extern const char* data_003F0280;
extern const char* data_003F0284;
extern const char* data_003F0288;
extern const char* data_003F028C;
extern const char* data_003F0290;
extern const char* data_003F0294;
extern const char* data_003F0298;
extern s32 data_003F02B4;
extern const char* data_003F11E0;
extern const char* data_003F11E4;
extern const char* data_003F11E8;
extern const char* data_003F1208;
extern f32 data_003F120C;
extern f32 data_003F1210;

bool nn::math::MTX34InvTranspose(sead::Matrix34f* out, sead::Matrix34f* mtx)
{
    f32 m = mtx->m[0][0];
    f32 m2 = mtx->m[0][1];
    f32 m3 = mtx->m[0][2];
    f32 m4 = mtx->m[1][0];
    f32 m5 = mtx->m[1][1];
    f32 m6 = mtx->m[1][2];
    f32 m7 = mtx->m[2][0];
    f32 m8 = mtx->m[2][1];
    f32 m9 = mtx->m[2][2];
    f32 x = m * m5 * m9 - m7 * m5 * m3 + (m2 * m6 * m7 - m4 * m2 * m9) + (m3 * m4 * m8 - m * m8 * m6);
    if (bits(x) == (s32)(s32)0x80000000 || bits(x) == 0) return false;
    f32 x2 = 1.0f / x;
    out->m[0][0] = (m5 * m9 - m8 * m6) * x2;
    out->m[0][1] = -((m4 * m9 - m7 * m6) * x2);
    out->m[0][2] = (m4 * m8 - m7 * m5) * x2;
    out->m[0][3] = 0.0f;
    out->m[1][0] = -((m2 * m9 - m8 * m3) * x2);
    out->m[1][1] = (m * m9 - m7 * m3) * x2;
    out->m[1][2] = -((m * m8 - m7 * m2) * x2);
    out->m[1][3] = 0.0f;
    out->m[2][0] = (m2 * m6 - m5 * m3) * x2;
    out->m[2][1] = -((m * m6 - m4 * m3) * x2);
    out->m[2][2] = (m * m5 - m4 * m2) * x2;
    out->m[2][3] = 0.0f;
    return true;
}

s32 func_0010C89C(void* a0, s32 a1, s32 a2)
{
    s32 v = (u8)a1 | (u8)a1 << 8;
    _memset(a0, a2, v | v << 16);
    return (s32)a0;
}

void al::ModelCtr::clearAnimUpdated()
{
    al::AnimPlayerSkl* sklAnim = mSklAnim;
    if (sklAnim) sklAnim->mIsUpdated = false;
    al::AnimPlayerMat* matAnim = mMatAnim;
    if (matAnim) matAnim->mIsUpdated = false;
    al::AnimPlayerSimple* mclAnim = mMclAnim;
    if (mclAnim) mclAnim->mIsUpdated = false;
    al::AnimPlayerSimple* mtpAnim = mMtpAnim;
    if (mtpAnim) mtpAnim->mIsUpdated = false;
    al::AnimPlayerSimple* mtsAnim = mMtsAnim;
    if (mtsAnim) mtsAnim->mIsUpdated = false;
    al::AnimPlayerSimple* visAnim = mVisAnim;
    if (visAnim) visAnim->mIsUpdated = false;
}

void al::ModelKeeper::initResource(const char* archivePath, const char* animArchivePath, bool isFixedModel)
{
    s32 allocator[4];
    mModelName = al::createStringIfInStack(al::getBaseName(archivePath));
    al::ModelCtr* modelCtr = new al::ModelCtr();
    mModelCtr = modelCtr;
    field<s32>(modelCtr, 0x0) = (s32)archivePath;
    field<s32>(modelCtr, 0x4) = (s32)animArchivePath;
    al::Resource* resource = al::findOrCreateResource("ObjectData/Shader");
    nw::gfx::ResGraphicsFile* modelData = NULL;
    al::setupResourceGraphicsFile(resource, "Shader.bcsdr", modelData, (s32)modelData);
    field<s32>(modelCtr, 0x10) = (s32)al::findOrCreateResource(archivePath);
    sead::FormatFixedSafeString<256> fileName("%s.bcmdl", al::getBaseName(archivePath));
    al::setupResourceGraphicsFile((al::Resource*)field<s32>(modelCtr, 0x10), fileName, resource->mGraphicsFile, isFixedModel);
    if (animArchivePath) {
        field<s32>(modelCtr, 0x14) = (s32)al::findOrCreateResource(animArchivePath);
        sead::FormatFixedSafeString<256> animFileName("%s.bcmdl", al::getBaseName(animArchivePath));
        al::setupResourceGraphicsFile((al::Resource*)field<s32>(modelCtr, 0x14), animFileName, NULL, false);
    }
    new (allocator) al::LayoutAllocator(sead::Heap::getCurrent());
    s32 graphicsData = field<s32>(field<s32>(field<s32>(modelCtr, 0x10), 0x98), 0x0);
    s32 dictOffset = field<s32>(graphicsData, 0x20);
    s32 modelNode = (s32)(dictOffset != 0 ? (void*)(graphicsData + dictOffset + 32) : modelData);
    if (modelNode != 0) modelNode += 0x1C;
    s32 modelOffset = field<s32>(modelNode, 0xC);
    s32 offsetPos = modelNode + 0xC;
    if (modelOffset != 0) modelData = (nw::gfx::ResGraphicsFile*)(modelOffset + offsetPos);
    field<s32>(modelCtr, 0xC) = (s32)modelData;
}

void al::setModelMtxAndScale(al::LiveActor* actor, const sead::Matrix34f& mtx, const sead::Vector3f& scale)
{
    al::ModelCtr* modelCtr = actor->mModelKeeper->mModelCtr;
    nw::gfx::CalculatedTransform* worldTransform = &modelCtr->mGfxModel->mLocalTransform;
    nn::math::MTX34Copy(&worldTransform->mMtx, (sead::Matrix34f*)&mtx);
    worldTransform->mFlags |= 0x800;
    nw::gfx::Model* gfxModel = modelCtr->mGfxModel;
    gfxModel->mLocalTransform.mScale = scale;
    gfxModel->mLocalTransform.mFlags |= 0x800;
    nw::gfx::CalculatedTransform* localTransform = &modelCtr->mGfxModel->mWorldTransform;
    nn::math::MTX34Copy(&localTransform->mMtx, (sead::Matrix34f*)&mtx);
    localTransform->mFlags |= 0x800;
    localTransform->mScale = scale;
    s32 flags = localTransform->mFlags | 0x800;
    s32 v4 = 8 & ~flags;
    localTransform->mFlags = flags;
    if (v4 == 0) {
        if ((s32)(0x200 & ~localTransform->mFlags) == 0) goto L42;
    } else {
        localTransform->mFlags = flags & ~0x600;
        f32 scaleX = localTransform->mScale.x;
        if (scaleX != localTransform->mScale.y) {
            if ((s32)(0x200 & ~localTransform->mFlags) == 0) goto L42;
        } else if (scaleX != localTransform->mScale.z) {
            if ((s32)(0x200 & ~localTransform->mFlags) == 0) goto L42;
        } else {
            s32 uniformFlags = flags & ~0x600 | 0x400;
            localTransform->mFlags = uniformFlags;
            s32 scaleXBits = bits(localTransform->mScale.x);
            if (scaleXBits == 0x3F800000) {
                localTransform->mFlags = uniformFlags | 0x200;
                if ((s32)(0x200 & ~localTransform->mFlags) == 0) goto L42;
            } else if ((s32)(0x200 & ~localTransform->mFlags) == 0) {
                goto L42;
            }
        }
    }
    nn::math::MTX34MultScale(&modelCtr->mGfxModel->mWorldMatrix, (sead::Matrix34f*)&mtx, (sead::Vector3f*)&scale);
L42:;
    if (func_00167854(modelCtr->mGfxModel) == 0) {
        nw::gfx::Model* gfxModel2 = modelCtr->mGfxModel;
        gfxModel2->mLocalTransform.mFlags |= 0x800;
        if (al::isExistModelSkeleton(modelCtr->mGfxModel)) al::getModelSkeleton(modelCtr->mGfxModel)->mIsCalculated = false;
        nw::gfx::AnimBinding* animBinding = modelCtr->mGfxModel->mAnimBinding;
        if (animBinding) {
            al::AnimPlayerSkl* sklAnim = modelCtr->mSklAnim;
            if (!sklAnim || !sklAnim->mIsPlaying) {
                al::AnimPlayerMat* matAnim = modelCtr->mMatAnim;
                if (!matAnim || !matAnim->mIsPlaying) {
                    al::AnimPlayerSimple* mclAnim = modelCtr->mMclAnim;
                    if (!mclAnim || !mclAnim->mIsPlaying) {
                        al::AnimPlayerSimple* mtpAnim = modelCtr->mMtpAnim;
                        if (!mtpAnim || !mtpAnim->mIsPlaying) {
                            al::AnimPlayerSimple* mtsAnim = modelCtr->mMtsAnim;
                            if (!mtsAnim || !mtsAnim->mIsPlaying) {
                                al::AnimPlayerSimple* visAnim = modelCtr->mVisAnim;
                                if (!visAnim || !visAnim->mIsPlaying) goto L87;
                            }
                        }
                    }
                }
            }
            animBinding->evaluate(0);
            modelCtr->mGfxModel->mAnimBinding->evaluate(1);
            al::AnimPlayerSkl* sklAnim2 = modelCtr->mSklAnim;
            if (sklAnim2) sklAnim2->updatePlaying();
            al::AnimPlayerMat* matAnim2 = modelCtr->mMatAnim;
            if (matAnim2) matAnim2->updatePlaying();
            al::AnimPlayerSimple* mclAnim2 = modelCtr->mMclAnim;
            if (mclAnim2) mclAnim2->updatePlaying();
            al::AnimPlayerSimple* mtpAnim2 = modelCtr->mMtpAnim;
            if (mtpAnim2) mtpAnim2->updatePlaying();
            al::AnimPlayerSimple* mtsAnim2 = modelCtr->mMtsAnim;
            if (mtsAnim2) mtsAnim2->updatePlaying();
            al::AnimPlayerSimple* visAnim2 = modelCtr->mVisAnim;
            if (visAnim2) visAnim2->updatePlaying();
        }
    L87:;
        if (!al::isExistModelSkeleton(modelCtr->mGfxModel)) return;
        nw::gfx::Skeleton* skeleton = al::getModelSkeleton(modelCtr->mGfxModel);
        if (!skeleton->mIsCalculated) {
            modelCtr->mSkeletonUpdater->updateSkeleton(skeleton, modelCtr->mWorldMatrixUpdater);
            skeleton->mIsCalculated = true;
        }
    }
    sead::Matrix34f* matrix34f = al::getSceneCameraViewMtxPtr();
    al::setGfxModelWorldMtx(modelCtr->mGfxModel, matrix34f);
}

void al::ModelKeeper::hide()
{
    al::LiveActor* silhouetteModel = mSilhouetteModel;
    if (silhouetteModel) silhouetteModel->kill();
    mModelCtr->mGfxModel->mIsModelVisible = false;
}

void al::ModelKeeper::show()
{
    al::LiveActor* silhouetteModel = mSilhouetteModel;
    if (silhouetteModel) silhouetteModel->appear();
    al::ModelCtr* modelCtr = mModelCtr;
    if (al::isExistModelSkeleton(modelCtr->mGfxModel)) al::getModelSkeleton(modelCtr->mGfxModel)->mIsCalculated = false;
    modelCtr->mGfxModel->mIsModelVisible = true;
    al::AnimPlayerSkl* sklAnim = modelCtr->mSklAnim;
    if (!sklAnim) return;
    sklAnim->cancelInterp();
}

void al::ModelKeeper::updateAnim()
{
    al::ModelCtr* modelCtr = mModelCtr;
    al::AnimPlayerSkl* sklAnim = modelCtr->mSklAnim;
    if (sklAnim) sklAnim->calcAnim();
    al::AnimPlayerSimple* mclAnim = modelCtr->mMclAnim;
    if (mclAnim) mclAnim->calcAnim();
    al::AnimPlayerSimple* mtpAnim = modelCtr->mMtpAnim;
    if (mtpAnim) mtpAnim->calcAnim();
    al::AnimPlayerSimple* mtsAnim = modelCtr->mMtsAnim;
    if (mtsAnim) mtsAnim->calcAnim();
    al::AnimPlayerMat* matAnim = modelCtr->mMatAnim;
    if (matAnim) matAnim->calcAnim();
    al::AnimPlayerSimple* visAnim = modelCtr->mVisAnim;
    if (!visAnim) return;
    visAnim->calcAnim();
}

void al::ModelKeeper::createModel(s32 blendAnimMax, al::ModelCtr* original)
{
    nw::gfx::SkeletalModelDescription skeletalModelDescription;
    nw::gfx::SceneBuilder sceneBuilder;
    s32 b28[1];
    s32 b24[1];
    al::ModelCtr* modelCtr = mModelCtr;
    al::LayoutAllocator allocator(sead::Heap::getCurrent());
    s32 bufferOption = 0;
    s32 bufferNum = 1;
    if (modelCtr->mResource->mGraphicsFile->mData->mMaterialAnimNum > 0) {
        bufferOption = 0x1FFF;
        bufferNum = 4;
    }
    if (!original) {
        sceneBuilder.mResource = NULL;
        sceneBuilder.mIsFixedSizeMemory = true;
        sceneBuilder.mMaxChildNum = 8;
        sceneBuilder.mMaxCallbackNum = 4;
        sceneBuilder.mBufferOption = cMaterialBufferOption_None;
        sceneBuilder.mSharedMaterialModel = NULL;
        sceneBuilder.mSharedMeshNodeVisibilityModel = NULL;
        sceneBuilder.mMaxAnimObjectNumPerGroup = 1;
        sceneBuilder.mAdditionalParticleSetNum = 0;
        sceneBuilder.mIsAnimationEnabled = true;
        S_0025C74C_C* resModel = modelCtr->unkC;
        sceneBuilder.mMaxAnimObjectNumPerGroup = bufferNum;
        sceneBuilder.mResource = (nw::gfx::ResTransformNode*)resModel;
        sceneBuilder.mBufferOption = (MaterialBufferOption)bufferOption;
        sceneBuilder.mMaxChildNum = 0;
        nw::gfx::SceneNode* newModel = sceneBuilder.create((nw::os::IAllocator*)&allocator, (nw::os::IAllocator*)&allocator);
        if (newModel) {
            nw::ut::internal::RuntimeTypeInfo* parent = newModel->getRuntimeTypeInfo();
            while (parent != &sModelTypeInfo) {
                parent = parent->mParent;
                if (!parent) goto L59;
            }
            modelCtr->mGfxModel = (nw::gfx::Model*)newModel;
            if (original) goto L84;
            goto L5B;
        }
    L59:;
        newModel = NULL;
        modelCtr->mGfxModel = NULL;
    L5B:;
        if (newModel) {
            nw::ut::internal::RuntimeTypeInfo* parent2 = newModel->getRuntimeTypeInfo();
            for (;;) {
                nw::ut::internal::RuntimeTypeInfo* runtimeTypeInfo11 = parent2;
                if (runtimeTypeInfo11 == &sSkeletalModelTypeInfo) break;
                parent2 = parent2->mParent;
                if (!parent2) goto L84;
            }
            nw::gfx::SceneNode* skeletalModel = newModel;
            if (skeletalModel) {
                al::Resource* animResource = modelCtr->mAnimResource;
                if (!animResource) animResource = modelCtr->mResource;
                al::AnimPlayerSkl* sklAnim = al::AnimPlayerSkl::tryCreate((S_001C34A0_*)animResource, (nw::gfx::Model*)skeletalModel, (nw::os::IAllocator*)&allocator, blendAnimMax);
                modelCtr->mSklAnim = sklAnim;
                if (sklAnim) {
                    const char* animArchivePath = modelCtr->mAnimArchivePath;
                    if (!modelCtr->mAnimResource) {
                    }
                    if (!animArchivePath) {
                        sklAnim->mInterpTable->init(modelCtr->mArchivePath);
                    } else {
                        sklAnim->mInterpTable->init(animArchivePath);
                    }
                }
            }
        }
    } else {
        S_0025C74C_C* resModel2 = modelCtr->unkC;
        skeletalModelDescription.mIsFixedSizeMemory = true;
        skeletalModelDescription.mIsAnimationEnabled = true;
        skeletalModelDescription.mMaxChildNum = 8;
        skeletalModelDescription.mMaxCallbackNum = 4;
        skeletalModelDescription.mMaxAnimObjectNumPerGroup = 1;
        skeletalModelDescription.mBufferOption = cMaterialBufferOption_None;
        skeletalModelDescription.mSharedMaterialModel = NULL;
        skeletalModelDescription.mSharedMeshNodeVisibilityModel = NULL;
        skeletalModelDescription.mSharedSkeleton = NULL;
        skeletalModelDescription.mSharedSkeleton = al::getModelSkeleton(original->mGfxModel);
        skeletalModelDescription.mMaxChildNum = 0;
        skeletalModelDescription.mMaxAnimObjectNumPerGroup = bufferNum;
        skeletalModelDescription.mBufferOption = (MaterialBufferOption)bufferOption;
        modelCtr->mGfxModel = nw::gfx::SkeletalModel::create(skeletalModelDescription, NULL, (nw::gfx::ResSkeletalModel*)resModel2, (nw::os::IAllocator*)&allocator);
    }
L84:;
    modelCtr->mMclAnim = al::tryCreateMclAnimPlayer((S_001C34A0_*)modelCtr->mResource, modelCtr->mGfxModel, (nw::os::IAllocator*)&allocator);
    modelCtr->mMtpAnim = al::tryCreateMtpAnimPlayer((S_001C34A0_*)modelCtr->mResource, modelCtr->mGfxModel, (nw::os::IAllocator*)&allocator);
    modelCtr->mMtsAnim = al::tryCreateMtsAnimPlayer((S_001C34A0_*)modelCtr->mResource, modelCtr->mGfxModel, (nw::os::IAllocator*)&allocator);
    modelCtr->mVisAnim = al::tryCreateVisAnimPlayer((S_001C34A0_*)modelCtr->mResource, modelCtr->mGfxModel, (nw::os::IAllocator*)&allocator);
    modelCtr->mMatAnim = al::AnimPlayerMat::tryCreate((S_001C34A0_*)modelCtr->mResource, modelCtr->mGfxModel, (nw::os::IAllocator*)&allocator);
    modelCtr->mWorldMatrixUpdater = nw::gfx::WorldMatrixUpdater::create((s32)b28, (nw::os::IAllocator*)&allocator);
    modelCtr->mSkeletonUpdater = nw::gfx::SkeletonUpdater::create((s32)b24, (nw::os::IAllocator*)&allocator);
}

al::ModelCtr::ModelCtr()
{
    mArchivePath = NULL;
    mAnimArchivePath = NULL;
    mGfxModel = NULL;
    unkC = NULL;
    mResource = NULL;
    mAnimResource = NULL;
    mWorldMatrixUpdater = NULL;
    mSkeletonUpdater = NULL;
    mSklAnim = NULL;
    mMatAnim = NULL;
    mMclAnim = NULL;
    mMtpAnim = NULL;
    mMtsAnim = NULL;
    mVisAnim = NULL;
}

void al::LiveActor::func_00148A58()
{

}

al::BgmDirector* rp::getStageBgmCtrl()
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    return sceneAudio->mBgmDirector;
}

al::CollisionDirector* al::getCollisionDirector()
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    return liveActorKit->mCollisionDirector;
}

al::CollisionPartsKeeperBase* al::getCollisionPartsKeeper()
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    return liveActorKit->mCollisionDirector->mPartsKeeper;
}

s32 func_00167854(nw::gfx::Model* a0)
{
    s32 v;
    if (a0) {
        nw::ut::internal::RuntimeTypeInfo* typeInfo = a0->getRuntimeTypeInfo();
        while (typeInfo != &sSkeletalModelTypeInfo) {
            typeInfo = typeInfo->mParent;
            if (!typeInfo) goto L12;
        }
        if (a0) {
            v = field<s8>(a0, 0x230);
            return v;
        }
    }
L12:;
    v = 0;
    return v;
}

al::EffectObjectInfo* al::EffectSystem::tryFindObjectInfo(const char* objectName)
{
    al::EffectObjectInfo* objectInfos;
    s32 i = 0;
    al::EffectDataTable* dataTable = mDataTable;
    if (dataTable->mObjectNum > 0) {
        for (;;) {
            objectInfos = dataTable->mObjectInfos[i];
            if (al::isEqualString(objectInfos->mObjectName, objectName)) break;
            i++;
            if (dataTable->mObjectNum <= i) return NULL;
        }
        return objectInfos;
    }
    return NULL;
}

const char* al::getCollidedFloorSoundCodeName(al::LiveActor* actor)
{
    s32 materialCode = al::getSoundCode(actor->mCollider->mFloorHitInfo.mTriangle);
    return sSoundCodeNames[materialCode];
}

f32 func_0018B9D8()
{
    return func_0036E6F8();
}

void alSubActorFunction::trySyncDead(al::SubActorKeeper* keeper)
{
    for (s32 i = 0; keeper->mSubActorNum > i; i++) {
        al::SubActorInfo* subActors = keeper->mSubActors[i];
        if ((s32)(subActors->mSyncFlags & 1) != 0) {
            al::LiveActor* actor = subActors->mActor;
            actor->makeActorDead();
        }
    }
}

void alSubActorFunction::trySyncAlive(al::SubActorKeeper* keeper)
{
    for (s32 i = 0; keeper->mSubActorNum > i; i++) {
        al::SubActorInfo* subActors = keeper->mSubActors[i];
        if ((s32)(subActors->mSyncFlags & 1) != 0) {
            al::LiveActor* actor = subActors->mActor;
            actor->makeActorAppeared();
        }
    }
}

void alSubActorFunction::tryCalcAnim(al::SubActorKeeper* keeper)
{
    for (s32 i = 0; keeper->mSubActorNum > i; i++) {
        al::SubActorInfo* subActors = keeper->mSubActors[i];
        if ((s32)(subActors->mSyncFlags & 8) != 0 && al::isAlive(subActors->mActor) != 0) {
            al::LiveActor* actor = subActors->mActor;
            actor->calcAnim();
        }
    }
}

void alSubActorFunction::tryMovement(al::SubActorKeeper* keeper)
{
    s32 subActorNum = keeper->mSubActorNum;
    for (s32 i = 0; subActorNum > i; i++) {
        al::SubActorInfo* subActors = keeper->mSubActors[i];
        if ((s32)(subActors->mSyncFlags & 4) != 0 && al::isAlive(subActors->mActor) != 0) {
            al::LiveActor* actor = subActors->mActor;
            actor->movement();
        }
        subActorNum = keeper->mSubActorNum;
    }
}

void alSubActorFunction::trySyncClippingEnd(al::SubActorKeeper* keeper)
{
    for (s32 i = 0; keeper->mSubActorNum > i; i++) {
        al::SubActorInfo* subActors = keeper->mSubActors[i];
        if ((s32)(subActors->mSyncFlags & 2) != 0 && al::isAlive(subActors->mActor) != 0 && subActors->mActor->mFlags.mIsClipped) {
            al::LiveActor* actor = subActors->mActor;
            actor->endClipped();
        }
    }
}

void alSubActorFunction::trySyncClippingStart(al::SubActorKeeper* keeper)
{
    for (s32 i = 0; keeper->mSubActorNum > i; i++) {
        al::SubActorInfo* subActors = keeper->mSubActors[i];
        if ((s32)(subActors->mSyncFlags & 2) != 0 && al::isAlive(subActors->mActor) != 0 && !subActors->mActor->mFlags.mIsClipped) {
            al::LiveActor* actor = subActors->mActor;
            actor->startClipped();
        }
    }
}

s32 alPlacementFunction::getClippingGroupId(const al::ActorInitInfo& info)
{
    s32 groupId;
    s32 groupId2;
    groupId = -1;
    if (info.mPlacementInfo->tryGetIntByKey(&groupId, "ClippingGroupId")) {
        groupId2 = groupId;
    } else {
        groupId2 = -1;
    }
    return groupId2;
}

void al::EffectKeeper::connectToModel(al::ModelKeeper* modelKeeper)
{
    for (s32 i = 0; mEffectNum > i; i++) {
        al::Effect* effects = mEffects[i];
        const char* jointName = effects->mInfo->mJointName;
        if (jointName) effects->mFollowMtx = modelKeeper->getJointMtxPtr(jointName);
    }
}

void al::AudioKeeper::initSource3D(const al::ActorSeInfo& info)
{
    void* source;
    if (!info.mBaseMtx) {
        source = new al::SoundPosition3DTransPtr(info.mTransPtr);
    } else {
        source = new al::SoundPosition3DMtxPtr(info.mBaseMtx);
    }
    unk2C = (s32)source;
    al::SeEmitterSourceFactory sourceSetting;
    sourceSetting.mDefaultSourceName = "\202\122\202\143\223\137\211\271\214\271" /* ３Ｄ点音源 */;
    init(info, &sourceSetting);
}

void al::AudioKeeper::stopSeByAction(const sead::SafeString& actionName, s32 fadeFrames)
{
    al::SoundActionInfo* soundActionInfo = mActionHolder->tryFindActionInfo(actionName);
    for (s32 i = 0; soundActionInfo->mPlayInfos.mPtrNum > i; i++) {
        al::SoundPlayInfo* playInfo = soundActionInfo->getPlayInfo(i);
        mSeList->stopSe(playInfo->mSoundId, fadeFrames);
    }
}

void al::AudioKeeper::validate()
{
    mIsValid = true;
}

void al::holdSeWithParam(al::IUseAudioKeeper* user, const sead::SafeString& actionName, s32 param)
{
    s32 seId[6];
    al::AudioKeeper* audioKeeper = user->getAudioKeeper();
    al::SoundActionInfo* soundActionInfo = audioKeeper->mActionHolder->tryFindActionInfo(actionName);
    if (soundActionInfo) {
        for (s32 i = 0; soundActionInfo->mPlayInfos.mPtrNum > i; i++) {
            al::SoundPlayInfo* playInfo = soundActionInfo->getPlayInfo(i);
            field<s32>(seId, 0x0) = playInfo->mSoundId;
            al::SoundProperty* property = playInfo->mProperty;
            const char* emitterName = playInfo->mEmitterName;
            al::MapSoundCode* mapSoundCode = audioKeeper->mMapSoundCode;
            if (mapSoundCode && mapSoundCode->tryConvertSeId((s32*)seId)) property = audioKeeper->mActionHolder->tryFindSeProperty(field<s32>(seId, 0x0));
            al::Se* playingSe = audioKeeper->mSeList->tryFindPlayingSe(field<s32>(seId, 0x0));
            if (!playingSe) {
                audioKeeper->startSeCore(field<s32>(seId, 0x0), property, param, emitterName, 0);
            } else {
                playingSe->mHoldFrames = param;
            }
        }
    }
}

void al::startSe(al::IUseAudioKeeper* user, const sead::SafeString& actionName)
{
    user->getAudioKeeper()->startSeByAction(actionName);
}

void al::AudioKeeper::startSeByAction(const sead::SafeString& actionName)
{
    al::SoundActionInfo* soundActionInfo = mActionHolder->tryFindActionInfo(actionName);
    if (soundActionInfo) {
        for (s32 i = 0; soundActionInfo->mPlayInfos.mPtrNum > i; i++) {
            al::SoundPlayInfo* playInfo = soundActionInfo->getPlayInfo(i);
            startSeCore(playInfo->mSoundId, playInfo->mProperty, -1, playInfo->mEmitterName, 0);
        }
    }
}

void al::AudioKeeper::setMapSoundCode(const char* codeName)
{
    if (mActionHolder->isExistMapSoundCode()) mMapSoundCode = mActionHolder->tryFindMapSoundCode(codeName);
}

s32 al::AudioKeeper::holdSeByAction(const sead::SafeString& actionName, s32 param)
{
    s32 seId[2];
    s32 startNum = 0;
    al::SoundActionInfo* soundActionInfo = mActionHolder->tryFindActionInfo(actionName);
    al::SoundActionInfo* actionInfo = soundActionInfo;
    if (actionInfo) {
        s32 playIndex = 0;
        if (actionInfo->mPlayInfos.mPtrNum > 0) {
            do {
                al::SoundPlayInfo* playInfo = actionInfo->getPlayInfo(playIndex);
                field<s32>(seId, 0x0) = playInfo->mSoundId;
                al::SoundProperty* property = playInfo->mProperty;
                const char* emitterName = playInfo->mEmitterName;
                al::MapSoundCode* mapSoundCode = mMapSoundCode;
                if (mapSoundCode && mapSoundCode->tryConvertSeId((s32*)seId)) property = mActionHolder->tryFindSeProperty(field<s32>(seId, 0x0));
                al::Se* playingSe = mSeList->tryFindPlayingSe(field<s32>(seId, 0x0));
                if (!playingSe) {
                    startSeCore(field<s32>(seId, 0x0), property, param, emitterName, 0);
                } else {
                    playingSe->mHoldFrames = param;
                }
                playIndex++;
                startNum++;
            } while (actionInfo->mPlayInfos.mPtrNum > playIndex);
        }
        soundActionInfo = (al::SoundActionInfo*)startNum;
    }
    return (s32)soundActionInfo;
}

s32 al::AudioKeeper::tryStartSeByAction(const sead::SafeString& actionName)
{
    al::SoundActionInfo* soundActionInfo = mActionHolder->tryFindActionInfo(actionName);
    al::SoundActionInfo* actionInfo = soundActionInfo;
    if (actionInfo) {
        s32 startNum = 0;
        s32 playIndex = startNum;
        if (actionInfo->mPlayInfos.mPtrNum > 0) {
            do {
                al::SoundPlayInfo* playInfo = actionInfo->getPlayInfo(playIndex);
                startSeCore(playInfo->mSoundId, playInfo->mProperty, -1, playInfo->mEmitterName, 0);
                playIndex++;
                startNum++;
            } while (actionInfo->mPlayInfos.mPtrNum > playIndex);
        }
        soundActionInfo = (al::SoundActionInfo*)startNum;
    }
    return (s32)soundActionInfo;
}

al::Se* al::AudioKeeper::holdSe(s32 seId, al::SoundProperty* property, const char* emitterName, s32 param, s32 a5)
{
    s32 convertedSeId;
    al::Se* se;
    convertedSeId = seId;
    al::SoundProperty* soundProperty = property;
    al::MapSoundCode* mapSoundCode = mMapSoundCode;
    if (mapSoundCode && mapSoundCode->tryConvertSeId(&convertedSeId)) soundProperty = mActionHolder->tryFindSeProperty(convertedSeId);
    al::Se* playingSe = mSeList->tryFindPlayingSe(convertedSeId);
    if (!playingSe) {
        se = startSeCore(convertedSeId, soundProperty, param, emitterName, a5);
    } else {
        playingSe->mHoldFrames = param;
        se = playingSe;
    }
    return se;
}

al::Se* al::AudioKeeper::startSe(s32 seId, al::SoundProperty* property, const char* emitterName, s32 a4)
{
    return startSeCore(seId, property, -1, emitterName, a4);
}

void al::AudioKeeper::init(const al::ActorSeInfo& info, al::SeEmitterSourceFactory* sourceSetting)
{
    al::SoundUserInfo* soundUserInfo = info.mDataBaseHolder->findUserInfo(mUserName);
    mActionHolder = new al::SeActionHolder(soundUserInfo, mActionGroupName);
    void* emitterHolder = operator new(0xC);
    void* newEmitterHolder = emitterHolder;
    if (newEmitterHolder) {
        sead::PtrArrayImpl* actionInfos = mActionHolder->getActionInfos();
        new (newEmitterHolder) al::SeEmitterHolder(mName, actionInfos, mJointMtxFinder, (S_001C21AC*)unk2C, sourceSetting);
        emitterHolder = newEmitterHolder;
    }
    mEmitterHolder = (al::SeEmitterHolder*)emitterHolder;
    al::SoundResourceLoader* resourceLoader = info.mResourceLoader;
    for (s32 i = 0; mActionHolder->mActionInfos.mPtrNum > i; i++) {
        al::SoundActionInfo* actionInfo = mActionHolder->getActionInfo(i);
        for (s32 j = 0; actionInfo->mPlayInfos.mPtrNum > j; j++) {
            al::SoundPlayInfo* playInfo = actionInfo->getPlayInfo(j);
            resourceLoader->loadItem(playInfo->mSoundId, -1);
        }
    }
    mIsValid = true;
}

void al::AreaObjGroup::createBuffer(s32 maxAreaObjNum)
{
    void* areaObjs = (void*)maxAreaObjNum;
    mMaxAreaObjNum = maxAreaObjNum;
    if (maxAreaObjNum > 0) {
        areaObjs = operator new[]((s32)areaObjs << 2);
        mAreaObjs = (al::AreaObj**)areaObjs;
    }
}

void al::AreaObjGroup::registerAreaObj(al::AreaObj* areaObj)
{
    s32 areaObjNum = mAreaObjNum;
    if (areaObjNum < mMaxAreaObjNum) {
        mAreaObjs[areaObjNum] = areaObj;
        mAreaObjNum++;
    }
}

al::AreaObjGroup::AreaObjGroup(const char* name)
{
    mName = name;
    mAreaObjs = NULL;
    mAreaObjNum = 0;
    mMaxAreaObjNum = 0;
}

void al::EffectKeeper::endClipped()
{
    for (s32 i = 0; mEffectNum > i; i++) {
        mEffects[i]->setClipped(false);
    }
}

void al::EffectKeeper::setInWater(bool isInWater)
{
    if (mIsInWater != isInWater) {
        mIsInWater = isInWater;
        for (s32 i = 0; mEffectNum > i; i++) {
            mEffects[i]->setMaterialCode(mMaterialCode, mIsInWater);
        }
    }
}

void al::EffectKeeper::tryDeleteEffect(const char* effectName)
{
    s32 i = 0;
    if (mEffectNum > 0) {
        while (!al::isEqualString(effectName, mEffects[i]->mName)) {
            i++;
            if (mEffectNum <= i) return;
        }
        al::Effect* effects = mEffects[i];
        if (effects) effects->tryDelete();
    }
}

void al::setEffectMaterialCode(al::IUseEffectKeeper* user, const char* materialCode)
{
    al::EffectKeeper* effectKeeper = user->getEffectKeeper();
    if (!al::isEqualString(effectKeeper->mMaterialCode, materialCode)) {
        effectKeeper->mMaterialCode = materialCode;
        for (s32 i = 0; effectKeeper->mEffectNum > i; i++) {
            effectKeeper->mEffects[i]->setMaterialCode(effectKeeper->mMaterialCode, effectKeeper->mIsInWater);
        }
    }
}

void al::EffectKeeper::killAll()
{
    for (s32 i = 0; mEffectNum > i; i++) {
        mEffects[i]->kill();
    }
}

void al::tryKillEmitterAndParticleAll(al::IUseEffectKeeper* user)
{
    al::EffectKeeper* effectKeeper = user->getEffectKeeper();
    for (s32 i = 0; effectKeeper->mEffectNum > i; i++) {
        effectKeeper->mEffects[i]->deleteEmitters();
    }
}

al::EffectKeeper::EffectKeeper(al::EffectSystem* effectSystem, const char* name, sead::Vector3f* transPtr, sead::Matrix34f* mtx)
{
    s32 effectNum;
    mEffectNum = 0;
    mName = name;
    mEffects = NULL;
    mMaterialCode = "";
    mIsNeedUpdate = false;
    mIsInWater = false;
    al::EffectObjectInfo* effectObjectInfo = effectSystem->tryFindObjectInfo(name);
    if (effectObjectInfo) {
        effectNum = effectObjectInfo->mEffectNum;
        mEffectNum = effectNum;
    } else {
        effectNum = mEffectNum;
    }
    mEffects = (al::Effect**)operator new[](effectNum << 2);
    for (s32 i = 0; mEffectNum > i; i++) {
        al::EffectInfo* effectInfo = &effectObjectInfo->mEffectInfos[i];
        mEffects[i] = new al::Effect(effectSystem, effectInfo, transPtr, mtx);
    }
}

bool al::ShadowKeeper::isExistShadow()
{
    return mShadowNum > 0 ? 1 : 0;
}

void al::updateShadow(al::LiveActor* actor)
{
    actor->mShadowKeeper->update();
}

void al::ShadowKeeper::update()
{
    s32 i = 0;
    s32 shadowNum = mShadowNum;
    s32 function = data_003A98A0;
    s32 adjust = data_003A98A4;
    if (shadowNum != 0) {
        do {
            s32 maxShadowNum = mMaxShadowNum;
            s32 index = mFirstIndex + i;
            if (maxShadowNum <= index) index -= maxShadowNum;
            s32 shadow = (s32)((u8*)mShadows[index] + (adjust >> 1));
            ((void (*)(s32, s32))((adjust & 1) == 0 ? function : field<s32>(field<s32>(shadow, 0x0), function)))(shadow, shadow);
            i++;
        } while (this != this || i != shadowNum);
    }
}

void al::ShadowKeeper::init(al::LiveActor* actor, const al::ActorInitInfo& info, const al::ByamlIter& iter)
{
    s32 b390;
    sead::Vector3f vector;
    s32 b368[10];
    const char* b340;
    const char* b33c;
    s32 b338[175];
    s32 b7c[1];
    const char* b6c;
    s32 v33;
    sead::Matrix34f* matrix34f2;
    al::ShadowMask* shadowMask;
    al::ShadowMask* shadowMask2;
    al::ShadowMask** shadows2;
    al::ShadowMask** shadows3;
    al::ShadowMask** shadows4;
    al::ShadowMask* r0_84;
    if (!((al::ByamlIter&)iter).isExistKey("DontUseShadow")) {
        al::ByamlIter byamlIter4;
        ((al::ByamlIter&)iter).tryGetIterByKey(&byamlIter4, "Shadows");
        if (!byamlIter4.isValid()) {
            void* p = allocFromHeap(16, NULL, 4);
            if (p) {
                mShadows = (al::ShadowMask**)p;
                mShadowNum = 0;
                mMaxShadowNum = 4;
                mFirstIndex = 0;
            }
            return;
        }
        s32 size = byamlIter4.getSize();
        if (size > 0) {
            void* p2 = allocFromHeap(size << 2, NULL, 4);
            if (p2) {
                mShadows = (al::ShadowMask**)p2;
                mShadowNum = 0;
                mMaxShadowNum = size;
                mFirstIndex = 0;
            }
        }
        for (s32 i = 0; i < size; i++) {
            al::ByamlIter byamlIter5;
            byamlIter4.tryGetIterByIndex(&byamlIter5, i);
            vector.x = 0.0f;
            vector.y = 0.0f;
            vector.z = 0.0f;
            field<f32>(b368, 0x0) = 0.0f;
            field<f32>(b368, 0x4) = 0.0f;
            field<f32>(b368, 0x8) = 0.0f;
            field<f32>(b368, 0xC) = 0.0f;
            field<f32>(b368, 0x10) = 0.0f;
            field<f32>(b368, 0x14) = 0.0f;
            field<f32>(b368, 0x18) = 0.0f;
            field<s32>(b368, 0x20) = 0;
            b338[2] = 128;
            field<s32>(b368, 0x1C) = 0;
            b338[1] = (s32)&b338[3];
            field<s32>(b368, 0x24) = 0;
            b33c = NULL;
            field<u8>(b338, 0x8B) = 0;
            b338[0] = (s32)data_003DA224;
            ((sead::BufferedSafeString*)b338)->copy(sEmptyString);
            b338[0] = (s32)data_003D9CBC;
            b338[36] = (s32)&b338[38];
            b338[37] = 128;
            field<u8>(b338[36], 0x7F) = 0;
            b338[35] = (s32)data_003DA224;
            ((sead::BufferedSafeString*)&b338[35])->copy(sEmptyString);
            b338[35] = (s32)data_003D9CBC;
            b338[70] = (s32)data_003DA510;
            b338[71] = (s32)&b338[73];
            b338[72] = 128;
            field<u8>(b338, 0x1A3) = 0;
            b338[70] = (s32)data_003DA224;
            ((sead::BufferedSafeString*)&b338[70])->copy(sEmptyString);
            b338[70] = (s32)data_003D9CBC;
            b338[105] = (s32)data_003DA510;
            b338[106] = (s32)&b338[108];
            b338[107] = 128;
            field<u8>(b338, 0x22F) = 0;
            b338[105] = (s32)data_003DA224;
            ((sead::BufferedSafeString*)&b338[105])->copy(sEmptyString);
            b338[105] = (s32)data_003D9CBC;
            b338[141] = (s32)&b338[143];
            b338[142] = 128;
            b338[140] = (s32)data_003DA510;
            field<u8>(b338[141], 0x7F) = 0;
            b338[140] = (s32)data_003DA224;
            if ((s32)&b338[140] != (s32)&sEmptyString) {
                field<u8>(b338[141], 0x0) = 0;
                s32 v10 = b338[141];
                vcall<void>((&b338[140]), 0x8);
                s32 v13 = sead::SafeString::calcLength((const char*)b338[141]);
                s32 v14 = sEmptyString.calcLength();
                s32 v15 = b338[142];
                if (v15 <= v14) v14 = v15 - 1;
                if (v14 > 0) {
                    memcpy((void*)v10, (void*)sEmptyString.cstr(), v14);
                    s32 v18 = v14;
                    if (v18 > v13) field<u8>(v10, v18) = 0;
                }
            }
            s32 j = 0;
            b338[140] = (s32)data_003D9CBC;
            field<u8>(b7c, 0x0) = j;
            field<u8>(b7c, 0x1) = j;
            b340 = "\211\145\203\173\203\212\203\205\201\133\203\200" /* 影ボリューム */;
            byamlIter5.tryGetStringByKey(&b340, "ExecCategory");
            byamlIter5.tryGetStringByKey((const char**)((s32)b368 + 0x1C), "Name");
            byamlIter5.tryGetStringByKey((const char**)((s32)b368 + 32), "ActorJointName");
            byamlIter5.tryGetStringByKey((const char**)((s32)b368 + 0x24), "VanishingPointShadowName");
            byamlIter5.tryGetStringByKey(&b33c, "ModelArcName");
            field<u8>(b7c, 0x1) = byamlIter5.isExistKey("UseActorTransRef");
            b6c = "NULL";
            if (!byamlIter5.tryGetStringByKey(&b6c, "TypeName")) {
                b390 = j;
                byamlIter5.tryGetIntByKey(&b390, "Type");
                v33 = b390;
            } else {
                const char* p3 = b6c;
                while (!al::isEqualString(p3, (const char*)data_003EF648[j])) {
                    j++;
                    if (j >= 0xA) {
                        j = 0;
                        break;
                    }
                }
                v33 = j;
            }
            al::ByamlIter byamlIter3;
            al::ByamlIter byamlIter2;
            al::ByamlIter byamlIter;
            if (byamlIter5.tryGetIterByKey(&byamlIter3, "Offset")) {
                byamlIter3.tryGetFloatByKey((f32*)&vector, "X");
                byamlIter3.tryGetFloatByKey(&vector.y, "Y");
                byamlIter3.tryGetFloatByKey(&vector.z, "Z");
            }
            if (byamlIter5.tryGetIterByKey(&byamlIter2, "RotateOffset")) {
                byamlIter2.tryGetFloatByKey((f32*)b368, "X");
                byamlIter2.tryGetFloatByKey((f32*)((s32)b368 + 4), "Y");
                byamlIter2.tryGetFloatByKey((f32*)((s32)b368 + 8), "Z");
            }
            if (byamlIter5.tryGetIterByKey(&byamlIter, "Size")) {
                byamlIter.tryGetFloatByKey((f32*)((s32)b368 + 0xC), "X");
                byamlIter.tryGetFloatByKey((f32*)((s32)b368 + 16), "Y");
                byamlIter.tryGetFloatByKey((f32*)((s32)b368 + 0x14), "Z");
            }
            byamlIter5.tryGetFloatByKey((f32*)((s32)b368 + 0x18), "ShadowOffset");
            sead::Matrix34f* matrix34f = NULL;
            sead::Vector3f* vector3f = (sead::Vector3f*)matrix34f;
            sead::Vector3f* vector3f2 = al::getScalePtr(actor);
            if (field<u8>(b7c, 0x1) == 0) {
                const char* p4 = (const char*)field<s32>(b368, 0x20);
                if (!p4) {
                    if (!actor->getBaseMtx()) goto L29F;
                    matrix34f2 = actor->getBaseMtx();
                } else {
                    matrix34f2 = al::getJointMtxPtr(actor, p4);
                }
                matrix34f = matrix34f2;
                goto L2A2;
            }
        L29F:;
            vector3f = al::getTransPtr(actor);
        L2A2:;
            s32 v63 = v33;
            if (v63 != 1 && v63 != 2) {
                if (v63 == 3) {
                    shadowMask = al::createShadowMaskCone((const char*)field<s32>(b368, 0x1C), info, (sead::Vector3f*)((s32)b368 + 0xC), matrix34f, field<f32>(b368, 0x18), vector3f, vector3f2, &vector, (sead::Vector3f*)b368);
                } else {
                    if (v63 == 4) {
                        shadowMask2 = al::createShadowMaskPyramid((const char*)field<s32>(b368, 0x1C), info, (sead::Vector3f*)((s32)b368 + 0xC), matrix34f, field<f32>(b368, 0x18), vector3f, vector3f2, &vector, (sead::Vector3f*)b368);
                    } else if (v63 == 5) {
                        shadowMask2 = al::createShadowMaskSphere((const char*)field<s32>(b368, 0x1C), info, (sead::Vector3f*)((s32)b368 + 0xC), matrix34f, field<f32>(b368, 0x18), vector3f, vector3f2, &vector, (sead::Vector3f*)b368);
                    } else if (v63 == 6) {
                        shadowMask2 = al::createShadowMaskCylinder((const char*)field<s32>(b368, 0x1C), info, (sead::Vector3f*)((s32)b368 + 0xC), matrix34f, field<f32>(b368, 0x18), vector3f, vector3f2, &vector, (sead::Vector3f*)b368);
                    } else if (v63 == 7) {
                        shadowMask2 = al::createShadowMaskCube((const char*)field<s32>(b368, 0x1C), info, matrix34f, vector3f, field<f32>(b368, 0xC), field<f32>(b368, 0x14), field<f32>(b368, 0x10), field<f32>(b368, 0x18), vector3f2, &vector, (sead::Vector3f*)b368);
                    } else if (v63 == 8) {
                        shadowMask2 = al::createShadowMaskBlock((const char*)field<s32>(b368, 0x1C), info, (sead::Vector3f*)((s32)b368 + 0xC), matrix34f, field<f32>(b368, 0x18), vector3f, vector3f2, &vector, (sead::Vector3f*)b368);
                    } else {
                        if (v63 != 9) goto L323;
                        shadowMask2 = al::createShadowMaskModel((const char*)field<s32>(b368, 0x1C), info, b33c, (sead::Vector3f*)((s32)b368 + 0xC), field<f32>(b368, 0x18), matrix34f, vector3f, vector3f2, &vector, (sead::Vector3f*)b368);
                    }
                    shadowMask = shadowMask2;
                }
                if (shadowMask) {
                    field<s32>(shadowMask, 0x74) = field<s32>(b368, 0x24);
                    vcall<void>(shadowMask, 0x60, (s32)&info, (s32)b340);
                    s32 shadowNum = mShadowNum;
                    s32 maxShadowNum = mMaxShadowNum;
                    if (maxShadowNum > shadowNum) {
                        mShadowNum = shadowNum + 1;
                        s32 v73 = shadowNum + mFirstIndex;
                        al::ShadowMask** shadows = mShadows;
                        if (maxShadowNum <= v73) v73 -= maxShadowNum;
                        shadows[v73] = shadowMask;
                    }
                }
            }
        L323:;
        }
        s32 shadowNum2 = mShadowNum;
        for (s32 k = 0; k < shadowNum2; k++) {
            s32 shadowNum3 = mShadowNum;
            if ((u32)shadowNum3 <= (u32)k) {
                shadows2 = mShadows;
            } else {
                s32 maxShadowNum2 = mMaxShadowNum;
                s32 v74 = mFirstIndex + k;
                if (maxShadowNum2 <= v74) v74 -= maxShadowNum2;
                shadows2 = &mShadows[v74];
            }
            al::ShadowMask* shadows22 = *shadows2;
            const char* p5 = (const char*)field<s32>(shadows22, 0x74);
            if (p5) {
                s32 m = 0;
                if (shadowNum3 > 0) {
                    for (;;) {
                        if ((u32)mShadowNum <= (u32)m) {
                            shadows3 = mShadows;
                        } else {
                            s32 maxShadowNum3 = mMaxShadowNum;
                            s32 v75 = mFirstIndex + m;
                            if (maxShadowNum3 <= v75) v75 -= maxShadowNum3;
                            shadows3 = &mShadows[v75];
                        }
                        if (al::isEqualString((*shadows3)->mShadowName, p5)) break;
                        m++;
                        if (m >= shadowNum3) goto L39A;
                    }
                    if ((u32)mShadowNum <= (u32)m) {
                        shadows4 = mShadows;
                    } else {
                        s32 maxShadowNum4 = mMaxShadowNum;
                        al::ShadowMask** shadows5 = mShadows;
                        s32 v77 = mFirstIndex + m;
                        if (maxShadowNum4 <= v77) v77 -= maxShadowNum4;
                        shadows4 = &shadows5[v77];
                    }
                    r0_84 = *shadows4;
                    goto L39B;
                }
            L39A:;
                r0_84 = NULL;
            L39B:;
                field<s32>(shadows22, 0x78) = (s32)r0_84;
            }
        }
    }
}

void al::hideShadowKeeper(al::LiveActor* actor)
{
    al::ShadowKeeper* shadowKeeper = actor->mShadowKeeper;
    if (!shadowKeeper->mIsHidden) {
        s32 shadowNum = shadowKeeper->mShadowNum;
        s32 i = 0;
        s32 function = data_003A9898;
        s32 adjust = data_003A989C;
        if (shadowNum != 0) {
            do {
                s32 maxShadowNum = shadowKeeper->mMaxShadowNum;
                s32 index = shadowKeeper->mFirstIndex + i;
                al::ShadowMask** shadows = shadowKeeper->mShadows;
                if (maxShadowNum <= index) index -= maxShadowNum;
                s32 shadow = (s32)((u8*)shadows[index] + (adjust >> 1));
                ((void (*)(s32, s32))((adjust & 1) == 0 ? function : field<s32>(field<s32>(shadow, 0x0), function)))(shadow, shadow);
                i++;
            } while (shadowKeeper != shadowKeeper || i != shadowNum);
        }
        shadowKeeper->mIsHidden = true;
    }
}

void al::ShadowKeeper::show()
{
    if (mIsHidden) {
        s32 shadowNum = mShadowNum;
        s32 i = 0;
        s32 adjust = data_003A9894;
        s32 function = data_003A9890;
        if (shadowNum != 0) {
            do {
                s32 maxShadowNum = mMaxShadowNum;
                s32 index = mFirstIndex + i;
                if (maxShadowNum <= index) index -= maxShadowNum;
                s32 shadow = (s32)((u8*)mShadows[index] + (adjust >> 1));
                ((void (*)(s32, s32))((adjust & 1) == 0 ? function : field<s32>(field<s32>(shadow, 0x0), function)))(shadow, shadow);
                i++;
            } while (this != this || i != shadowNum);
        }
        s32 shadowNum2 = mShadowNum;
        s32 j = 0;
        if (shadowNum2 != 0) {
            do {
                s32 maxShadowNum2 = mMaxShadowNum;
                s32 index2 = mFirstIndex + j;
                if (maxShadowNum2 <= index2) index2 -= maxShadowNum2;
                al::ShadowMask* shadows = mShadows[index2];
                vcall<void>(shadows, 0x68);
                shadowNum2 = mShadowNum;
                j++;
            } while (this != this || j != shadowNum2);
        }
        s32 k = 0;
        if (shadowNum2 != 0) {
            do {
                s32 maxShadowNum3 = mMaxShadowNum;
                s32 index3 = mFirstIndex + k;
                if (maxShadowNum3 <= index3) index3 -= maxShadowNum3;
                al::ShadowMask* shadows2 = mShadows[index3];
                vcall<void>(shadows2, 0x68);
                s32 maxShadowNum4 = mMaxShadowNum;
                al::ShadowMask** shadows3 = mShadows;
                s32 index4 = mFirstIndex + k;
                s32 wrappedIndex = maxShadowNum4 <= index4 ? index4 - maxShadowNum4 : index4;
                if (shadows3[wrappedIndex]->mPoseKeeper) {
                    if (maxShadowNum4 <= index4) index4 -= maxShadowNum4;
                    alLiveActorFunction::calcAnimDirect(shadows3[index4]);
                }
                k++;
            } while (this != this || k != mShadowNum);
        }
        mIsHidden = false;
    }
}

al::ShadowKeeper::ShadowKeeper()
{
    mShadows = NULL;
    mMaxShadowNum = 0;
    mFirstIndex = 0;
    mShadowNum = 0;
    mIsHidden = true;
}

void al::ClippingDirector::registerActor(al::LiveActor* actor, s32 viewId)
{
    u8* viewFlag;
    al::ViewGroup* group;
    al::ClippingActorInfo* clippingActorInfo = mActorHolder->registerActor(actor);
    clippingActorInfo->mViewId = viewId;
    al::ViewGroupHolder* viewGroupHolder = mViewGroupHolder;
    if (viewId >= 0) {
        s32 groupNum = viewGroupHolder->mGroupNum;
        s32 i = 0;
        if (groupNum > 0) {
            al::ViewGroup** groups = viewGroupHolder->mGroups;
            for (;;) {
                group = groups[i];
                if (group->mViewId == viewId) break;
                i++;
                if (groupNum <= i) goto L21;
            }
            viewFlag = &group->mViewFlag;
            goto L1C;
        }
    L21:;
        void* newGroup = operator new(8);
        if (newGroup) {
            field<s32>(newGroup, 0x0) = -1;
            field<u8>(newGroup, 0x4) = 0;
            field<u8>(newGroup, 0x5) = 0;
        }
        field<s32>(newGroup, 0x0) = viewId;
        clippingActorInfo->mViewFlag = (u8*)((u8*)newGroup + 0x4);
        viewGroupHolder->mGroups[viewGroupHolder->mGroupNum] = (al::ViewGroup*)newGroup;
        viewGroupHolder->mGroupNum++;
        return;
    }
    viewFlag = &viewGroupHolder->mDefaultGroup->mViewFlag;
L1C:;
    clippingActorInfo->mViewFlag = viewFlag;
}

void al::ActionBgmCtrl::startAction(const char* actionName)
{
    mActionName = actionName;
    s32 i = 0;
    if (mInfoNum > 0) {
        do {
            s32 v = i * 3;
            i++;
            field<u8>(mInfos, v * 8 + 0x15) = 0;
        } while (mInfoNum > i);
    }
    for (s32 j = 0; mInfoNum > j; j++) {
        al::ActionBgmInfo* actionBgmInfo = &mInfos[j];
        if (al::isEqualString(mActionName, actionBgmInfo->mActionName)) actionBgmInfo->mIsActive = true;
    }
}

void al::ActionBgmCtrl::update(f32 frame, f32 frameRate)
{
    for (s32 i = 0; mInfoNum > i; i++) {
        al::ActionBgmInfo* actionBgmInfo = &mInfos[i];
        if (actionBgmInfo->mIsActive && !actionBgmInfo->mIsDone && alAnimFunction::checkPass(frame, frameRate, (f32)actionBgmInfo->mStartFrame)) {
            if (actionBgmInfo->mBgmName) {
                if (!actionBgmInfo->mIsPlayLineStar) {
                    al::BgmDirector* bgmDirector = rp::getStageBgmCtrl();
                    bgmDirector->startBgm(actionBgmInfo->mBgmName);
                } else {
                    al::BgmDirector* bgmDirector2 = rp::getStageBgmCtrl();
                    bgmDirector2->startLineStarBgm(actionBgmInfo->mBgmName);
                }
            }
            if (actionBgmInfo->mIsBgmStop) {
                al::BgmDirector* bgmDirector3 = rp::getStageBgmCtrl();
                bgmDirector3->stopBgm(actionBgmInfo->mBgmFadeStep);
            }
            actionBgmInfo->mIsDone = true;
        }
    }
}

al::ActionBgmCtrl* al::ActionBgmCtrl::tryCreate(al::LiveActor* actor)
{
    al::ModelKeeper* modelKeeper = actor->mModelKeeper;
    if (modelKeeper) {
        modelKeeper = (al::ModelKeeper*)al::isExistAnimResourceYaml(actor, data_003F11E0, NULL);
        if (modelKeeper) {
            modelKeeper = (al::ModelKeeper*)operator new(0xC);
            if (modelKeeper) {
                al::ModelKeeper* bgmCtrl = modelKeeper;
                bgmCtrl->mModelCtr = NULL;
                bgmCtrl->mModelName = NULL;
                field<s32>(bgmCtrl, 0x8) = 0;
                al::ByamlIter infosIter(al::getAnimResourceYaml(actor, data_003F11E0, NULL));
                s32 size = infosIter.getSize();
                bgmCtrl->mModelName = (const char*)size;
                void* infos = operator new[](size * 0x18);
                if (infos) constructArray(infos, (void*)&construct<al::ActionBgmInfo>, 0x18, size);
                field<s32>(bgmCtrl, 0x8) = (s32)infos;
                for (s32 i = 0; (s32)bgmCtrl->mModelName > i; i++) {
                    al::ByamlIter infoIter;
                    infosIter.tryGetIterByIndex(&infoIter, i);
                    const char**info = (const char**)(field<s32>(bgmCtrl, 0x8) + i * 0x18);
                    infoIter.tryGetStringByKey(info, "ActionName");
                    infoIter.tryGetIntByKey((s32*)&info[1], "StartFrame");
                    infoIter.tryGetStringByKey(&info[2], "BgmName");
                    infoIter.tryGetBoolByKey((bool*)&info[3], "IsBgmStop");
                    infoIter.tryGetIntByKey((s32*)&info[4], "BgmFadeStep");
                    infoIter.tryGetBoolByKey((bool*)&info[5], "IsPlayLineStar");
                }
                return (al::ActionBgmCtrl*)bgmCtrl;
            }
        }
    }
    return (al::ActionBgmCtrl*)modelKeeper;
}

void al::AnimPlayerMat::init(S_001C34A0_* resModel, nw::os::IAllocator* allocator)
{
    s32 b38[5];
    void* animRes;
    s32 animNum = al::getMatAnimNum(resModel);
    al::AnimResourceTable* table = new al::AnimResourceTable(animNum);
    s32 resIndex = 0;
    mResourceTable = table;
    for (;;) {
        S_001C34A0__98_0* s_001C34A0__98_0 = resModel->unk98->unk0;
        if (s_001C34A0__98_0->unk6C <= resIndex) break;
        s32 dictOffset = field<s32>(s_001C34A0__98_0, 0x70);
        s32 dict = (s32)(dictOffset != 0 ? (u8*)s_001C34A0__98_0 + dictOffset + 0x70 : NULL);
        if (dict == 0) {
            animRes = NULL;
        } else {
            s32 node = dict + (resIndex << 4);
            s32 animOffset = field<s32>(node, 0x28);
            animRes = animOffset != 0 ? (void*)(animOffset + node + 0x28) : NULL;
        }
        const char* name = (const char*)((u8*)animRes + 0x8);
        s32 nameOffset = field<s32>(animRes, 0x8);
        if (nameOffset != 0) name = &name[nameOffset];
        if (nameOffset == 0) name = NULL;
        bool isMcl = al::isEqualSubString(name, ".cmcla");
        if (!isMcl) {
            s32 nameOffset2 = field<s32>(animRes, 0x8);
            const char* name2 = (const char*)((u8*)animRes + 0x8);
            if (nameOffset2 != 0) name2 = &name2[nameOffset2];
            if (nameOffset2 == 0) name2 = NULL;
            bool isMtp = al::isEqualSubString(name2, ".cmtpa");
            if (!isMtp) {
                s32 nameOffset3 = field<s32>(animRes, 0x8);
                const char* name3 = (const char*)((u8*)animRes + 0x8);
                if (nameOffset3 != 0) name3 = &name3[nameOffset3];
                const char* p7 = ".cmtsa";
                if (nameOffset3 == 0) name3 = NULL;
                bool isMts = al::isEqualSubString(name3, p7);
                if (!isMts) {
                    s32 nameOffset4 = field<s32>(animRes, 0x8);
                    s32 namePos = (s32)((u8*)animRes + 0x8);
                    if (nameOffset4 != 0) p7 = (const char*)(nameOffset4 + namePos);
                    al::AnimResourceTable* resourceTable = mResourceTable;
                    if (nameOffset4 == 0) p7 = NULL;
                    resourceTable->add(p7, animRes);
                }
            }
        }
        resIndex++;
    }
    nw::gfx::AnimGroup* animGroup = mGfxModel->mMaterialAnimGroup;
    field<s32>(this, 0x2C) = (s32)al::createEmptyResAnim(allocator, "MaterialAnimation");
    s32 ptrNumMax = mAnims.mPtrNumMax;
    for (s32 i = 0; i < ptrNumMax; i++) {
        nw::gfx::AnimEvaluator* anim = NULL;
        field<s32>(b38, 0x0) = (s32)anim;
        field<s32>(b38, 0x4) = 64;
        field<s32>(b38, 0x8) = 64;
        field<u8>(b38, 0xC) = (s32)anim;
        field<s32>(b38, 0x0) = field<s32>(this, 0x2C);
        field<s32>(b38, 0x4) = animGroup->mResAnimGroup->mMemberNum;
        nw::gfx::AnimEvaluator* animEvaluator2 = (nw::gfx::AnimEvaluator*)vcall<s32>(allocator, 0x8, 0x74, 4);
        if (animEvaluator2) {
            new (animEvaluator2) nw::gfx::AnimEvaluator(allocator);
            anim = animEvaluator2;
            anim->initialize((nw::anim::ResAnim**)b38, field<s32>(b38, 0x4), field<s32>(b38, 0x8), field<s8>(b38, 0xC));
        }
        s32 ptrNum = mAnims.mPtrNum;
        if (ptrNum < mAnims.mPtrNumMax) {
            mAnims.mPtrs[ptrNum] = anim;
            mAnims.mPtrNum++;
        }
        anim->tryBind(animGroup);
    }
}

void al::AnimPlayerMat::calcAnim()
{
    if (!mIsUpdated) {
        for (s32 i = 0; mAnims.mPtrNum > i; i++) {
            nw::gfx::Model* gfxModel = mGfxModel;
            nw::gfx::AnimBinding* animBinding = gfxModel->mAnimBinding;
            if (animBinding->mAnimObjectsBegin[gfxModel->mMaterialAnimGroupIndex * animBinding->mMaxAnimObjectNumPerGroup + i]) {
                void* anim = (u32)mAnims.mPtrNum > (u32)i ? mAnims.mPtrs[i] : NULL;
                vcall<void>(anim, 0x14);
            }
        }
    }
}

al::AnimPlayerMat* al::AnimPlayerMat::tryCreate(S_001C34A0_* resModel, nw::gfx::Model* gfxModel, nw::os::IAllocator* allocator)
{
    void* player;
    void* result;
    if (al::getMatAnimNum(resModel) <= 0) {
        result = NULL;
    } else {
        void* newPlayer = operator new(0x30);
        if (!newPlayer) {
            player = NULL;
        } else {
            new (newPlayer) al::AnimPlayerBase();
            player = newPlayer;
            field<s32>(player, 0x0) = (s32)data_003D6258;
            field<s32>(player, 0xC) = (s32)gfxModel;
            field<s32>(player, 0x10) = 0;
            field<s32>(player, 0x14) = 0;
            field<s32>(player, 0x18) = 0;
            ((sead::PtrArrayImpl*)((u8*)player + 0x10))->setBuffer(4, (u8*)player + 0x1C);
            field<s32>(player, 0x2C) = 0;
        }
        ((al::AnimPlayerMat*)player)->init(resModel, allocator);
        result = player;
    }
    return (al::AnimPlayerMat*)result;
}

al::AnimPlayerSimple* al::tryCreateMclAnimPlayer(S_001C34A0_* resModel, nw::gfx::Model* gfxModel, nw::os::IAllocator* allocator)
{
    void* result;
    void* player;
    s32 animNum = 0;
    s32 zero_ = animNum;
    s32 resIndex = animNum;
    for (;;) {
        S_001C34A0__98_0* s_001C34A0__98_0 = resModel->unk98->unk0;
        if (resIndex >= s_001C34A0__98_0->unk6C) break;
        s32 dictOffset = field<s32>(s_001C34A0__98_0, 0x70);
        s32 animRes = (s32)(dictOffset != 0 ? (u8*)s_001C34A0__98_0 + dictOffset + 0x70 : (u8*)(void*)zero_);
        if (animRes != 0) {
            s32 node = animRes + (resIndex << 4);
            s32 animOffset = field<s32>(node, 0x28);
            animRes = animOffset == 0 ? zero_ : node + animOffset + 0x28;
        }
        s32 nameOffset = field<s32>(animRes, 0x8);
        const char* name = (const char*)(animRes + 8);
        if (nameOffset != 0) name = &name[nameOffset];
        if (nameOffset == 0) name = (const char*)zero_;
        bool isMcl = al::isEqualSubString(name, ".cmcla");
        if (isMcl) animNum++;
        resIndex++;
    }
    if (animNum <= 0) {
        result = NULL;
    } else {
        void* newPlayer = operator new(0x1C);
        if (!newPlayer) {
            player = NULL;
        } else {
            new (newPlayer) al::AnimPlayerSimple(gfxModel);
            player = newPlayer;
            field<s32>(newPlayer, 0x0) = (s32)data_003D6264;
        }
        vcall<void>(player, 0x4, (s32)resModel, (s32)allocator);
        result = player;
    }
    return (al::AnimPlayerSimple*)result;
}

al::AnimPlayerSimple* al::tryCreateMtpAnimPlayer(S_001C34A0_* resModel, nw::gfx::Model* gfxModel, nw::os::IAllocator* allocator)
{
    void* result;
    void* player;
    s32 animNum = 0;
    s32 zero_ = animNum;
    s32 resIndex = animNum;
    for (;;) {
        S_001C34A0__98_0* s_001C34A0__98_0 = resModel->unk98->unk0;
        if (resIndex >= s_001C34A0__98_0->unk6C) break;
        s32 dictOffset = field<s32>(s_001C34A0__98_0, 0x70);
        s32 animRes = (s32)(dictOffset != 0 ? (u8*)s_001C34A0__98_0 + dictOffset + 0x70 : (u8*)(void*)zero_);
        if (animRes != 0) {
            s32 node = animRes + (resIndex << 4);
            s32 animOffset = field<s32>(node, 0x28);
            animRes = animOffset == 0 ? zero_ : node + animOffset + 0x28;
        }
        s32 nameOffset = field<s32>(animRes, 0x8);
        const char* name = (const char*)(animRes + 8);
        if (nameOffset != 0) name = &name[nameOffset];
        if (nameOffset == 0) name = (const char*)zero_;
        bool isMtp = al::isEqualSubString(name, ".cmtpa");
        if (isMtp) animNum++;
        resIndex++;
    }
    if (animNum <= 0) {
        result = NULL;
    } else {
        void* newPlayer = operator new(0x1C);
        if (!newPlayer) {
            player = NULL;
        } else {
            new (newPlayer) al::AnimPlayerSimple(gfxModel);
            player = newPlayer;
            field<s32>(newPlayer, 0x0) = (s32)data_003D6278;
        }
        vcall<void>(player, 0x4, (s32)resModel, (s32)allocator);
        result = player;
    }
    return (al::AnimPlayerSimple*)result;
}

al::AnimPlayerSimple* al::tryCreateMtsAnimPlayer(S_001C34A0_* resModel, nw::gfx::Model* gfxModel, nw::os::IAllocator* allocator)
{
    void* result;
    void* player;
    s32 animNum = 0;
    s32 zero_ = animNum;
    s32 resIndex = animNum;
    for (;;) {
        S_001C34A0__98_0* s_001C34A0__98_0 = resModel->unk98->unk0;
        if (resIndex >= s_001C34A0__98_0->unk6C) break;
        s32 dictOffset = field<s32>(s_001C34A0__98_0, 0x70);
        s32 animRes = (s32)(dictOffset != 0 ? (u8*)s_001C34A0__98_0 + dictOffset + 0x70 : (u8*)(void*)zero_);
        if (animRes != 0) {
            s32 node = animRes + (resIndex << 4);
            s32 animOffset = field<s32>(node, 0x28);
            animRes = animOffset == 0 ? zero_ : node + animOffset + 0x28;
        }
        s32 nameOffset = field<s32>(animRes, 0x8);
        const char* name = (const char*)(animRes + 8);
        if (nameOffset != 0) name = &name[nameOffset];
        if (nameOffset == 0) name = (const char*)zero_;
        bool isMts = al::isEqualSubString(name, ".cmtsa");
        if (isMts) animNum++;
        resIndex++;
    }
    if (animNum <= 0) {
        result = NULL;
    } else {
        void* newPlayer = operator new(0x1C);
        if (!newPlayer) {
            player = NULL;
        } else {
            new (newPlayer) al::AnimPlayerSimple(gfxModel);
            player = newPlayer;
            field<s32>(newPlayer, 0x0) = (s32)data_003D628C;
        }
        vcall<void>(player, 0x4, (s32)resModel, (s32)allocator);
        result = player;
    }
    return (al::AnimPlayerSimple*)result;
}

al::AnimPlayerSimple* al::tryCreateVisAnimPlayer(S_001C34A0_* resModel, nw::gfx::Model* gfxModel, nw::os::IAllocator* allocator)
{
    void* player;
    void* result;
    if (field<s32>(resModel->unk98->unk0, 0x74) <= 0) {
        result = NULL;
    } else {
        void* newPlayer = operator new(0x1C);
        if (!newPlayer) {
            player = NULL;
        } else {
            new (newPlayer) al::AnimPlayerSimple(gfxModel);
            player = newPlayer;
            field<s32>(newPlayer, 0x0) = (s32)data_003D62AC;
        }
        vcall<void>(player, 0x4, (s32)resModel, (s32)allocator);
        result = player;
    }
    return (al::AnimPlayerSimple*)result;
}

void al::EffectEmitter::releaseIfDead()
{
    nw::eft::Handle* handle = mHandle;
    nw::eft::EmitterSet* emitterSet = handle->mEmitterSet;
    if (emitterSet && handle->mEmitterSetId == emitterSet->mId) handle->mEmitterSet = NULL;
}

void al::KeyPoseKeeper::init(const al::ActorInitInfo& info)
{
    mKeyPoseNum = al::calcLinkChildNum(info) + 1;
    al::tryGetArg3((s32*)&mMoveType, info);
    s32 keyPoseNum = mKeyPoseNum;
    al::KeyPose* keyPoses = (al::KeyPose*)operator new[](keyPoseNum * sizeof(al::KeyPose));
    if (keyPoses != NULL) constructArray(keyPoses, (void*)&construct<al::KeyPose>, sizeof(al::KeyPose), keyPoseNum);
    mKeyPoses = keyPoses;
    keyPoses[0].init(*info.mPlacementInfo);
    for (s32 i = 0; i < mKeyPoseNum - 1; i++) {
        al::ByamlIter linkIter;
        al::getLinksInfoByIndex(&linkIter, info, i);
        mKeyPoses[i + 1].init(linkIter);
    }
}

void al::KeyPoseKeeper::next()
{
    s32 nextIndex3;
    s32 nextIndex;
    s32 nextIndex2;
    KeyPoseMoveType moveType = mMoveType;
    if (moveType == cKeyPoseMoveType_Loop) {
        s32 currentIndex = mCurrentIndex;
        if (!mIsForward) {
            nextIndex = currentIndex - 1;
            if (nextIndex < 0) nextIndex = mKeyPoseNum - 1;
        } else {
            nextIndex = currentIndex + 1;
            if (mKeyPoseNum <= nextIndex) nextIndex = 0;
        }
        mCurrentIndex = nextIndex;
    } else {
        if (moveType == cKeyPoseMoveType_Turn) {
            bool isForward = mIsForward;
            s32 currentIndex2 = mCurrentIndex;
            if (!isForward) {
                nextIndex2 = currentIndex2 - 1;
                if (nextIndex2 < 0) nextIndex2 = mKeyPoseNum - 1;
            } else {
                nextIndex2 = currentIndex2 + 1;
                if (mKeyPoseNum <= nextIndex2) nextIndex2 = 0;
            }
            mCurrentIndex = nextIndex2;
            if (!isForward) {
                if ((s32)((u32)(nextIndex2 - 1) >> 0x1F) == 0) return;
            } else if (mKeyPoseNum > nextIndex2 + 1) {
                return;
            }
            mIsForward = !isForward ? 1 : 0;
            return;
        }
        if (moveType == cKeyPoseMoveType_Stop) {
            bool isForward2 = mIsForward;
            s32 currentIndex3 = mCurrentIndex;
            if (!isForward2) {
                nextIndex3 = currentIndex3 - 1;
                if (nextIndex3 < 0) nextIndex3 = mKeyPoseNum - 1;
            } else {
                nextIndex3 = currentIndex3 + 1;
                if (mKeyPoseNum <= nextIndex3) nextIndex3 = 0;
            }
            mCurrentIndex = nextIndex3;
            if (!isForward2) {
                if ((s32)((u32)(nextIndex3 - 1) >> 0x1F) == 0) return;
            } else if (mKeyPoseNum > nextIndex3 + 1) {
                return;
            }
            mIsStop = true;
        }
    }
}

al::KeyPoseKeeper::KeyPoseKeeper()
{
    mKeyPoses = NULL;
    mKeyPoseNum = 0;
    mCurrentIndex = 0;
    mMoveType = cKeyPoseMoveType_Loop;
    mIsForward = true;
    mIsStop = false;
}

al::MapLight* al::LightDirector::findMapLight(const char* objectName)
{
    al::MapLightObject* mapLightObject;
    al::MapLight* mapLight;
    s32 mapLightObjectNum = mMapLightObjectNum;
    s32 i = 0;
    if (mapLightObjectNum > 0) {
        for (;;) {
            if ((u32)mMapLightObjectNum <= (u32)i) {
                mapLightObject = mMapLightObjects;
            } else {
                s32 maxMapLightObjectNum = mMaxMapLightObjectNum;
                s32 objectIndex = mFirstMapLightObjectIndex + i;
                if (maxMapLightObjectNum <= objectIndex) objectIndex -= maxMapLightObjectNum;
                mapLightObject = &mMapLightObjects[objectIndex];
            }
            if (al::isEqualString(mapLightObject->mObjectName, objectName)) break;
            i++;
            if (i >= mapLightObjectNum) return mDefaultMapLight;
        }
        const char* lightName = mapLightObject->mLightName;
        if (lightName) {
            s32 mapLightNum = mMapLightNum;
            s32 j = 0;
            if (mapLightNum > 0) {
                for (;;) {
                    if ((u32)mMapLightNum <= (u32)j) {
                        mapLight = mMapLights;
                    } else {
                        s32 maxMapLightNum = mMaxMapLightNum;
                        al::MapLight* mapLights2 = mMapLights;
                        s32 lightIndex = mFirstMapLightIndex + j;
                        if (maxMapLightNum <= lightIndex) lightIndex -= maxMapLightNum;
                        mapLight = &mapLights2[lightIndex];
                    }
                    if (al::isEqualString(mapLight->mName, lightName)) break;
                    j++;
                    if (j >= mapLightNum) return mDefaultMapLight;
                }
                return mapLight;
            }
        }
    }
    return mDefaultMapLight;
}

void al::LightDirector::registerMapLight(const char* objectName)
{
    const char* lightName;
    al::MapLightObject* existingObject;
    al::MapLight* mapLight;
    s32 mapLightObjectNum = mMapLightObjectNum;
    for (s32 i = 0; i < mapLightObjectNum; i++) {
        if ((u32)mMapLightObjectNum <= (u32)i) {
            existingObject = mMapLightObjects;
        } else {
            s32 maxMapLightObjectNum = mMaxMapLightObjectNum;
            al::MapLightObject* mapLightObjects2 = mMapLightObjects;
            s32 objectIndex = mFirstMapLightObjectIndex + i;
            if (maxMapLightObjectNum <= objectIndex) objectIndex -= maxMapLightObjectNum;
            existingObject = &mapLightObjects2[objectIndex];
        }
        if (al::isEqualString(objectName, existingObject->mObjectName)) return;
    }
    lightName = NULL;
    al::ByamlIter* mapLightObjectIter = mMapLightObjectIter;
    if (mapLightObjectIter) {
        mapLightObjectIter->tryGetStringByKey(&lightName, objectName);
        const char* lightName2 = lightName;
        if (lightName2) {
            s32 mapLightNum = mMapLightNum;
            for (s32 j = 0; j < mapLightNum; j++) {
                if ((u32)mMapLightNum <= (u32)j) {
                    mapLight = mMapLights;
                } else {
                    s32 maxMapLightNum = mMaxMapLightNum;
                    al::MapLight* mapLights2 = mMapLights;
                    s32 lightIndex = mFirstMapLightIndex + j;
                    if (maxMapLightNum <= lightIndex) lightIndex -= maxMapLightNum;
                    mapLight = &mapLights2[lightIndex];
                }
                if (al::isEqualString(mapLight->mName, lightName2)) goto L44;
            }
            lightName = NULL;
        }
    L44:;
        s32 mapLightObjectNum2 = mMapLightObjectNum;
        s32 maxMapLightObjectNum2 = mMaxMapLightObjectNum;
        if (mapLightObjectNum2 < maxMapLightObjectNum2) {
            mMapLightObjectNum = mapLightObjectNum2 + 1;
            al::MapLightObject* mapLightObjects3 = mMapLightObjects;
            s32 newIndex = mapLightObjectNum2 + mFirstMapLightObjectIndex;
            if (newIndex >= maxMapLightObjectNum2) newIndex -= maxMapLightObjectNum2;
            s32 newLightName = (s32)lightName;
            al::MapLightObject* mapLightObject = &mapLightObjects3[newIndex];
            mapLightObject->mObjectName = objectName;
            mapLightObject->mLightName = (const char*)newLightName;
        }
    }
}

al::AreaLight* al::LightDirector::findAreaLight(const sead::Vector3f& position, s32* lightId)
{
    al::AreaLightId* areaLightId;
    al::AreaLight* areaLight;
    al::AreaObj* lightArea = al::findAreaObj("LightArea", position);
    if (lightArea) {
        s32 areaId = al::getAreaObjArg0(lightArea);
        if (areaId == -1) {
            if (lightId) *lightId = -1;
        } else {
            if (lightId) *lightId = areaId;
            s32 areaLightIdNum = mAreaLightIdNum;
            s32 idIndex = 0;
            if (areaLightIdNum > 0) {
                al::AreaLightId* areaLightIds = mAreaLightIds;
                for (;;) {
                    if ((u32)areaLightIdNum <= (u32)idIndex) {
                        areaLightId = areaLightIds;
                    } else {
                        s32 maxAreaLightIdNum = mMaxAreaLightIdNum;
                        s32 ringIndex = mFirstAreaLightIdIndex + idIndex;
                        if (maxAreaLightIdNum <= ringIndex) ringIndex -= maxAreaLightIdNum;
                        areaLightId = &areaLightIds[ringIndex];
                    }
                    if (areaLightId->mLightId == areaId) break;
                    idIndex++;
                    if (areaLightIdNum <= idIndex) return mDefaultAreaLight;
                }
                const char* lightName = areaLightId->mLightName;
                if (lightName) {
                    s32 areaLightNum = mAreaLightNum;
                    for (s32 i = 0; i < areaLightNum; i++) {
                        if ((u32)mAreaLightNum <= (u32)i) {
                            areaLight = mAreaLights;
                        } else {
                            s32 maxAreaLightNum = mMaxAreaLightNum;
                            al::AreaLight* areaLights2 = mAreaLights;
                            s32 lightIndex = mFirstAreaLightIndex + i;
                            if (maxAreaLightNum <= lightIndex) lightIndex -= maxAreaLightNum;
                            areaLight = &areaLights2[lightIndex];
                        }
                        if (al::isEqualString(areaLight->mName, lightName)) return areaLight;
                    }
                    areaLight = NULL;
                    return areaLight;
                }
            }
        }
    }
    return mDefaultAreaLight;
}

al::LiveActorFlag::LiveActorFlag()
{
    mIsDead = true;
    mIsClipped = false;
    mIsInvalidClipping = true;
    mIsDrawClipping = false;
    unk4 = 0;
    mIsHideModel = false;
    mIsCollideOff = true;
    mIsHideShadow = false;
    mIsValidMaterialCode = false;
}

al::ActionAnimCtrl* al::ActionAnimCtrl::tryCreate(al::LiveActor* actor, const char* modelName, const char* suffix)
{
    al::ModelKeeper* modelKeeper = actor->mModelKeeper;
    if (modelKeeper) {
        sead::FormatFixedSafeString<128> fileName;
        al::createFileNameBySuffix(&fileName, data_003F0278, suffix);
        if (!al::isExistAnimResourceYaml(actor, fileName.cstr(), NULL)) {
            if (!suffix || !al::isExistAnimResourceYaml(actor, data_003F0278, NULL)) return NULL;
            modelKeeper = (al::ModelKeeper*)operator new(0x18);
            if (modelKeeper) {
                new (modelKeeper) al::ActionAnimCtrl(actor, modelName, NULL);
                return (al::ActionAnimCtrl*)modelKeeper;
            }
        } else {
            return new al::ActionAnimCtrl(actor, modelName, suffix);
        }
    }
    return (al::ActionAnimCtrl*)modelKeeper;
}

al::ActionAnimCtrl::ActionAnimCtrl(al::LiveActor* actor, const char* modelName, const char* suffix)
{
    void* info;
    mActor = actor;
    mInfoNum = 0;
    mInfos = NULL;
    mCurrentInfo = NULL;
    mModelName = modelName;
    mSuffix = suffix;
    sead::FormatFixedSafeString<128> fileName;
    al::createFileNameBySuffix(&fileName, data_003F0278, mSuffix);
    al::ByamlIter infosIter(al::getAnimResourceYaml(actor, fileName.cstr(), NULL));
    s32 size = infosIter.getSize();
    mInfoNum = size;
    mInfos = (al::ActionAnimInfo**)operator new[](size << 2);
    for (s32 i = 0; mInfoNum > i; i++) {
        al::ByamlIter infoIter;
        infosIter.tryGetIterByIndex(&infoIter, i);
        s32 sklAnimNum = 1;
        al::ByamlIter sklAnimIter;
        if (infoIter.tryGetIterByKey(&sklAnimIter, "SklAnim") && sklAnimIter.isTypeArray()) sklAnimNum = sklAnimIter.getSize();
        void* newInfo = operator new(0x4C);
        if (!newInfo) {
            info = NULL;
        } else {
            info = newInfo;
            field<s32>(newInfo, 0x0) = 0;
            field<s32>(info, 0x4) = sklAnimNum;
            field<s32>(info, 0x8) = 0;
            field<s32>(newInfo, 0xC) = 0;
            field<f32>(newInfo, 0x10) = -1.0f;
            field<u8>(newInfo, 0x14) = 0;
            field<u8>(newInfo, 0x15) = 0;
            field<s32>(info, 0x18) = 0;
            field<f32>(info, 0x1C) = -1.0f;
            field<u8>(info, 0x20) = 0;
            field<u8>(info, 0x21) = 0;
            field<s32>(info, 0x24) = 0;
            field<f32>(info, 0x28) = -1.0f;
            field<u8>(info, 0x2C) = 0;
            field<u8>(info, 0x2D) = 0;
            field<s32>(info, 0x30) = 0;
            field<f32>(info, 0x34) = -1.0f;
            field<u8>(info, 0x38) = 0;
            field<u8>(info, 0x39) = 0;
            field<s32>(info, 0x3C) = 0;
            field<f32>(info, 0x40) = -1.0f;
            field<u8>(info, 0x44) = 0;
            field<u8>(info, 0x45) = 0;
            field<s32>(info, 0x48) = -1;
            s32 sklAnimNum2 = field<s32>(info, 0x4);
            void* sklAnims = operator new[](sklAnimNum2 * 0xC);
            if (sklAnims) constructArray(sklAnims, (void*)&construct<al::ActionAnimDataInfo>, 0xC, sklAnimNum2);
            field<s32>(info, 0x8) = (s32)sklAnims;
        }
        mInfos[i] = (al::ActionAnimInfo*)info;
        infoIter.tryGetStringByKey((const char**)info, "ActionName");
        if (i == 0 && field<s32>(info, 0x0) == 0) field<s32>(info, 0x0) = (s32)mModelName;
        if (infoIter.tryGetIterByKey(&sklAnimIter, "SklAnim")) {
            if (!sklAnimIter.isTypeArray()) {
                const char**sklAnim = (const char**)field<s32>(info, 0x8);
                sklAnimIter.tryGetStringByKey(sklAnim, "Name");
                sklAnimIter.tryGetBoolByKey((bool*)&sklAnim[2], "KeepAnim");
                sklAnimIter.tryGetBoolByKey((bool*)((u8*)sklAnim + 0x9), "ActionAnim");
                if (field<u8>(sklAnim, 0x9) != 0) field<s32>(info, 0x48) = 0;
            } else {
                for (s32 j = 0; sklAnimNum > j; j++) {
                    const char**sklAnimEntry = (const char**)(field<s32>(info, 0x8) + j * 0xC);
                    al::ByamlIter byamlIter;
                    sklAnimIter.tryGetIterByIndex(&byamlIter, j);
                    byamlIter.tryGetStringByKey(sklAnimEntry, "Name");
                }
            }
        }
        const char**mclAnim = (const char**)((u8*)info + 0x18);
        al::ByamlIter sklAnimEntryIter;
        if (infoIter.tryGetIterByKey(&sklAnimEntryIter, data_003F0280)) {
            sklAnimEntryIter.tryGetStringByKey(mclAnim, "Name");
            sklAnimEntryIter.tryGetBoolByKey((bool*)&mclAnim[2], "KeepAnim");
            sklAnimEntryIter.tryGetBoolByKey((bool*)((u8*)mclAnim + 0x9), "ActionAnim");
            if (field<u8>(mclAnim, 0x9) != 0) field<s32>(info, 0x48) = 1;
        }
        const char**mtpAnim = (const char**)((u8*)info + 0x24);
        al::ByamlIter byamlIter2;
        if (infoIter.tryGetIterByKey(&byamlIter2, data_003F0284)) {
            byamlIter2.tryGetStringByKey(mtpAnim, "Name");
            byamlIter2.tryGetBoolByKey((bool*)&mtpAnim[2], "KeepAnim");
            byamlIter2.tryGetBoolByKey((bool*)((u8*)mtpAnim + 0x9), "ActionAnim");
            if (field<u8>(mtpAnim, 0x9) != 0) field<s32>(info, 0x48) = 2;
        }
        const char**mtsAnim = (const char**)((u8*)info + 0x30);
        al::ByamlIter mclAnimIter;
        if (infoIter.tryGetIterByKey(&mclAnimIter, data_003F0288)) {
            mclAnimIter.tryGetStringByKey(mtsAnim, "Name");
            mclAnimIter.tryGetBoolByKey((bool*)&mtsAnim[2], "KeepAnim");
            mclAnimIter.tryGetBoolByKey((bool*)((u8*)mtsAnim + 0x9), "ActionAnim");
            if (field<u8>(mtsAnim, 0x9) != 0) field<s32>(info, 0x48) = 3;
        }
        const char**matAnim = (const char**)((u8*)info + 0xC);
        al::ByamlIter byamlIter3;
        if (infoIter.tryGetIterByKey(&byamlIter3, data_003F028C)) {
            byamlIter3.tryGetStringByKey(matAnim, "Name");
            byamlIter3.tryGetBoolByKey((bool*)&matAnim[2], "KeepAnim");
            byamlIter3.tryGetBoolByKey((bool*)((u8*)matAnim + 0x9), "ActionAnim");
            if (field<u8>(matAnim, 0x9) != 0) field<s32>(info, 0x48) = 4;
        }
        const char**visAnim = (const char**)((u8*)info + 0x3C);
        al::ByamlIter mtpAnimIter;
        if (infoIter.tryGetIterByKey(&mtpAnimIter, data_003F0290)) {
            mtpAnimIter.tryGetStringByKey(visAnim, "Name");
            mtpAnimIter.tryGetBoolByKey((bool*)&visAnim[2], "KeepAnim");
            mtpAnimIter.tryGetBoolByKey((bool*)((u8*)visAnim + 0x9), "ActionAnim");
            if (field<u8>(visAnim, 0x9) != 0) field<s32>(info, 0x48) = 5;
        }
    }
}

void al::ActionFlagCtrl::updateFlags()
{
    al::IUseStageSwitch* actor = (al::IUseStageSwitch*)(void*)mActor;
    if (actor) actor = (al::IUseStageSwitch*)((u8*)actor + 0xC);
    if (al::isValidStageSwitchA(actor)) {
        al::IUseStageSwitch* actor2 = (al::IUseStageSwitch*)(void*)mActor;
        if (actor2) actor2 = (al::IUseStageSwitch*)((u8*)actor2 + 0xC);
        bool isOnA = al::isOnStageSwitchA(actor2);
        al::ActionFlagInfo* currentInfo = mCurrentInfo;
        if (currentInfo && *currentInfo->mStates == cActionFlagState_On && !isOnA) {
            al::IUseStageSwitch* actor3 = (al::IUseStageSwitch*)(void*)mActor;
            if (actor3) actor3 = (al::IUseStageSwitch*)((u8*)actor3 + 0xC);
            al::onStageSwitchA(actor3);
        } else {
            al::IUseStageSwitch* actor4 = (al::IUseStageSwitch*)(void*)mActor;
            if (actor4) actor4 = (al::IUseStageSwitch*)((u8*)actor4 + 0xC);
            bool isOnA2 = al::isOnStageSwitchA(actor4);
            al::ActionFlagInfo* currentInfo2 = mCurrentInfo;
            if (currentInfo2 && *currentInfo2->mStates == cActionFlagState_Off && isOnA2) {
                al::IUseStageSwitch* actor5 = (al::IUseStageSwitch*)(void*)mActor;
                if (actor5) actor5 = (al::IUseStageSwitch*)((u8*)actor5 + 0xC);
                al::offStageSwitchA(actor5);
            }
        }
    }
    al::IUseStageSwitch* actor6 = (al::IUseStageSwitch*)(void*)mActor;
    if (actor6) actor6 = (al::IUseStageSwitch*)((u8*)actor6 + 0xC);
    if (al::isValidStageSwitchB(actor6)) {
        al::IUseStageSwitch* actor7 = (al::IUseStageSwitch*)(void*)mActor;
        if (actor7) actor7 = (al::IUseStageSwitch*)((u8*)actor7 + 0xC);
        bool isOnB = al::isOnStageSwitchB(actor7);
        al::ActionFlagInfo* currentInfo3 = mCurrentInfo;
        if (currentInfo3 && currentInfo3->mStates[1] == cActionFlagState_On && !isOnB) {
            al::IUseStageSwitch* actor8 = (al::IUseStageSwitch*)(void*)mActor;
            if (actor8) actor8 = (al::IUseStageSwitch*)((u8*)actor8 + 0xC);
            al::onStageSwitchB(actor8);
        } else {
            al::IUseStageSwitch* actor9 = (al::IUseStageSwitch*)(void*)mActor;
            if (actor9) actor9 = (al::IUseStageSwitch*)((u8*)actor9 + 0xC);
            bool isOnB2 = al::isOnStageSwitchB(actor9);
            al::ActionFlagInfo* currentInfo4 = mCurrentInfo;
            if (currentInfo4 && currentInfo4->mStates[1] == cActionFlagState_Off && isOnB2) {
                al::IUseStageSwitch* actor10 = (al::IUseStageSwitch*)(void*)mActor;
                if (actor10) actor10 = (al::IUseStageSwitch*)((u8*)actor10 + 0xC);
                al::offStageSwitchB(actor10);
            }
        }
    }
    al::ActionFlagInfo* currentInfo5 = mCurrentInfo;
    s32 isShown = mActor->mFlags.mIsHideModel ^ 1;
    if (currentInfo5 && currentInfo5->mStates[2] == cActionFlagState_On && isShown == 0) {
        al::showModel(mActor);
    } else {
        al::ActionFlagInfo* currentInfo6 = mCurrentInfo;
        s32 isShown2 = mActor->mFlags.mIsHideModel ^ 1;
        if (currentInfo6 && currentInfo6->mStates[2] == cActionFlagState_Off && isShown2 != 0) al::hideModel(mActor);
    }
    al::LiveActor* actor11 = mActor;
    if (actor11->mCollisionParts) {
        bool isValidCollision = al::isValidCollisionParts(actor11);
        al::ActionFlagInfo* currentInfo7 = mCurrentInfo;
        if (currentInfo7 && currentInfo7->mStates[3] == cActionFlagState_On && !isValidCollision) {
            al::validateCollisionParts(mActor);
        } else {
            bool isValidCollision2 = al::isValidCollisionParts(mActor);
            al::ActionFlagInfo* currentInfo8 = mCurrentInfo;
            if (currentInfo8 && currentInfo8->mStates[3] == cActionFlagState_Off && isValidCollision2) al::invalidateCollisionParts(mActor);
        }
    }
    al::LiveActor* actor12 = mActor;
    if (actor12->mCollider) {
        al::ActionFlagInfo* currentInfo9 = mCurrentInfo;
        s32 isCollide = actor12->mFlags.mIsCollideOff ^ 1;
        if (currentInfo9 && currentInfo9->mStates[4] == cActionFlagState_On && isCollide == 0) {
            al::onCollide(mActor);
        } else {
            al::ActionFlagInfo* currentInfo10 = mCurrentInfo;
            s32 isCollide2 = mActor->mFlags.mIsCollideOff ^ 1;
            if (currentInfo10 && currentInfo10->mStates[4] == cActionFlagState_Off && isCollide2 != 0) al::offCollide(mActor);
        }
    }
    bool isInvalidClipping = mActor->mFlags.mIsInvalidClipping;
    al::ActionFlagInfo* currentInfo11 = mCurrentInfo;
    if (currentInfo11 && currentInfo11->mStates[5] == cActionFlagState_On && !isInvalidClipping) {
        al::invalidateClipping(mActor);
        return;
    }
    bool isInvalidClipping2 = mActor->mFlags.mIsInvalidClipping;
    al::ActionFlagInfo* currentInfo12 = mCurrentInfo;
    if (!currentInfo12 || currentInfo12->mStates[5] != cActionFlagState_Off || !isInvalidClipping2) return;
    al::validateClipping(mActor);
}

void al::ActionFlagCtrl::startAction(const char* actionName)
{
    al::ActionFlagInfo* infos;
    for (s32 i = 0; mInfoNum > i; i++) {
        infos = mInfos[i];
        if (al::isEqualStringPtr(infos->mActionName, actionName)) goto L14;
    }
    infos = NULL;
L14:;
    mCurrentInfo = infos;
    mIsExistSensorFrame = false;
    if (infos) {
        updateFlags();
        if (mHitSensorKeeper) {
            for (s32 j = 0; mHitSensorKeeper->mSensorNum > j; j++) {
                al::ActionFlagSensorInfo* actionFlagSensorInfo = &mCurrentInfo->mSensorInfos[j];
                if (actionFlagSensorInfo->mStartFrame > 0) {
                    mIsExistSensorFrame = true;
                } else {
                    if (actionFlagSensorInfo->mEndFrame > 0) mIsExistSensorFrame = true;
                    ActionFlagState state = actionFlagSensorInfo->mState;
                    if (state == cActionFlagState_On) {
                        al::validateHitSensor(mActor, actionFlagSensorInfo->mSensorName);
                    } else if (state == cActionFlagState_Off) {
                        al::invalidateHitSensor(mActor, actionFlagSensorInfo->mSensorName);
                    }
                }
            }
        }
    }
}

void al::ActionFlagCtrl::update(f32 frame, f32 frameRate)
{
    if (mCurrentInfo && mIsExistSensorFrame && mHitSensorKeeper) {
        for (s32 i = 0; mHitSensorKeeper->mSensorNum > i; i++) {
            al::ActionFlagSensorInfo* actionFlagSensorInfo = &mCurrentInfo->mSensorInfos[i];
            s16 startFrame = actionFlagSensorInfo->mStartFrame;
            if (startFrame > 0 && alAnimFunction::checkPass((f32)startFrame, frame, frameRate)) al::validateHitSensor(mActor, actionFlagSensorInfo->mSensorName);
            s16 endFrame = actionFlagSensorInfo->mEndFrame;
            if (endFrame > 0 && alAnimFunction::checkPass((f32)endFrame, frame, frameRate)) al::invalidateHitSensor(mActor, actionFlagSensorInfo->mSensorName);
        }
    }
}

void al::ActionFlagCtrl::init()
{
    s32 isOn[4];
    s32 byamlIter3[2];
    al::LiveActor* actor = mActor;
    mHitSensorKeeper = actor->mHitSensorKeeper;
    al::ByamlIter infosIter(al::getModelResourceYaml(actor, data_003F11E4, mSuffix));
    s32 size = infosIter.getSize();
    mInfoNum = size;
    mInfos = (al::ActionFlagInfo**)operator new[](size << 2);
    for (s32 i = 0; mInfoNum > i; i++) {
        al::ByamlIter infoIter;
        infosIter.tryGetIterByIndex(&infoIter, i);
        void* info = operator new(0xC);
        if (info) {
            field<s32>(info, 0x0) = 0;
            field<s32>(info, 0x4) = 0;
            field<s32>(info, 0x8) = 0;
        }
        mInfos[i] = (al::ActionFlagInfo*)info;
        infoIter.tryGetStringByKey((const char**)info, "ActionName");
        s32 j = 0;
        field<s32>(info, 0x4) = (s32)operator new[](0xE);
        do {
            al::ByamlIter byamlIter2(infoIter);
            const char* flagName = (const char*)((s32*)&data_003F11E8)[j];
            field<u8>(((al::ByamlIter*)byamlIter3), 0x0) = 0;
            bool isExistFlag = byamlIter2.tryGetBoolByKey((bool*)((al::ByamlIter*)byamlIter3), flagName);
            s32 statePtr = field<s32>(info, 0x4) + (j << 1);
            j++;
            field<u16>(statePtr, 0x0) = !isExistFlag ? 0 : (field<u8>(((al::ByamlIter*)byamlIter3), 0x0) != 0 ? 3 : 2);
        } while (j < 7);
        al::ByamlIter sensorListIter;
        infoIter.tryGetIterByKey(&sensorListIter, "SensorList");
        al::HitSensorKeeper* hitSensorKeeper = mHitSensorKeeper;
        if (hitSensorKeeper) {
            s32 sensorNum = hitSensorKeeper->mSensorNum;
            void* sensorInfos = operator new[](sensorNum * 0xC);
            if (sensorInfos) constructArray(sensorInfos, (void*)&construct<al::ActionFlagSensorInfo>, 0xC, sensorNum);
            s32 k = 0;
            field<s32>(info, 0x8) = (s32)sensorInfos;
            for (;;) {
                al::HitSensorKeeper* hitSensorKeeper2 = mHitSensorKeeper;
                if (hitSensorKeeper2->mSensorNum <= k) break;
                s32 sensorInfo = field<s32>(info, 0x8) + k * 0xC;
                al::HitSensor* sensor = hitSensorKeeper2->getSensor(k);
                field<s32>(sensorInfo, 0x0) = (s32)sensor->mName;
                new (((al::ByamlIter*)byamlIter3)) al::ByamlIter();
                bool isExistSensor = sensorListIter.tryGetIterByKey(((al::ByamlIter*)byamlIter3), (const char*)field<s32>(sensorInfo, 0x0));
                if (isExistSensor) {
                    al::ByamlIter byamlIter((*(al::ByamlIter*)byamlIter3));
                    field<u8>(isOn, 0x0) = 0;
                    bool isExistState = byamlIter.tryGetBoolByKey((bool*)isOn, "State");
                    field<u16>(sensorInfo, 0x4) = !isExistState ? 0 : (field<u8>(isOn, 0x0) != 0 ? 3 : 2);
                    al::tryGetByamlS16((s16*)(sensorInfo + 6), (*(al::ByamlIter*)byamlIter3), "StartFrame");
                    al::tryGetByamlS16((s16*)(sensorInfo + 8), (*(al::ByamlIter*)byamlIter3), "EndFrame");
                }
                k++;
            }
        }
    }
}

al::ActionFlagCtrl* al::ActionFlagCtrl::tryCreate(al::LiveActor* actor, const char* suffix)
{
    void* result = (void*)al::isExistModel(actor);
    if (result) {
        result = (void*)al::isExistModelResourceYaml(actor, data_003F11E4, suffix);
        if (result) {
            result = operator new(0x1C);
            if (result) {
                void* flagCtrl = result;
                field<s32>(result, 0x0) = (s32)actor;
                field<s32>(flagCtrl, 0x4) = (s32)al::createStringIfInStack(suffix);
                field<s32>(flagCtrl, 0x8) = 0;
                field<s32>(flagCtrl, 0xC) = 0;
                field<s32>(flagCtrl, 0x10) = 0;
                field<s32>(flagCtrl, 0x14) = 0;
                result = flagCtrl;
                field<u8>(flagCtrl, 0x18) = 0;
            }
        }
    }
    return (al::ActionFlagCtrl*)result;
}

void al::CollisionParts::resetAllMtx(const sead::Matrix34f& mtx)
{
    sead::Matrix34f matrix;
    sead::Vector3f vector;
    if (field<u8>(this, 0x142) != 0 || field<u8>(this, 0x143) != 0) {
        copyMatrix(&matrix, (sead::Matrix34f*)&mtx);
        makeEqualScale(&matrix);
        resetAllMtxPrivate(matrix);
        vector.x = 1.0f;
        vector.y = 1.0f;
        vector.z = 1.0f;
        al::calcMtxScale(&vector, mBaseMtx);
        f32 x16 = (vector.x + vector.y + vector.z) * 0.33333334f;
        mBaseScale = x16;
        mBoundingRadius = mCollisionServer->mFarthestVertexDistance * x16;
    }
}

void al::CollisionParts::resetAllMtx()
{
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    if (field<u8>(this, 0x142) != 0 || field<u8>(this, 0x143) != 0) {
        copyMatrix(&matrix2, mSyncMtx);
        makeEqualScale(&matrix2);
        resetAllMtxPrivate(matrix2);
        copyMatrix(&matrix, mSyncMtx);
        f32 x17 = makeEqualScale(&matrix);
        mBaseScale = x17;
        mBoundingRadius = mCollisionServer->mFarthestVertexDistance * x17;
    }
}

void al::CollisionParts::syncMtx()
{
    copyMatrix(&mNextBaseMtx, mSyncMtx);
    makeEqualScale(&mNextBaseMtx);
}

void al::CollisionParts::validate()
{
    if (mIsValid) return;
    mIsValid = true;
    mIsJustValidated = true;
    al::CollisionPartsKeeperBase* collisionPartsKeeperBase = al::getCollisionPartsKeeper();
    collisionPartsKeeperBase->connectToCollisionPartsList(this);
}

void al::ActorLightCtrl::init(const ActorLightType& lightType, sead::Vector3f* transPtr, bool isCalcOnlyOnAppear)
{
    mLightType = lightType;
    field<s32>(this, 0x8) = isCalcOnlyOnAppear;
    mTransPtr = transPtr;
}

// Goes over from the light of the previous area to that of the new one.
void al::ActorLightCtrl::updateInterpolation(al::ExecutorActorModelDrawBase* drawer)
{
    al::LightParam* previousLight = mPreviousLight;
    if (previousLight) {
        s32 interpolateStep = mInterpolateStep;
        s32 interpolateCount = mInterpolateCount + 1;
        mInterpolateCount = interpolateCount;
        if (interpolateStep <= interpolateCount) {
            ActorLightType lightType2 = mLightType;
            al::AreaLight* areaLight2 = mAreaLight;
            al::LightParam* currentLight = mCurrentLight;
            al::LightParam* lightParam2 = lightType2 == cActorLightType_Terrain || lightType2 == cActorLightType_TerrainConst5 ? &mMapLight->mLight : lightType2 == cActorLightType_Player ? &areaLight2->mPlayerLight : lightType2 == cActorLightType_Chara ? &areaLight2->mCharaLight : &areaLight2->mObjLight;
            copy<4>(currentLight, lightParam2);
            copy<4>(&currentLight->mColors[4], &lightParam2->mColors[4]);
            copy<4>(&currentLight->mColors[8], &lightParam2->mColors[8]);
            copy<4>(&currentLight->mColors[12], &lightParam2->mColors[12]);
            copy<4>(&currentLight->mColors[16], &lightParam2->mColors[16]);
            currentLight->mDirection = lightParam2->mDirection;
            currentLight->mIsCameraFollow = lightParam2->mIsCameraFollow;
            mInterpolateCount = -1;
            mPreviousLight = NULL;
            drawer->updateLight(this);
            return;
        }
        ActorLightType lightType = mLightType;
        al::AreaLight* areaLight = mAreaLight;
        ActorLightType v2 = lightType;
        s32 v3 = 2;
        if (v2 != v3) {
            v2 = lightType;
            v3 = 5;
        }
        f32 rate = (f32)interpolateCount / (f32)interpolateStep;
        al::LightParam* lightParam = v2 == v3 ? &mMapLight->mLight : lightType == cActorLightType_Player ? &areaLight->mPlayerLight : lightType == cActorLightType_Chara ? &areaLight->mCharaLight : &areaLight->mObjLight;
        al::lerpColor((sead::Color4f*)mCurrentLight, *(sead::Color4f*)previousLight, *(sead::Color4f*)lightParam, rate);
        al::lerpColor((sead::Color4f*)&mCurrentLight->mColors[4], *(sead::Color4f*)&previousLight->mColors[4], *(sead::Color4f*)&lightParam->mColors[4], rate);
        al::lerpColor((sead::Color4f*)&mCurrentLight->mColors[8], *(sead::Color4f*)&previousLight->mColors[8], *(sead::Color4f*)&lightParam->mColors[8], rate);
        al::lerpColor((sead::Color4f*)&mCurrentLight->mColors[12], *(sead::Color4f*)&previousLight->mColors[12], *(sead::Color4f*)&lightParam->mColors[12], rate);
        al::lerpColor((sead::Color4f*)&mCurrentLight->mColors[16], *(sead::Color4f*)&previousLight->mColors[16], *(sead::Color4f*)&lightParam->mColors[16], rate);
        f32 previousRate = 1.0f - rate;
        mCurrentLight->mDirection.x = previousLight->mDirection.x * previousRate + lightParam->mDirection.x * rate;
        mCurrentLight->mDirection.y = previousLight->mDirection.y * previousRate + lightParam->mDirection.y * rate;
        mCurrentLight->mDirection.z = previousLight->mDirection.z * previousRate + lightParam->mDirection.z * rate;
    }
}

void al::initActorLight(al::LiveActor* actor, const al::ByamlIter& iter)
{
    const char* lightTypeName;
    const char* ctrlTypeName;
    s32 calcTypeName[4];
    s32 calcType;
    s32 lightType;
    al::ActorLightCtrl* newLightCtrl;
    bool isBottomScreen;
    newLightCtrl = new al::ActorLightCtrl();
    actor->mActorLightCtrl = newLightCtrl;
    void* lightCtrl = newLightCtrl;
    sead::Vector3f* vector3f = al::getTransPtr(actor);
    const char* p5 = actor->mActorName;
    lightTypeName = NULL;
    ((al::ByamlIter&)iter).tryGetStringByKey(&lightTypeName, "LightType");
    const char* lightTypeName2 = lightTypeName;
    if (al::isEqualString(lightTypeName2, "\203\166\203\214\203\103\203\204\201\133" /* プレイヤー */)) {
        lightType = 1;
    } else if (al::isEqualString(lightTypeName2, "\222\156\214\140" /* 地形 */)) {
        lightType = 2;
    } else if (al::isEqualString(lightTypeName2, "\222\156\214\140\201\151\203\122\203\223\203\130\203\147\202\124\201\152" /* 地形（コンスト５） */)) {
        lightType = 5;
    } else if (al::isEqualString(lightTypeName2, "\203\114\203\203\203\211" /* キャラ */)) {
        lightType = 3;
    } else {
        lightType = al::isEqualString(lightTypeName2, "\222\156\214\140\203\111\203\165\203\127\203\106" /* 地形オブジェ */);
        if (lightType != 0) lightType = 4;
    }
    field<s32>(lightCtrl, 0x0) = lightType;
    ctrlTypeName = NULL;
    if (((al::ByamlIter&)iter).tryGetStringByKey(&ctrlTypeName, "LightCtrlType")) {
        const char* ctrlTypeName2 = ctrlTypeName;
        if (al::isEqualString(ctrlTypeName2, "\222\312\217\355" /* 通常 */)) {
            isBottomScreen = false;
        } else {
            isBottomScreen = al::isEqualString(ctrlTypeName2, "\211\272\211\346\226\312" /* 下画面 */);
            if (isBottomScreen) isBottomScreen = true;
        }
        field<s32>(lightCtrl, 0x4) = isBottomScreen;
    }
    field<s32>(calcTypeName, 0x0) = 0;
    if (((al::ByamlIter&)iter).tryGetStringByKey((const char**)calcTypeName, "LightCalcType")) {
        const char* p6 = (const char*)field<s32>(calcTypeName, 0x0);
        if (al::isEqualString(p6, "\202\242\202\302\202\340\214\166\216\132" /* いつも計算 */)) {
            calcType = 0;
        } else {
            al::isEqualString(p6, "\217\157\214\273\216\236\202\314\202\335" /* 出現時のみ */);
            calcType = 1;
        }
        field<s32>(lightCtrl, 0x8) = calcType;
    }
    s32 currentType = field<s32>(lightCtrl, 0x0);
    if (currentType != 2 && currentType != 5) {
        field<s32>(lightCtrl, 0xC) = (s32)vector3f;
    } else {
        al::getLightDirector()->registerMapLight(p5);
        field<s32>(lightCtrl, 0x24) = (s32)al::getLightDirector()->findMapLight(p5);
        al::isEqualString(p5, "FortressSpikeStepA");
    }
}

void al::ActorLightCtrl::updateOnAppear(al::ExecutorActorModelDrawBase* drawer)
{
    ActorLightType lightType = mLightType;
    if (lightType == cActorLightType_Terrain || lightType == cActorLightType_TerrainConst5) return;
    al::AreaLight* areaLight = al::getLightDirector()->findAreaLight(*mTransPtr, NULL);
    if (mAreaLight != areaLight) {
        mAreaLight = areaLight;
        mInterpolateStep = areaLight->mInterpolateStep;
        ActorLightType lightType2 = mLightType;
        al::LightParam* currentLight = mCurrentLight;
        al::LightParam* lightParam = lightType2 == cActorLightType_Terrain || lightType2 == cActorLightType_TerrainConst5 ? &mMapLight->mLight : lightType2 == cActorLightType_Player ? &areaLight->mPlayerLight : lightType2 == cActorLightType_Chara ? &areaLight->mCharaLight : &areaLight->mObjLight;
        f32 colors = lightParam->mColors[1];
        f32 colors2 = lightParam->mColors[2];
        f32 colors3 = lightParam->mColors[3];
        currentLight->mColors[0] = lightParam->mColors[0];
        currentLight->mColors[1] = colors;
        currentLight->mColors[2] = colors2;
        currentLight->mColors[3] = colors3;
        f32 colors4 = lightParam->mColors[5];
        f32 colors5 = lightParam->mColors[6];
        f32 colors6 = lightParam->mColors[7];
        currentLight->mColors[4] = lightParam->mColors[4];
        currentLight->mColors[5] = colors4;
        currentLight->mColors[6] = colors5;
        currentLight->mColors[7] = colors6;
        f32 colors7 = lightParam->mColors[9];
        f32 colors8 = lightParam->mColors[10];
        f32 colors9 = lightParam->mColors[11];
        currentLight->mColors[8] = lightParam->mColors[8];
        currentLight->mColors[9] = colors7;
        currentLight->mColors[10] = colors8;
        currentLight->mColors[11] = colors9;
        f32 colors10 = lightParam->mColors[13];
        f32 colors11 = lightParam->mColors[14];
        f32 colors12 = lightParam->mColors[15];
        currentLight->mColors[12] = lightParam->mColors[12];
        currentLight->mColors[13] = colors10;
        currentLight->mColors[14] = colors11;
        currentLight->mColors[15] = colors12;
        f32 colors13 = lightParam->mColors[17];
        f32 colors14 = lightParam->mColors[18];
        f32 colors15 = lightParam->mColors[19];
        currentLight->mColors[16] = lightParam->mColors[16];
        currentLight->mColors[17] = colors13;
        currentLight->mColors[18] = colors14;
        currentLight->mColors[19] = colors15;
        currentLight->mDirection = lightParam->mDirection;
        currentLight->mIsCameraFollow = lightParam->mIsCameraFollow;
        mInterpolateCount = 0;
        mPreviousLight = NULL;
    }
    drawer->updateLight(this);
}

void al::ActorLightCtrl::update(al::ExecutorActorModelDrawBase* drawer)
{
    if (!mTransPtr) return;
    al::AreaLight* areaLight = al::getLightDirector()->findAreaLight(*mTransPtr, NULL);
    al::AreaLight* areaLight2 = mAreaLight;
    if (areaLight2 != areaLight) {
        if (areaLight2) {
            ActorLightType lightType = mLightType;
            al::LightParam* lightParam = lightType == cActorLightType_Terrain || lightType == cActorLightType_TerrainConst5 ? &mMapLight->mLight : lightType == cActorLightType_Player ? &areaLight2->mPlayerLight : lightType == cActorLightType_Chara ? &areaLight2->mCharaLight : &areaLight2->mObjLight;
            mPreviousLight = lightParam;
            al::LightParam* currentLight = mCurrentLight;
            f32 colors = lightParam->mColors[1];
            f32 colors2 = lightParam->mColors[2];
            f32 colors3 = lightParam->mColors[3];
            currentLight->mColors[0] = lightParam->mColors[0];
            currentLight->mColors[1] = colors;
            currentLight->mColors[2] = colors2;
            currentLight->mColors[3] = colors3;
            f32 colors4 = lightParam->mColors[5];
            f32 colors5 = lightParam->mColors[6];
            f32 colors6 = lightParam->mColors[7];
            currentLight->mColors[4] = lightParam->mColors[4];
            currentLight->mColors[5] = colors4;
            currentLight->mColors[6] = colors5;
            currentLight->mColors[7] = colors6;
            f32 colors7 = lightParam->mColors[9];
            f32 colors8 = lightParam->mColors[10];
            f32 colors9 = lightParam->mColors[11];
            currentLight->mColors[8] = lightParam->mColors[8];
            currentLight->mColors[9] = colors7;
            currentLight->mColors[10] = colors8;
            currentLight->mColors[11] = colors9;
            f32 colors10 = lightParam->mColors[13];
            f32 colors11 = lightParam->mColors[14];
            f32 colors12 = lightParam->mColors[15];
            currentLight->mColors[12] = lightParam->mColors[12];
            currentLight->mColors[13] = colors10;
            currentLight->mColors[14] = colors11;
            currentLight->mColors[15] = colors12;
            f32 colors13 = lightParam->mColors[17];
            f32 colors14 = lightParam->mColors[18];
            f32 colors15 = lightParam->mColors[19];
            currentLight->mColors[16] = lightParam->mColors[16];
            currentLight->mColors[17] = colors13;
            currentLight->mColors[18] = colors14;
            currentLight->mColors[19] = colors15;
            currentLight->mDirection = lightParam->mDirection;
            currentLight->mIsCameraFollow = lightParam->mIsCameraFollow;
        }
        mAreaLight = areaLight;
        mInterpolateStep = areaLight->mInterpolateStep;
        mInterpolateCount = 0;
        drawer->updateLight(this);
    }
    updateInterpolation(drawer);
}

al::ActorLightCtrl::ActorLightCtrl()
{
    mLightType = cActorLightType_Terrain;
    field<s32>(this, 0x4) = 0;
    field<s32>(this, 0x8) = 1;
    mTransPtr = NULL;
    mAreaLight = NULL;
    mPreviousLight = NULL;
    void* lightParam = operator new(0x60);
    void* newLightParam = lightParam;
    if (newLightParam) {
        lightParam = newLightParam;
        new (lightParam) al::LightParam(al::getDefaultLightParam());
    }
    mCurrentLight = (al::LightParam*)lightParam;
    mInterpolateStep = -1;
    mInterpolateCount = -1;
    mMapLight = NULL;
}

void al::NerveStateCtrl::startState(al::Nerve* nerve)
{
    al::NerveStateInfo* nerveStateInfo;
    s32 stateNum = mStateNum;
    s32 i = 0;
    if (stateNum > 0) {
        al::NerveStateInfo* states = mStates;
        do {
            nerveStateInfo = &states[i];
            if (nerveStateInfo->mNerve == nerve) goto LF;
            i++;
        } while (stateNum > i);
    }
    nerveStateInfo = NULL;
LF:;
    mCurrentState = nerveStateInfo;
    if (!nerveStateInfo) return;
    al::NerveStateBase* state = nerveStateInfo->mState;
    state->appear();
}

void al::NerveStateCtrl::tryEndCurrentState()
{
    al::NerveStateInfo* currentState = mCurrentState;
    if (currentState) {
        al::NerveStateBase* state = currentState->mState;
        if (!state->mIsDead) {
            state->kill();
            mCurrentState = NULL;
        }
    }
}

bool al::updateNerveState(al::IUseNerve* user)
{
    return user->getNerveKeeper()->mStateCtrl->updateCurrentState();
}

bool al::NerveStateCtrl::updateCurrentState()
{
    al::NerveStateInfo* currentState = mCurrentState;
    if (!currentState) return (s32)currentState;
    al::NerveStateBase* state = currentState->mState;
    return state->update();
}

void al::initNerveState(al::IUseNerve* user, al::NerveStateBase* state, al::Nerve* nerve, const char* name)
{
    state->init();
    al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
    al::NerveStateCtrl* stateCtrl = nerveKeeper->mStateCtrl;
    s32 stateNum = stateCtrl->mStateNum;
    al::NerveStateInfo* stateInfo = &stateCtrl->mStates[stateNum];
    stateInfo->mState = state;
    stateInfo->mNerve = nerve;
    stateInfo->mName = name;
    stateCtrl->mStateNum++;
}

al::NerveStateCtrl::NerveStateCtrl(s32 maxStateNum)
{
    mMaxStateNum = maxStateNum;
    mStateNum = 0;
    mStates = NULL;
    mCurrentState = NULL;
    mStates = (al::NerveStateInfo*)operator new[](maxStateNum * 0xC);
    s32 i = 0;
    if (mMaxStateNum > 0) {
        do {
            al::NerveStateInfo* states = mStates;
            s32 wordIndex = i * 3;
            i++;
            field<s32>(states, wordIndex * 4) = 0;
            s32 state = (s32)((u8*)states + wordIndex * 4);
            field<s32>(state, 0x4) = 0;
            field<s32>(state, 0x8) = 0;
        } while (mMaxStateNum > i);
    }
}

bool al::tryGetRailIter(al::ByamlIter* railIter, const al::ByamlIter& iter)
{
    bool isExist = ((al::ByamlIter&)iter).tryGetIterByKey(railIter, "Rail");
    if (!isExist) return isExist;
    return railIter->isTypeContainer();
}

void al::ActionSeCtrl::update(f32 frame, f32 frameRate)
{
    if (frameRate != 0.0f) {
        al::ActionSeList* currentList = mCurrentList;
        if (currentList) currentList->update(mAudioKeeper, frame, frameRate);
    }
}

al::ActionSeCtrl* al::ActionSeCtrl::tryCreate(al::AudioKeeper* audioKeeper)
{
    if (audioKeeper) {
        al::SeActionHolder* actionHolder = audioKeeper->mActionHolder;
        if (actionHolder) {
            void* seCtrl = operator new(0x18);
            if (!seCtrl) return NULL;
            field<s32>(seCtrl, 0x0) = 0;
            field<s32>(seCtrl, 0x4) = 0;
            field<s32>(seCtrl, 0x8) = 0;
            field<s32>(seCtrl, 0xC) = 0;
            field<s32>(seCtrl, 0x10) = 0;
            field<s32>(seCtrl, 0x14) = (s32)audioKeeper;
            al::SeActionHolder* actionHolder2 = audioKeeper->mActionHolder;
            field<s32>(seCtrl, 0x0) = (s32)actionHolder2;
            s32 ptrNum = actionHolder2->mActionInfos.mPtrNum;
            sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)((u8*)seCtrl + 0x4), ptrNum, NULL, 4);
            for (s32 i = 0; i < ptrNum; i++) {
                al::SoundActionInfo* soundActionInfo = actionHolder2->getActionInfo(i);
                al::ActionSeList* seList = new al::ActionSeList(soundActionInfo);
                s32 listNum = field<s32>(seCtrl, 0x4);
                if (listNum < field<s32>(seCtrl, 0x8)) {
                    field<s32>(field<s32>(seCtrl, 0xC), listNum * 4) = (s32)seList;
                    field<s32>(seCtrl, 0x4)++;
                }
            }
            actionHolder = (al::SeActionHolder*)seCtrl;
        }
        return (al::ActionSeCtrl*)actionHolder;
    }
    return NULL;
}

// A table's name says what it is for: "...[Movement]" updates, "...[Draw]" draws.
void al::registerExecutorActor(al::LiveActor* actor, al::ExecuteDirector* director, const char* updateTableName, const char* drawTableName)
{
    if (!actor->mActorExecuteInfo) {
        actor->mActorExecuteInfo = new al::ActorExecuteInfo(director->mRequestKeeper);
    }
    if (!al::isEqualSubString(updateTableName, "Draw")) director->mUpdateTable->registerActor(actor, updateTableName);
    if (!al::isEqualSubString(drawTableName, "Movement")) {
        for (s32 i = 0; director->mDrawTableNum > i; i++) {
            director->mDrawTables[i]->tryRegisterActor(actor, drawTableName);
        }
    }
}

void al::HitSensorKeeper::attackSensor()
{
    for (s32 i = 0; mSensorNum > i; i++) {
        al::HitSensor* sensors = mSensors[i];
        for (s32 j = 0; sensors->mSensorNum > j; j++) {
            al::HitSensor* sensors2 = sensors->mSensors[j];
            if (!sensors2->mParentActor->mFlags.mIsDead) {
                al::LiveActor* parentActor = sensors->mParentActor;
                parentActor->attackSensor(sensors, sensors2);
            }
        }
    }
}

void alSensorFunction::clearHitSensors(al::LiveActor* actor)
{
    al::HitSensorKeeper* hitSensorKeeper = actor->mHitSensorKeeper;
    s32 i = 0;
    if (hitSensorKeeper->mSensorNum > 0) {
        do {
            al::HitSensor* sensors = hitSensorKeeper->mSensors[i];
            i++;
            sensors->mSensorNum = 0;
        } while (hitSensorKeeper->mSensorNum > i);
    }
}

void al::ExecutorActorModelDrawBase::setModelInfo(nw::gfx::Model* model, s32 resModel, s32 resFile, s32 a4, al::ActorLightCtrl* lightCtrl)
{
    mModel = model;
    mResModel = (nw::gfx::ResModel*)resModel;
    mResFile = (nw::gfx::ResGraphicsFile**)resFile;
    mRenderContext = (nw::gfx::RenderContext*)a4;
    mLightType = lightCtrl ? lightCtrl->mLightType : 0;
    if (!lightCtrl) {
    }
}

void al::ActionEffectCtrl::update(f32 frame, f32 frameRate)
{
    for (s32 i = 0; mInfoNum > i; i++) {
        al::ActionEffectInfo* actionEffectInfo = &mInfos[i];
        if (actionEffectInfo->mIsActive) {
            if (alAnimFunction::checkPass(frame, frameRate, (f32)actionEffectInfo->mActionInfo->mStartFrame)) al::tryEmitEffect(mUser, actionEffectInfo->mEffectName, NULL);
            if (alAnimFunction::checkPass(frame, frameRate, (f32)actionEffectInfo->mActionInfo->mEndFrame)) al::tryDeleteEffect(mUser, actionEffectInfo->mEffectName);
        }
    }
}

al::ActionEffectCtrl* al::ActionEffectCtrl::tryCreate(al::IUseEffectKeeper* user)
{
    if (!user->getEffectKeeper()) return NULL;

    al::EffectKeeper* keeper = user->getEffectKeeper();
    s32 actionNum = 0;
    for (s32 i = 0; i < keeper->mEffectNum; i++) actionNum += keeper->mEffects[i]->mInfo->mActionNum;
    if (actionNum <= 0) return NULL;

    al::ActionEffectCtrl* ctrl = (al::ActionEffectCtrl*)operator new(sizeof(al::ActionEffectCtrl));
    if (!ctrl) return NULL;
    ctrl->mUser = user;
    ctrl->mActionName = NULL;
    ctrl->mInfoNum = 0;
    ctrl->mInfos = NULL;

    keeper = user->getEffectKeeper();
    s32 infoNum = 0;
    for (s32 i = 0; i < keeper->mEffectNum; i++) infoNum += keeper->mEffects[i]->mInfo->mActionNum;
    ctrl->mInfoNum = infoNum;
    void* infos = operator new[](infoNum * sizeof(al::ActionEffectInfo));
    if (infos) constructArray(infos, (void*)&construct<al::ActionEffectInfo>, sizeof(al::ActionEffectInfo), infoNum);
    ctrl->mInfos = (al::ActionEffectInfo*)infos;

    s32 infoIndex = 0;
    for (s32 i = 0; i < keeper->mEffectNum; i++) {
        al::EffectInfo* effectInfo = keeper->mEffects[i]->mInfo;
        for (s32 j = 0; j < effectInfo->mActionNum; j++, infoIndex++) {
            al::ActionEffectInfo* info = &ctrl->mInfos[infoIndex];
            info->mActionInfo = &effectInfo->mActionInfos[j];
            info->mEffectName = effectInfo->mName;
        }
    }
    return ctrl;
}

al::EffectActionInfo::EffectActionInfo()
{
    mActionName = NULL;
    mStartFrame = 0;
    mEndFrame = -1;
    mIsKeepEmitter = false;
    field<s32>(this, 0x10) = 0;
}

void al::ExecutorActorExecuteBase::registerActor(al::LiveActor* actor)
{
    mActorNum++;
    al::ActorExecuteInfo* actorExecuteInfo = actor->mActorExecuteInfo;
    actorExecuteInfo->mUpdaters[actorExecuteInfo->mUpdaterNum] = this;
    actorExecuteInfo->mUpdaterNum++;
}

void al::ActorExecuteInfo::setDrawer(al::ExecutorActorModelDrawBase* drawer)
{
    mDrawer = drawer;
}

al::ActorExecuteInfo::ActorExecuteInfo(al::ExecuteRequestKeeper* requestKeeper)
{
    mRequestKeeper = requestKeeper;
    mUpdaterNum = 0;
    mDrawer = NULL;
    mUpdaters[0] = NULL;
    mUpdaters[1] = NULL;
    mUpdaters[2] = NULL;
    mUpdaters[3] = NULL;
}

al::ActorParamHolder* al::ActorParamHolder::tryCreate(al::LiveActor* actor)
{
    void* p = (void*)al::isExistModel(actor);
    if (p) {
        p = (void*)al::isExistModelResourceYaml(actor, data_003F0298, NULL);
        if (p) {
            p = operator new(8);
            if (p) {
                void* p2 = p;
                field<s32>(p, 0x0) = 0;
                field<s32>(p, 0x4) = 0;
                al::getModelResource(actor);
                al::ByamlIter paramsIter(al::getModelResourceYaml(actor, data_003F0298, NULL));
                s32 size = paramsIter.getSize();
                field<s32>(p2, 0x0) = size;
                void* p4 = operator new[](size * 0xC);
                if (p4) constructArray(p4, (void*)&construct<al::ActorParamInfo>, 0xC, size);
                field<s32>(p2, 0x4) = (s32)p4;
                for (s32 i = 0; field<s32>(p2, 0x0) > i; i++) {
                    const char**param = (const char**)(field<s32>(p2, 0x4) + i * 0xC);
                    al::ByamlIter paramIter;
                    paramsIter.tryGetIterByIndex(&paramIter, i);
                    paramIter.tryGetStringByKey(param, "ParamName");
                    al::ByamlIter s32Iter;
                    if (!paramIter.tryGetIterByKey(&s32Iter, "S32")) {
                        if (!paramIter.tryGetIterByKey(&s32Iter, "F32")) {
                            if (!paramIter.tryGetIterByKey(&s32Iter, "ActorParamMove")) {
                                if (!paramIter.tryGetIterByKey(&s32Iter, "ActorParamJump")) {
                                    if (!paramIter.tryGetIterByKey(&s32Iter, "ActorParamSight")) {
                                        if (paramIter.tryGetIterByKey(&s32Iter, "ActorParamRebound")) {
                                            param[1] = (const char*)5;
                                            void* reboundParam = operator new(0xC);
                                            s32Iter.tryGetFloatByKey((f32*)reboundParam, "ReboundRate");
                                            s32Iter.tryGetFloatByKey((f32*)((u8*)reboundParam + 0x4), "SpeedMinToRebound");
                                            s32Iter.tryGetFloatByKey((f32*)((u8*)reboundParam + 0x8), "FrictionH");
                                            param[2] = (const char*)reboundParam;
                                        }
                                    } else {
                                        param[1] = (const char*)4;
                                        void* sightParam = operator new(0xC);
                                        s32Iter.tryGetFloatByKey((f32*)sightParam, "Distance");
                                        s32Iter.tryGetFloatByKey((f32*)((u8*)sightParam + 0x4), "DegreeH");
                                        s32Iter.tryGetFloatByKey((f32*)((u8*)sightParam + 0x8), "DegreeV");
                                        param[2] = (const char*)sightParam;
                                    }
                                } else {
                                    param[1] = (const char*)3;
                                    void* jumpParam = operator new(8);
                                    s32Iter.tryGetFloatByKey((f32*)jumpParam, "SpeedFront");
                                    s32Iter.tryGetFloatByKey((f32*)((u8*)jumpParam + 0x4), "SpeedUp");
                                    param[2] = (const char*)jumpParam;
                                }
                            } else {
                                param[1] = (const char*)2;
                                void* moveParam = operator new(16);
                                s32Iter.tryGetFloatByKey((f32*)moveParam, "MoveAccel");
                                s32Iter.tryGetFloatByKey((f32*)((u8*)moveParam + 0x4), "Gravity");
                                s32Iter.tryGetFloatByKey((f32*)((u8*)moveParam + 0x8), "MoveFriction");
                                s32Iter.tryGetFloatByKey((f32*)((u8*)moveParam + 0xC), "TurnSpeedDegree");
                                param[2] = (const char*)moveParam;
                            }
                        } else {
                            param[1] = (const char*)1;
                            s32Iter.tryGetFloatByKey((f32*)&param[2], "ParamF32");
                        }
                    } else {
                        param[1] = NULL;
                        s32Iter.tryGetIntByKey((s32*)&param[2], "ParamS32");
                    }
                }
                return (al::ActorParamHolder*)p2;
            }
        }
    }
    return (al::ActorParamHolder*)p;
}

void al::ShadowMaskBase::initExecutorAndScale(const al::ActorInitInfo& info, const char* executorName)
{
    sead::Vector3f vector;
    f32 z;
    al::initExecutor(this, info, executorName);
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
    z = mSize.z;
    copy<2>(&vector, &mSize);
    vector.z = z;
    multiplyComponents(&vector, &vector, &mSizeRate);
    sead::Vector3f* scalePtr = mScalePtr;
    if (scalePtr) multiplyComponents(&vector, &vector, scalePtr);
    al::setScale(this, vector);
    makeActorDead();
}

void al::ShadowMaskBase::appear()
{
    if (mIsInvalid) return;
    al::LiveActor::appear();
}

void al::syncCollisionMtx(al::LiveActor* actor, sead::Matrix34f* mtx)
{
    sead::Matrix34f matrix;
    al::CollisionParts* collisionParts = actor->mCollisionParts;
    if (collisionParts->mIsValid) {
        if (collisionParts->mSyncMtx) {
            collisionParts->syncMtx();
            return;
        }
        if (mtx) {
            collisionParts->syncMtx(*mtx);
            return;
        }
        al::makeMtxSRT(&matrix, actor);
        collisionParts->syncMtx(matrix);
    }
}

bool al::tryGetByamlColor(sead::Color4f* color, const al::ByamlIter& iter, const char* key)
{
    f32 b30[6];
    new (&b30[4]) al::ByamlIter();
    s32 isExist = ((al::ByamlIter&)iter).tryGetIterByKey((al::ByamlIter*)&b30[4], key);
    if (isExist != 0) {
        b30[0] = 0.0f;
        s32 isFound = 0;
        if (((al::ByamlIter*)&b30[4])->tryGetFloatByKey((f32*)b30, (const char*)data_003A2758)) isFound = 1;
        b30[1] = 0.0f;
        if (((al::ByamlIter*)&b30[4])->tryGetFloatByKey(&b30[1], (const char*)data_003A275C)) isFound = 1;
        b30[2] = 0.0f;
        if (((al::ByamlIter*)&b30[4])->tryGetFloatByKey(&b30[2], (const char*)data_003A2760)) isFound = 1;
        b30[3] = 0.0f;
        bool isFoundAlpha = ((al::ByamlIter*)&b30[4])->tryGetFloatByKey(&b30[3], (const char*)data_003A2764);
        f32 x = b30[0];
        f32 green = b30[1];
        f32 blue = b30[2];
        f32 alpha = b30[3];
        if (isFoundAlpha) isFound = 1;
        color->r = x;
        color->g = green;
        color->b = blue;
        color->a = alpha;
        color->clamp();
        isExist = isFound;
    }
    return isExist;
}

bool al::tryGetByamlIntV3f(sead::Vector3f* vector, const al::ByamlIter& iter, const char* key)
{
    s32 xValue;
    s32 yValue;
    s32 zValue[2];
    al::ByamlIter vectorIter;
    s32 isExist = ((al::ByamlIter&)iter).tryGetIterByKey(&vectorIter, key);
    if (isExist != 0) {
        s32 isFound = 0;
        xValue = 0;
        if (vectorIter.tryGetIntByKey(&xValue, (const char*)data_003A274C)) isFound = 1;
        yValue = 0;
        if (vectorIter.tryGetIntByKey(&yValue, (const char*)data_003A2750)) isFound = 1;
        field<s32>(zValue, 0x0) = 0;
        bool isFoundZ = vectorIter.tryGetIntByKey((s32*)zValue, (const char*)data_003A2754);
        f32 xValue2 = flt(xValue);
        f32 yValue2 = flt(yValue);
        f32 x = field<f32>(zValue, 0x0);
        if (isFoundZ) isFound = 1;
        isExist = isFound;
        vector->x = xValue2;
        vector->y = yValue2;
        vector->z = x;
    }
    return isExist;
}

void al::writeCommandBufferSize(u32* command, u32 size)
{
    *command = (s32)size >> 3;
}

al::ActionBgmInfo::ActionBgmInfo()
{
    mActionName = NULL;
    mStartFrame = 0;
    mBgmName = NULL;
    mIsBgmStop = false;
    mBgmFadeStep = 0;
    mIsPlayLineStar = false;
    mIsActive = false;
    mIsDone = false;
}

void al::ActorActionKeeper::update()
{
    f32 x5;
    f32 x10;
    if ((mEffectCtrl || mSeCtrl || mBgmCtrl || mPadAndCameraCtrl) && (!mNerveActionCtrl || !al::isNewNerve(mActor))) {
        al::LiveActor* actor = mActor;
        if (!mNerveActionCtrl) {
            x5 = al::getActionFrame(actor);
        } else {
            al::NerveKeeper* nerveKeeper = actor->getNerveKeeper();
            x5 = (f32)(nerveKeeper->mStep - 1);
        }
        f32 frame = x5;
        if (!mNerveActionCtrl) {
            x10 = al::getActionFrameRate(mActor);
        } else {
            x10 = 1.0f;
        }
        f32 frameRate = x10;
        al::ActionFlagCtrl* flagCtrl = mFlagCtrl;
        if (flagCtrl) flagCtrl->update(frame, frameRate);
        al::ActionEffectCtrl* effectCtrl = mEffectCtrl;
        if (effectCtrl) effectCtrl->update(frame, frameRate);
        al::ActionSeCtrl* seCtrl = mSeCtrl;
        if (seCtrl) seCtrl->update(frame, frameRate);
        al::ActionBgmCtrl* bgmCtrl = mBgmCtrl;
        if (bgmCtrl) bgmCtrl->update(frame, frameRate);
        al::ActionPadAndCameraCtrl* padAndCameraCtrl = mPadAndCameraCtrl;
        if (padAndCameraCtrl) padAndCameraCtrl->update(frame, frameRate);
    }
}

void al::ActorActionKeeper::startAction(const char* actionName)
{
    al::ActionFlagCtrl* flagCtrl = mFlagCtrl;
    if (flagCtrl) flagCtrl->startAction(actionName);
    al::ActionEffectCtrl* effectCtrl = mEffectCtrl;
    if (effectCtrl) effectCtrl->startAction(actionName);
    if (mSeCtrl) mSeCtrl->startAction(actionName);
    al::ActionBgmCtrl* bgmCtrl = mBgmCtrl;
    if (bgmCtrl) bgmCtrl->startAction(actionName);
    al::ActionPadAndCameraCtrl* padAndCameraCtrl = mPadAndCameraCtrl;
    if (!padAndCameraCtrl) return;
    padAndCameraCtrl->startAction(actionName);
}

void al::ActorActionKeeper::init()
{
    al::ActionFlagCtrl* flagCtrl = mFlagCtrl;
    if (!flagCtrl) return;
    flagCtrl->init();
}

al::ActorActionKeeper* al::ActorActionKeeper::tryCreate(al::LiveActor* actor, const char* modelName, const char* suffix, const char* hitReactionFileName)
{
    al::ActionSeCtrl* actionSeCtrl;
    const char* modelBaseName = al::createStringIfInStack(al::getBaseName(modelName));
    al::ActionAnimCtrl* actionAnimCtrl = al::ActionAnimCtrl::tryCreate(actor, modelBaseName, suffix);
    al::NerveKeeper* actionCtrl = actor->getNerveKeeper();
    if (actionCtrl) {
        al::NerveKeeper* nerveKeeper_ = actor->getNerveKeeper();
        actionCtrl = (al::NerveKeeper*)nerveKeeper_->mActionCtrl;
    }
    al::NerveKeeper* nerveActionCtrl = actionCtrl;
    al::ActionFlagCtrl* actionFlagCtrl = al::ActionFlagCtrl::tryCreate(actor, suffix);
    al::IUseEffectKeeper* iUseEffectKeeper = (al::IUseEffectKeeper*)(void*)actor;
    if (iUseEffectKeeper) iUseEffectKeeper = &((al::IUseEffectKeeper&)*actor);
    al::ActionEffectCtrl* actionEffectCtrl = al::ActionEffectCtrl::tryCreate(iUseEffectKeeper);
    if (!actor->mModelKeeper) {
        actionSeCtrl = NULL;
    } else {
        actionSeCtrl = al::ActionSeCtrl::tryCreate(actor->getAudioKeeper());
    }
    al::ActionBgmCtrl* actionBgmCtrl = al::ActionBgmCtrl::tryCreate(actor);
    al::ActionPadAndCameraCtrl* actionPadAndCameraCtrl = al::ActionPadAndCameraCtrl::tryCreate(actor, al::getTransPtr(actor));
    al::ActorHitReactionCtrl* actorHitReactionCtrl = al::ActorHitReactionCtrl::tryCreate(actor, suffix, hitReactionFileName);
    al::ActorParamHolder* actorParamHolder = al::ActorParamHolder::tryCreate(actor);
    void* actionKeeper = (void*)((s32)actionAnimCtrl | (s32)actionEffectCtrl | (s32)actionSeCtrl | (s32)actionBgmCtrl | (s32)actionPadAndCameraCtrl | (s32)actorHitReactionCtrl | (s32)actorParamHolder);
    if (actionKeeper) {
        actionKeeper = operator new(0x2C);
        if (actionKeeper) {
            field<s32>(actionKeeper, 0x0) = (s32)actor;
            field<s32>(actionKeeper, 0x4) = (s32)modelBaseName;
            field<s32>(actionKeeper, 0x8) = (s32)actionAnimCtrl;
            field<s32>(actionKeeper, 0xC) = (s32)nerveActionCtrl;
            field<s32>(actionKeeper, 0x10) = (s32)actionFlagCtrl;
            field<s32>(actionKeeper, 0x14) = (s32)actionEffectCtrl;
            field<s32>(actionKeeper, 0x18) = (s32)actionSeCtrl;
            field<s32>(actionKeeper, 0x1C) = (s32)actionBgmCtrl;
            field<s32>(actionKeeper, 0x20) = (s32)actionPadAndCameraCtrl;
            field<s32>(actionKeeper, 0x24) = (s32)actorHitReactionCtrl;
            field<s32>(actionKeeper, 0x28) = (s32)actorParamHolder;
        }
    }
    return (al::ActorActionKeeper*)actionKeeper;
}

void al::ClippingActorHolder::setClippingInfo(al::LiveActor* actor, sead::Vector3f* transPtr, f32 radius)
{
    al::ClippingActorInfo* actorInfo = mTargetList->tryFind(actor);
    if (!actorInfo) {
        actorInfo = mDeadList->tryFind(actor);
        if (!actorInfo) {
            actorInfo = mGroupTargetList->tryFind(actor);
            if (!actorInfo) actorInfo = mInvalidList->find(actor, NULL);
        }
    }
    actorInfo->setTypeSphere(transPtr, radius);
}

void al::ClippingActorInfo::setTypeSphere(sead::Vector3f* transPtr, f32 radius)
{
    mRadius = radius;
    if (transPtr) {
        mTransPtr = transPtr;
    } else {
        mTransPtr = al::getTransPtr(mActor);
    }
}

al::ClippingActorInfo::ClippingActorInfo(al::LiveActor* actor)
{
    mActor = actor;
    mTransPtr = NULL;
    mNearClipDistance = data_003F120C;
    mGroupId = -1;
    mFarClipFlag = 1;
    mViewId = -1;
    mViewFlag = NULL;
    mRadius = data_003F1210;
    mTransPtr = al::getTransPtr(actor);
}

void al::CollisionDirector::getSphereHitInfoBuffer(al::SphereHitInfo** hitInfos, u32* maxHitInfoNum)
{
    *hitInfos = mSphereHitInfoBuffer;
    *maxHitInfoNum = 32;
}

void al::splitStringAtColon(sead::SafeString* head, sead::SafeString* tail, const sead::SafeString& string)
{
    s32 length = al::findColonIndex(string);
    void* work = NULL;
    if (length > 0) {
        void* newWork = operator new(0xC);
        if (!newWork) {
            work = NULL;
        } else {
            void* buffer = allocFromHeap(length + 1, NULL, 4);
            if (buffer) memset(buffer, 0, length + 1);
            field<s32>(newWork, 0x4) = (s32)buffer;
            field<s32>(newWork, 0x0) = (s32)data_003DA510;
            field<s32>(newWork, 0x8) = length + 1;
            if (length + 1 <= 0) {
                field<s32>(newWork, 0x4) = 0;
                field<s32>(newWork, 0x8) = 0;
            } else {
                field<u8>(length, field<s32>(newWork, 0x4)) = 0;
            }
            field<s32>(newWork, 0x0) = (s32)data_003DA190;
            field<u8>(field<s32>(newWork, 0x4), 0x0) = 0;
            work = newWork;
        }
    }
    al::splitString(head, (sead::BufferedSafeString*)work, tail, string, length);
}

s32 al::getAreaChildrenNum(const al::ByamlIter& iter)
{
    al::ByamlIter byamlIter;
    s32 size = ((al::ByamlIter&)iter).tryGetIterByKey(&byamlIter, "AreaChildren");
    if (size != 0) size = byamlIter.getSize();
    return size;
}

void al::AnimInterpTable::init(const char* archivePath)
{
    s32 b84;
    const char* b78;
    s32 b60[3];
    sead::StrTreeMapNode* strTreeMapNode;
    al::Resource* resource = al::findOrCreateResource(archivePath);
    if (resource->isExistFile("AnimInterp.byml")) {
        al::ByamlIter byamlIter(resource->getByml("AnimInterp"));
        s32 size = byamlIter.getSize();
        sead::StrTreeMap* interpFrames = mInterpFrames;
        if (size > 0) {
            void* p2 = allocFromHeap(size * 0x64, NULL, 4);
            if (p2) {
                interpFrames->mMaxNodeNum = size;
                interpFrames->mFreeNodes = (sead::StrTreeMapNode*)p2;
                if (size - 1 > 0) {
                    s32 v5 = 0;
                    s32 v6 = size - 1;
                    do {
                        v6--;
                        field<s32>(p2, v5 * 4) = (s32)((u8*)p2 + v5 * 4 + 0x64);
                        v5 += 0x19;
                    } while (v6 != 0);
                }
                field<s32>(p2, size * 100 - 0x64) = 0;
                interpFrames->mWork = p2;
            }
        }
        byamlIter.tryGetIntByKey(&mDefaultInterpFrame, "Default");
        s32 i = 0;
        if (byamlIter.getSize() > 0) {
            do {
                b78 = NULL;
                b84 = -1;
                if (al::tryGetByamlIntAndKeyByIndex(&b78, &b84, byamlIter, i) && !al::isEqualString("Default", b78)) {
                    s32 v11 = (s32)b78;
                    sead::StrTreeMap* interpFrames2 = mInterpFrames;
                    if (interpFrames2->mMaxNodeNum <= interpFrames2->mNodeNum) {
                        void** p3 = interpFrames2->find_0024492C((const char*)v11);
                        if (p3) *p3 = (void*)b84;
                    } else {
                        sead::StrTreeMapNode* freeNodes = interpFrames2->mFreeNodes;
                        if (!freeNodes) {
                            strTreeMapNode = NULL;
                        } else {
                            interpFrames2->mFreeNodes = (sead::StrTreeMapNode*)freeNodes->unk0;
                            new (&freeNodes->mKey) sead::SafeString(&cEmptyString[0]);
                            freeNodes->mLeft = NULL;
                            freeNodes->mRight = NULL;
                            freeNodes->mColor = cTreeMapNodeColor_Red;
                            freeNodes->unk0 = (S_001072F0__0*)data_003D94EC;
                            freeNodes->mValue = (void*)b84;
                            freeNodes->mMap = interpFrames2;
                            field<s32>(b60, 0x4) = (s32)freeNodes->mKeyBuffer;
                            field<s32>(b60, 0x8) = 0x41;
                            field<s32>(b60, 0x0) = (s32)data_003DA510;
                            field<u8>(field<s32>(b60, 0x4), 0x40) = 0;
                            ((sead::BufferedSafeString*)b60)->copy((const char*)v11);
                            strTreeMapNode = freeNodes;
                            freeNodes->mKey.mStringTop = (const char*)field<s32>(b60, 0x4);
                        }
                        interpFrames2->mNodeNum++;
                        sead::StrTreeMapNode* strTreeMapNode2 = interpFrames2->insert(interpFrames2->mRoot, strTreeMapNode);
                        interpFrames2->mRoot = strTreeMapNode2;
                        strTreeMapNode2->mColor = cTreeMapNodeColor_Black;
                    }
                }
                i++;
            } while (byamlIter.getSize() > i);
        }
    }
}

void al::AnimPlayerSkl::cancelInterp()
{
    mInterpTable->cancelInterp();
}

void al::ShadowVolume::initShadowMask(const al::ActorInitInfo& info, const char* executorName)
{
    initExecutorAndScale(info, executorName);
}

void al::ShadowVolume::updateShadowMask()
{
    control();
}

void al::SphereInterpolator::calcInterpPos(sead::Vector3f* position)
{
    position->setMulAdd(mRate, mMove, mStartPosition);
}

al::LightParam& al::getDefaultLightParam()
{
    return sDefaultMapLightParam;
}

al::ClippingActorInfo* al::ClippingActorHolder::registerActor(al::LiveActor* actor)
{
    al::ClippingActorInfo* actorInfo;
    actor->mFlags.mIsInvalidClipping = false;
    actorInfo = new al::ClippingActorInfo(actor);
    mDeadList->add(actorInfo);
    mActorNum++;
    return actorInfo;
}

al::ClippingActorInfo* al::ClippingActorHolder::initGroupClipping(al::LiveActor* actor, s32 groupId)
{
    al::ClippingActorInfo* actorInfo = NULL;
    if (!mTargetList->isExist(actor)) {
        if (!mDeadList->isExist(actor)) {
            if (mInvalidList->isExist(actor)) {
                actorInfo = mInvalidList->remove(actor);
                mGroupTargetList->add(actorInfo);
                if (actor->mFlags.mIsClipped) actor->endClipped();
            }
        } else {
            actorInfo = mDeadList->find(actor, NULL);
        }
    } else {
        actorInfo = mTargetList->remove(actor);
        mGroupTargetList->add(actorInfo);
    }
    actorInfo->mGroupId = groupId;
    return actorInfo;
}

void al::ClippingActorHolder::invalidateClipping(al::LiveActor* actor)
{
    al::ClippingActorInfo* actorInfo;
    actor->mFlags.mIsInvalidClipping = true;
    if (!actor->mFlags.mIsDead) {
        if (!mTargetList->isExist(actor)) {
            actorInfo = mGroupTargetList->remove(actor);
        } else {
            actorInfo = mTargetList->remove(actor);
        }
    } else {
        actorInfo = mDeadList->remove(actor);
    }
    mInvalidList->add(actorInfo);
    if (!actor->mFlags.mIsClipped) return;
    actor->endClipped();
}

void alClippingFunction::addToClippingTarget(al::LiveActor* actor)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mClippingDirector->mActorHolder->addToClippingTarget(actor);
}

void al::ClippingActorHolder::addToClippingTarget(al::LiveActor* actor)
{
    bool isInvalidClipping = actor->mFlags.mIsInvalidClipping;
    if (!isInvalidClipping) {
        isInvalidClipping = mTargetList->isExist(actor);
        if (!isInvalidClipping) {
            isInvalidClipping = mGroupTargetList->isExist(actor);
            if (!isInvalidClipping) {
                al::ClippingActorInfo* actorInfo = mDeadList->remove(actor);
                if (!actorInfo->isGroupClipping()) {
                    mTargetList->add(actorInfo);
                    return;
                }
                mGroupTargetList->add(actorInfo);
            }
        }
    }
}

void al::setNearClipDistance(al::LiveActor* actor, f32 distance)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::ClippingActorHolder* actorHolder = liveActorKit->mClippingDirector->mActorHolder;
    al::ClippingActorInfo* actorInfo = actorHolder->mTargetList->tryFind(actor);
    if (!actorInfo) {
        actorInfo = actorHolder->mDeadList->tryFind(actor);
        if (!actorInfo) {
            actorInfo = actorHolder->mGroupTargetList->tryFind(actor);
            if (!actorInfo) actorInfo = actorHolder->mInvalidList->find(actor, NULL);
        }
    }
    actorInfo->mNearClipDistance = distance;
}

void alClippingFunction::removeFromClippingTarget(al::LiveActor* actor)
{
    al::ClippingActorInfo* actorInfo;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::ClippingActorHolder* clippingActorHolder = liveActorKit->mClippingDirector->mActorHolder;
    bool isInvalidClipping = actor->mFlags.mIsInvalidClipping;
    if (!isInvalidClipping) {
        isInvalidClipping = clippingActorHolder->mDeadList->isExist(actor);
        if (!isInvalidClipping) {
            if (!clippingActorHolder->mGroupTargetList->isExist(actor)) {
                actorInfo = clippingActorHolder->mTargetList->remove(actor);
            } else {
                actorInfo = clippingActorHolder->mGroupTargetList->remove(actor);
            }
            clippingActorHolder->mDeadList->add(actorInfo);
        }
    }
}

void al::ClippingDirector::initGroupClipping(al::LiveActor* actor, s32 groupId, s32 maxActorNum)
{
    if (groupId < 0) return;
    al::ClippingActorInfo* clippingActorInfo = mActorHolder->initGroupClipping(actor, groupId);
    mGroupHolder->registerInfo(clippingActorInfo, groupId, maxActorNum);
}

al::RailKeeper* al::tryCreateRailKeeper(const al::ByamlIter& iter)
{
    al::ByamlIter railIter;
    void* result = (void*)al::tryGetRailIter(&railIter, iter);
    if (result) {
        result = operator new(8);
        if (result) {
            field<s32>(result, 0x0) = 0;
            field<s32>(result, 0x4) = 0;
            void* railKeeper = result;
            al::Rail* rail = new al::Rail();
            field<s32>(railKeeper, 0x0) = (s32)rail;
            (rail)->init(railIter);
            field<s32>(railKeeper, 0x4) = (s32)new al::RailRider((al::Rail*)field<s32>(railKeeper, 0x0));
            result = railKeeper;
        }
    }
    return (al::RailKeeper*)result;
}

void al::walkAndTurnToTarget(al::LiveActor* actor, const sead::Vector3f& target, bool isAlongGround, f32 moveAccel, f32 gravity, f32 moveFriction, f32 turnSpeedDegree)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    vector2.setSub(target, al::getTrans(actor));
    vector = vector2;
    al::walkAndTurnToDirection(actor, al::getFrontPtr(actor), vector, isAlongGround, moveAccel, gravity, moveFriction, turnSpeedDegree);
}

al::ActionEffectInfo::ActionEffectInfo()
{
    mActionInfo = NULL;
    mEffectName = NULL;
    mIsActive = false;
}

al::ActionFlagSensorInfo::ActionFlagSensorInfo()
{
    mSensorName = NULL;
    mState = cActionFlagState_None;
    mStartFrame = -1;
    mEndFrame = -1;
}

al::ActorHitReactionCtrl* al::ActorHitReactionCtrl::tryCreate(al::LiveActor* actor, const char* suffix, const char* fileName)
{
    void* result = (void*)al::isExistModel(actor);
    if (result) {
        sead::FormatFixedSafeString<128> yamlName;
        if (!fileName) {
            al::createFileNameBySuffix(&yamlName, data_003F0294, suffix);
        } else {
            yamlName.format(fileName);
        }
        result = (void*)al::isExistModelResourceYaml(actor, yamlName.cstr(), NULL);
        if (result) {
            result = new al::ActorHitReactionCtrl(actor, suffix, fileName);
        }
    }
    return (al::ActorHitReactionCtrl*)result;
}

al::ActorHitReactionCtrl::ActorHitReactionCtrl(al::LiveActor* actor, const char* suffix, const char* fileName)
{
    mInfoNum = 0;
    mActor = actor;
    mInfos = NULL;
    sead::FormatFixedSafeString<128> yamlName;
    if (!fileName) {
        al::createFileNameBySuffix(&yamlName, data_003F0294, suffix);
    } else {
        yamlName.format(fileName);
    }
    al::ByamlIter infosIter(al::getModelResourceYaml(actor, yamlName.cstr(), NULL));
    s32 size = infosIter.getSize();
    mInfoNum = size;
    void* infos = operator new[](size * 7 << 2);
    if (infos) constructArray(infos, (void*)&construct<al::HitReactionInfo>, 0x1C, size);
    mInfos = (al::HitReactionInfo*)infos;
    for (s32 i = 0; mInfoNum > i; i++) {
        al::ByamlIter infoIter;
        infosIter.tryGetIterByIndex(&infoIter, i);
        al::HitReactionInfo* hitReactionInfo = &mInfos[i];
        infoIter.tryGetStringByKey(&hitReactionInfo->mReactionName, "ReactionName");
        infoIter.tryGetStringByKey(&hitReactionInfo->mEffectName, "EffectName");
        infoIter.tryGetStringByKey(&hitReactionInfo->mSoundName, "SoundName");
        infoIter.tryGetStringByKey(&hitReactionInfo->mCameraShakeName, "CameraShakeName");
        infoIter.tryGetIntByKey(&hitReactionInfo->mStopSceneFrame, "StopSceneFrame");
        infoIter.tryGetBoolByKey(&hitReactionInfo->mIsStopSceneForHitEffect, "IsStopSceneForHitEffect");
        infoIter.tryGetFloatByKey(&hitReactionInfo->mEffectPosOffsetBetweenSensors, "EffectPosOffsetBetweenSensors");
    }
}

void al::ActionSeList::update(al::AudioKeeper* audioKeeper, f32 frame, f32 frameRate)
{
    for (s32 i = 0; mSes.mPtrNum > i; i++) {
        ((al::ActionSe*)mSes.mPtrs[i])->update(audioKeeper, frame, frameRate);
    }
}

al::ActionSeList::ActionSeList(al::SoundActionInfo* actionInfo)
{
    al::ActionSe* se;
    mSes.mPtrNum = 0;
    mSes.mPtrNumMax = 0;
    mSes.mPtrs = NULL;
    field<s32>(this, 0x0) = (s32)actionInfo;
    sead::allocatePtrArrayBuffer(&mSes, actionInfo->mPlayInfos.mPtrNum, NULL, 4);
    for (s32 i = 0; actionInfo->mPlayInfos.mPtrNum > i; i++) {
        al::SoundPlayInfo* soundPlayInfo = actionInfo->getPlayInfo(i);
        se = new al::ActionSe((al::ActionSeInfo*)soundPlayInfo);
        s32 ptrNum = mSes.mPtrNum;
        if (ptrNum < mSes.mPtrNumMax) {
            mSes.mPtrs[ptrNum] = se;
            mSes.mPtrNum++;
        }
    }
}

void al::ActionPadAndCameraCtrl::startAction(const char* actionName)
{
    const char* cameraShakeName;
    mActionName = actionName;
    s32 i = 0;
    if (mInfoNum > 0) {
        do {
            s32 wordIndex = i * 0xB;
            i++;
            s32 info = (s32)((u8*)mInfos + wordIndex * 4);
            field<u8>(info, 0x24) = 0;
            field<f32>(info, 0x28) = -1.0f;
        } while (mInfoNum > i);
    }
    for (s32 j = 0; mInfoNum > j; j++) {
        al::ActionPadAndCameraInfo* actionPadAndCameraInfo = &mInfos[j];
        if (al::isEqualString(mActionName, actionPadAndCameraInfo->mActionName)) {
            s32 startFrame = actionPadAndCameraInfo->mStartFrame;
            actionPadAndCameraInfo->mIsActive = true;
            if (startFrame <= 0) {
                sead::Vector3f* playerTrans = &rp::tryGetPlayerTrans((al::LiveActor*)startFrame);
                sead::Vector3f* transPtr = mTransPtr;
                f32 diffX = playerTrans->x - transPtr->x;
                f32 diffY = playerTrans->y - transPtr->y;
                f32 diffZ = playerTrans->z - transPtr->z;
                f32 x4 = __builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ);
                f32 distanceInvalid = actionPadAndCameraInfo->mDistanceInvalid;
                if (distanceInvalid < 0.0f || !(x4 > distanceInvalid)) {
                    f32 distanceFar = actionPadAndCameraInfo->mDistanceFar;
                    if (distanceFar < 0.0f || !(x4 > distanceFar)) {
                        f32 distanceNear = actionPadAndCameraInfo->mDistanceNear;
                        if (distanceNear < 0.0f || !(x4 > distanceNear)) {
                            cameraShakeName = actionPadAndCameraInfo->mCameraShakeName;
                            if (!cameraShakeName) goto L5A;
                        } else {
                            cameraShakeName = actionPadAndCameraInfo->mCameraShakeNameMiddle;
                            if (!cameraShakeName) goto L5A;
                        }
                    } else {
                        cameraShakeName = actionPadAndCameraInfo->mCameraShakeNameFar;
                        if (!cameraShakeName) goto L5A;
                    }
                    al::startCameraShakeByName(cameraShakeName);
                }
            L5A:;
                actionPadAndCameraInfo->mLastShakeFrame = 0.0f;
            }
        }
    }
}

void al::ActionPadAndCameraCtrl::update(f32 frame, f32 frameRate)
{
    const char* cameraShakeName;
    for (s32 i = 0; mInfoNum > i; i++) {
        al::ActionPadAndCameraInfo* actionPadAndCameraInfo = &mInfos[i];
        if (actionPadAndCameraInfo->mIsActive) {
            if (alAnimFunction::checkPass(frame, frameRate, (f32)actionPadAndCameraInfo->mStartFrame)) actionPadAndCameraInfo->mIsInFrameRange = true;
            bool isInFrameRange = actionPadAndCameraInfo->mIsInFrameRange;
            if (isInFrameRange) {
                if (actionPadAndCameraInfo->mLastShakeFrame < frame) {
                    sead::Vector3f* playerTrans = &rp::tryGetPlayerTrans((al::LiveActor*)isInFrameRange);
                    sead::Vector3f* transPtr = mTransPtr;
                    f32 diffX = playerTrans->x - transPtr->x;
                    f32 diffY = playerTrans->y - transPtr->y;
                    f32 diffZ = playerTrans->z - transPtr->z;
                    f32 distance = __builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ);
                    f32 distanceInvalid = actionPadAndCameraInfo->mDistanceInvalid;
                    if (distanceInvalid < 0.0f || !(distance > distanceInvalid)) {
                        f32 distanceFar = actionPadAndCameraInfo->mDistanceFar;
                        if (distanceFar < 0.0f || !(distance > distanceFar)) {
                            f32 distanceNear = actionPadAndCameraInfo->mDistanceNear;
                            if (distanceNear < 0.0f || !(distance > distanceNear)) {
                                cameraShakeName = actionPadAndCameraInfo->mCameraShakeName;
                                if (!cameraShakeName) goto L54;
                            } else {
                                cameraShakeName = actionPadAndCameraInfo->mCameraShakeNameMiddle;
                                if (!cameraShakeName) goto L54;
                            }
                        } else {
                            cameraShakeName = actionPadAndCameraInfo->mCameraShakeNameFar;
                            if (!cameraShakeName) goto L54;
                        }
                        al::startCameraShakeByName(cameraShakeName);
                    }
                }
            L54:;
                s32 endFrame = actionPadAndCameraInfo->mEndFrame;
                if (endFrame < 0 || frameRate <= 0.0f || alAnimFunction::checkPass(frame, frameRate, (f32)endFrame)) actionPadAndCameraInfo->mIsInFrameRange = false;
            }
        }
    }
}

al::ActionPadAndCameraCtrl* al::ActionPadAndCameraCtrl::tryCreate(al::LiveActor* actor, sead::Vector3f* transPtr)
{
    void* result = (void*)al::isExistModel(actor);
    if (result) {
        result = (void*)al::isExistAnimResourceYaml(actor, data_003F1208, NULL);
        if (result) {
            result = operator new(0x14);
            if (result) {
                void* padAndCameraCtrl = result;
                field<s32>(padAndCameraCtrl, 0x8) = 0;
                field<s32>(padAndCameraCtrl, 0xC) = 0;
                field<s32>(padAndCameraCtrl, 0x10) = 0;
                field<s32>(padAndCameraCtrl, 0x0) = (s32)actor;
                field<s32>(padAndCameraCtrl, 0x4) = (s32)transPtr;
                al::ByamlIter infosIter(al::getAnimResourceYaml(actor, data_003F1208, NULL));
                s32 size = infosIter.getSize();
                field<s32>(padAndCameraCtrl, 0xC) = size;
                void* infos = operator new[](size * 0x2C);
                if (infos) constructArray(infos, (void*)&construct<al::ActionPadAndCameraInfo>, 0x2C, size);
                field<s32>(padAndCameraCtrl, 0x10) = (s32)infos;
                for (s32 i = 0; field<s32>(padAndCameraCtrl, 0xC) > i; i++) {
                    const char**info = (const char**)(field<s32>(padAndCameraCtrl, 0x10) + i * 0x2C);
                    al::ByamlIter infoIter;
                    infosIter.tryGetIterByIndex(&infoIter, i);
                    infoIter.tryGetStringByKey(info, "ActionName");
                    infoIter.tryGetIntByKey((s32*)&info[1], "StartFrame");
                    infoIter.tryGetIntByKey((s32*)&info[2], "EndFrame");
                    infoIter.tryGetStringByKey(&info[3], "CameraShakeName");
                    infoIter.tryGetFloatByKey((f32*)&info[6], "DistanceNear");
                    infoIter.tryGetFloatByKey((f32*)&info[7], "DistanceFar");
                    infoIter.tryGetFloatByKey((f32*)&info[8], "DistanceInvalid");
                    infoIter.tryGetStringByKey(&info[4], "CameraShakeNameMiddle");
                    infoIter.tryGetStringByKey(&info[5], "CameraShakeNameFar");
                }
                return (al::ActionPadAndCameraCtrl*)padAndCameraCtrl;
            }
        }
    }
    return (al::ActionPadAndCameraCtrl*)result;
}

bool al::ExecuteTableHolderDraw::tryRegisterActor(al::LiveActor* actor, const char* listName)
{
    s32 isRegistered = 0;
    s32 listIndex = isRegistered;
    if (mActorListNum > 0) {
        do {
            al::ExecutorListActorModelDrawBase* actorList = mActorLists[listIndex];
            if (al::isEqualString(actorList->mName, listName)) {
                actorList->registerActor(actor);
                isRegistered = 1;
            }
            listIndex++;
        } while (mActorListNum > listIndex);
    }
    return isRegistered;
}

al::SeActionHolder::SeActionHolder(al::SoundUserInfo* userInfo, const sead::SafeString& actionGroupName)
{
    sead::PtrArray<al::SoundActionInfo>* actionInfos;
    s32 infoNum;
    mActionInfos.mPtrNum = 0;
    mActionInfos.mPtrNumMax = 0;
    mActionInfos.ptrs() = NULL;
    mUserInfo = userInfo;
    s32 ptrNum = userInfo->mActionInfos.mPtrNum;
    if (ptrNum > 0) {
        sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mActionInfos, ptrNum, NULL, 4);
        s32 i = 0;
        for (;;) {
            al::SoundUserInfo* userInfo2 = mUserInfo;
            if (userInfo2->mActionInfos.mPtrNum <= i) break;
            al::SoundActionInfo* actionInfo = userInfo2->getActionInfo(i);
            const char* groupName = actionInfo->mActionGroupName;
            if (!groupName) {
                actionInfos = &mActionInfos;
                infoNum = actionInfos->mPtrNum;
                if (infoNum >= actionInfos->mPtrNumMax) goto L29;
            } else {
                if (!al::isEqualString(sead::SafeString(groupName), actionGroupName)) goto L29;
                actionInfos = &mActionInfos;
                infoNum = actionInfos->mPtrNum;
                if (actionInfos->mPtrNumMax <= infoNum) goto L29;
            }
            actionInfos->ptrs()[infoNum] = actionInfo;
            actionInfos->mPtrNum++;
        L29:;
            i++;
        }
    }
}

void al::ExecuteTableHolderUpdate::registerActor(al::LiveActor* actor, const char* listName)
{
    for (s32 i = 0; mActorListNum > i; i++) {
        al::ExecutorListActorExecuteBase* actorLists = mActorLists[i];
        if (al::isEqualString(actorLists->mName, listName)) actorLists->registerActor(actor);
    }
}

void al::ExecutorListActorExecuteBase::registerActor(al::LiveActor* actor)
{
    al::ExecutorActorExecuteBase* executors;
    s32 i = 0;
    if (mExecutorNum > 0) {
        for (;;) {
            executors = mExecutors[i];
            if (al::isEqualString(executors->mName, actor->mActorName)) break;
            i++;
            if (mExecutorNum <= i) goto L17;
        }
        executors->registerActor(actor);
        return;
    }
L17:;
    al::ExecutorActorExecuteBase* executorActorExecuteBase = createExecutor(actor->mActorName);
    executorActorExecuteBase->registerActor(actor);
    mExecutors[mExecutorNum] = executorActorExecuteBase;
    mExecutorNum++;
}

bool al::tryGetByamlIntAndKeyByIndex(const char**key, s32* value, const al::ByamlIter& iter, s32 index)
{
    al::ByamlData byamlData;
    bool isFound = ((al::ByamlIter&)iter).getByamlDataAndKeyName(&byamlData, key, index);
    if (isFound) isFound = ((al::ByamlIter&)iter).tryConvertInt(value, &byamlData);
    return isFound;
}

void al::initActorPlayerLight(al::LiveActor* actor)
{
    ActorLightType lightType;
    al::ActorLightCtrl* lightCtrl;
    lightCtrl = new al::ActorLightCtrl();
    actor->mActorLightCtrl = lightCtrl;
    sead::Vector3f* transPtr = al::getTransPtr(actor);
    lightType = cActorLightType_Player;
    (lightCtrl)->init(lightType, transPtr, false);
}

void al::ExecutorListActorModelDrawBase::registerActor(al::LiveActor* actor)
{
    al::ExecutorActorModelDrawBase* executors;
    al::ModelKeeper* modelKeeper = actor->mModelKeeper;
    s32 i = 0;
    const char* modelName = modelKeeper->mModelName;
    nw::gfx::Model* gfxModel = modelKeeper->mModelCtr->mGfxModel;
    if (mExecutorNum > 0) {
        for (;;) {
            executors = mExecutors[i];
            if (al::isEqualString(executors->mName, modelName)) break;
            i++;
            if (mExecutorNum <= i) goto L21;
        }
        executors->addModelNum();
        actor->mActorExecuteInfo->setDrawer(executors);
        return;
    }
L21:;
    al::ExecutorActorModelDrawBase* executorActorModelDrawBase = createExecutor(modelName);
    al::ModelCtr* modelCtr = actor->mModelKeeper->mModelCtr;
    S_0025C74C_C* s_0025C74C_C = modelCtr->unkC;
    s32 gfxResource = modelCtr->getGfxResource();
    executorActorModelDrawBase->setModelInfo(gfxModel, (s32)s_0025C74C_C, gfxResource, unk18, actor->mActorLightCtrl);
    executorActorModelDrawBase->addModelNum();
    actor->mActorExecuteInfo->mDrawer = executorActorModelDrawBase;
    mExecutors[mExecutorNum] = executorActorModelDrawBase;
    mExecutorNum++;
}

const char* al::getCollidedFloorMaterialCodeName(al::LiveActor* actor)
{
    s32 floorCode;
    JMapInfoIter attribute;
    al::SphereHitInfo* sphereHitInfo = &actor->mCollider->mFloorHitInfo;
    al::getSoundCode(sphereHitInfo->mTriangle);
    s32 materialCode = al::getSoundCode(sphereHitInfo->mTriangle);
    al::getTriangleAttributes(&attribute, sphereHitInfo->mTriangle);
    JMapInfo* attributeTable = attribute.mInfo;
    s32 attributeIndex = attribute.mIndex;
    s32 floorCode2 = 0;
    if (attributeTable && attributeIndex >= 0) {
        JMapData* data = attributeTable->mData;
        if (data) data = (JMapData*)data->mEntryNum;
        if ((s32)data > attributeIndex) {
            s32 defaultFloorCode = floorCode2;
            floorCode = floorCode2;
            s32 columnIndex = attributeTable->searchItemInfo("Floor_code");
            if (columnIndex >= 0 && attributeTable->getValueFast(attributeIndex, columnIndex, &floorCode)) {
                floorCode2 = floorCode;
            } else {
                floorCode2 = defaultFloorCode;
            }
        }
    }
    return al::getMaterialCodeName(floorCode2, materialCode);
}

// Makes the actor's model and, where its file asks for one, the silhouette that shows behind walls.
void al::initActorModel(al::LiveActor* actor, const al::ActorInitInfo& info, const al::ByamlIter& iter, const char* archivePath, s32 blendAnimMax, const char* animArchivePath)
{
    al::ByamlIter& actorIter = (al::ByamlIter&)iter;
    bool isFixedModel = false;
    al::ByamlIter executorIter;
    const char* executorName = NULL;
    if (actorIter.tryGetIterByKey(&executorIter, "Executor") && executorIter.tryGetStringByKey(&executorName, "CategoryName")) {
        if (al::isEqualString(executorName, "\203\126\203\213\203\107\203\142\203\147\203\202\203\146\203\213" /* シルエットモデル */)) {
            al::ModelKeeper* silhouetteKeeper = new al::ModelKeeper();
            silhouetteKeeper->initResource(archivePath, animArchivePath, false);
            silhouetteKeeper->initSilhouetteMaterial();
            silhouetteKeeper->createModel(blendAnimMax, NULL);
            actor->mModelKeeper = silhouetteKeeper;
            silhouetteKeeper->createModel(blendAnimMax, NULL);
            actor->mModelKeeper = silhouetteKeeper;
            return;
        }
        if (al::isEqualSubString(executorName, "\214\305\222\350\222\156\214\140" /* 固定地形 */)) isFixedModel = true;
    }

    al::ByamlIter modelIter;
    if (actorIter.tryGetIterByKey(&modelIter, "Model")) {
        const char* silhouetteName = NULL;
        if (modelIter.tryGetStringByKey(&silhouetteName, "SilhouetteModel")) {
            sead::FormatFixedSafeString<128> silhouettePath("ObjectData/%s", silhouetteName);
            const char* silhouettePathString = silhouettePath.cstr();
            al::ModelKeeper* modelKeeper = new al::ModelKeeper();
            modelKeeper->initResource(archivePath, animArchivePath, false);
            modelKeeper->createModel(blendAnimMax, NULL);
            actor->mModelKeeper = modelKeeper;
            modelKeeper->enableMaterialFog();
            modelKeeper->mSilhouetteModel = new al::SilhouetteModel(actor, info, silhouettePathString, "\203\126\203\213\203\107\203\142\203\147\203\202\203\146\203\213" /* シルエットモデル */, 0);
            sead::Matrix34f baseMtx;
            vcall<void>(actor->mPoseKeeper, 0x40, &baseMtx);
            al::setModelMtxAndScale(actor, baseMtx, *vcall<sead::Vector3f*>(actor->mPoseKeeper, 0x4));
            return;
        }
        if (modelIter.tryGetStringByKey(&silhouetteName, "CustomSilhouetteModel")) {
            sead::FormatFixedSafeString<128> silhouettePath("ObjectData/%s", silhouetteName);
            const char* silhouetteExecutorName = NULL;
            modelIter.tryGetStringByKey(&silhouetteExecutorName, "SilhouetteExecName");
            const char* silhouettePathString = silhouettePath.cstr();
            al::ModelKeeper* modelKeeper = new al::ModelKeeper();
            modelKeeper->initResource(archivePath, animArchivePath, false);
            modelKeeper->createModel(blendAnimMax, NULL);
            actor->mModelKeeper = modelKeeper;
            modelKeeper->enableMaterialFog();
            modelKeeper->mSilhouetteModel = new al::SilhouetteModel(actor, info, silhouettePathString, silhouetteExecutorName, 1);
            sead::Matrix34f baseMtx;
            vcall<void>(actor->mPoseKeeper, 0x40, &baseMtx);
            al::setModelMtxAndScale(actor, baseMtx, *vcall<sead::Vector3f*>(actor->mPoseKeeper, 0x4));
            return;
        }
    }

    al::ModelKeeper* modelKeeper = new al::ModelKeeper();
    modelKeeper->initResource(archivePath, animArchivePath, isFixedModel);
    if (!actorIter.isValid() || !actorIter.isExistKey("UseMaterialFogEnableFlag")) modelKeeper->enableMaterialFog();
    modelKeeper->createModel(blendAnimMax, NULL);
    actor->mModelKeeper = modelKeeper;
    sead::Matrix34f baseMtx;
    vcall<void>(actor->mPoseKeeper, 0x40, &baseMtx);
    al::setModelMtxAndScale(actor, baseMtx, *vcall<sead::Vector3f*>(actor->mPoseKeeper, 0x4));
}

void al::initActorModelSilhouette(al::LiveActor* actor, const al::ActorInitInfo& info, const char* archivePath, s32 blendAnimMax, const char* silhouetteArchivePath, const char* animArchivePath, al::LiveActor* original)
{
    sead::Matrix34f matrix;
    al::ModelKeeper* modelKeeper;
    modelKeeper = new al::ModelKeeper();
    (modelKeeper)->initResource(archivePath, animArchivePath, false);
    if (original) (modelKeeper)->initSilhouetteMaterial();
    (modelKeeper)->createModel(blendAnimMax, original ? original->mModelKeeper->mModelCtr : NULL);
    actor->mModelKeeper = modelKeeper;
    if (!original) {
        (modelKeeper)->enableMaterialFog();
        void* silhouetteModel = operator new(0x64);
        if (silhouetteModel) {
            (s32&)matrix.m[0][0] = (s32)data_003A980C;
            matrix.m[0][1] = 0.0f;
            new (silhouetteModel) al::SilhouetteModel(actor, info, silhouetteArchivePath, (const char*)bits(matrix.m[0][0]), bits(matrix.m[0][1]));
        }
        field<s32>(modelKeeper, 0xC) = (s32)silhouetteModel;
        al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
        vcall<void>(poseKeeper, 0x40, (s32)&matrix);
        al::ActorPoseKeeperBase* poseKeeper2 = actor->mPoseKeeper;
        al::setModelMtxAndScale(actor, matrix, *(sead::Vector3f*)vcall<s32>(poseKeeper2, 0x4));
    }
}

bool al::Effect::tryDelete()
{
    s32 emitterNum;
    s32 isAnyDeleted = 0;
    s32 emitterIndex = isAnyDeleted;
    if (mEmitterNum > 0) {
        do {
            bool isDeleted = mEmitters[emitterIndex]->tryDelete(false);
            emitterNum = mEmitterNum;
            if (isDeleted) isAnyDeleted = 1;
            emitterIndex++;
        } while (emitterNum > emitterIndex);
    }
    mIsEmitting = false;
    return isAnyDeleted;
}

void al::Effect::setMaterialCode(const char* materialCode, bool isInWater)
{
    s32 newMaterialName[19];
    const char* b88;
    s32 b84[3];
    const char* formatString;
    s32 bufferSize;
    s32 k;
    if (isInWater) {
        sead::FormatFixedSafeString<64> waterName("Water%s", materialCode ? materialCode : "");
        s32 emitterNum = mEmitterNum;
        s32 i = 0;
        if (emitterNum > 0) {
            for (;;) {
                const char* materialType = mEmitters[i]->mResourceInfo->mMaterialType;
                if (materialType && al::isEqualString(materialType, materialCode)) break;
                emitterNum = mEmitterNum;
                i++;
                if (emitterNum <= i) goto L65;
            }
            ((sead::FormatFixedSafeString<64>*)newMaterialName)->mStringTop = &((sead::FormatFixedSafeString<64>*)newMaterialName)->mBuffer[0];
            ((sead::FormatFixedSafeString<64>*)newMaterialName)->mBufferSize = 64;
            ((sead::FormatFixedSafeString<64>*)newMaterialName)->mBuffer[63] = 0;
            field<s32>(((sead::FormatFixedSafeString<64>*)newMaterialName), 0x0) = (s32)data_003DA288;
            ((sead::FormatFixedSafeString<64>*)newMaterialName)->copy(waterName);
            field<s32>(((sead::FormatFixedSafeString<64>*)newMaterialName), 0x0) = (s32)data_003D7AF8;
            goto LAC;
        }
    L65:;
        s32 j = 0;
        if (emitterNum > 0) {
            for (;;) {
                const char* materialType2 = mEmitters[j]->mResourceInfo->mMaterialType;
                if (materialType2 && al::isEqualString(materialType2, (const char*)data_003F02B4)) break;
                j++;
                if (mEmitterNum <= j) goto L8D;
            }
            s32 v2 = data_003F02B4;
            ((sead::FormatFixedSafeString<64>*)newMaterialName)->mStringTop = &((sead::FormatFixedSafeString<64>*)newMaterialName)->mBuffer[0];
            formatString = (const char*)v2;
            bufferSize = 64;
            ((sead::FormatFixedSafeString<64>*)newMaterialName)->mBufferSize = bufferSize;
            field<s32>(((sead::FormatFixedSafeString<64>*)newMaterialName), 0x0) = (s32)data_003DA510;
            goto L7B;
        }
    }
L8D:;
    k = 0;
    if (mEmitterNum > 0) {
        for (;;) {
            const char* materialType3 = mEmitters[k]->mResourceInfo->mMaterialType;
            if (materialType3 && al::isEqualString(materialType3, materialCode)) break;
            k++;
            if (mEmitterNum <= k) goto LEF;
        }
        b88 = materialCode;
        new (((sead::FormatFixedSafeString<64>*)newMaterialName)) sead::FormatFixedSafeString<64>();
        ((sead::FormatFixedSafeString<64>*)newMaterialName)->formatV(b88, args_at(b84));
        goto LAC;
    }
LEF:;
    formatString = "";
    bufferSize = 64;
    ((sead::FormatFixedSafeString<64>*)newMaterialName)->mBufferSize = bufferSize;
    ((sead::FormatFixedSafeString<64>*)newMaterialName)->mStringTop = &((sead::FormatFixedSafeString<64>*)newMaterialName)->mBuffer[0];
    field<s32>(((sead::FormatFixedSafeString<64>*)newMaterialName), 0x0) = (s32)data_003DA510;
L7B:;
    ((char*)((sead::FormatFixedSafeString<64>*)newMaterialName)->mStringTop)[bufferSize - 1] = 0;
    *((char*)((sead::FormatFixedSafeString<64>*)newMaterialName)->mStringTop) = 0;
    field<s32>(((sead::FormatFixedSafeString<64>*)newMaterialName), 0x0) = (s32)data_003D7AF8;
    ((sead::FormatFixedSafeString<64>*)newMaterialName)->formatV(formatString, args_at(&b88));
LAC:;
    const char* currentName = mMaterialName.cstr();
    const char* newName = ((sead::FormatFixedSafeString<64>*)newMaterialName)->cstr();
    if (((s32)currentName | (s32)newName) != 0 && (!currentName || !newName || !al::isEqualString(currentName, newName))) {
        for (s32 emitterIndex = 0; mEmitterNum > emitterIndex; emitterIndex++) {
            al::EffectEmitter* emitter = mEmitters[emitterIndex];
            const char* materialType4 = emitter->mResourceInfo->mMaterialType;
            const char* currentName2 = mMaterialName.cstr();
            if ((((s32)materialType4 | (s32)currentName2) == 0 || (materialType4 && currentName2 && al::isEqualString(materialType4, currentName2))) && emitter->isAlive() && emitter->mHandle->mEmitterSet->mIsFade == 0) {
                al::EffectResourceInfo* resourceInfo = emitter->mResourceInfo;
                if (resourceInfo->mIsInfiniteEmission || resourceInfo->mIsInfiniteLife) emitter->tryDelete(false);
            }
        }
        if (mIsEmitting) {
            for (s32 emitterIndex2 = 0; mEmitterNum > emitterIndex2; emitterIndex2++) {
                al::EffectEmitter* emitter2 = mEmitters[emitterIndex2];
                const char* materialType5 = emitter2->mResourceInfo->mMaterialType;
                const char* newName2 = ((sead::FormatFixedSafeString<64>*)newMaterialName)->cstr();
                if (((s32)materialType5 | (s32)newName2) == 0 || (materialType5 && newName2 && al::isEqualString(materialType5, newName2))) {
                    al::EffectResourceInfo* resourceInfo2 = emitter2->mResourceInfo;
                    if (resourceInfo2->mIsInfiniteEmission || resourceInfo2->mIsInfiniteLife) emitEmitter(emitter2, NULL);
                }
            }
        }
        mMaterialName.format("%s", ((sead::FormatFixedSafeString<64>*)newMaterialName)->cstr());
    }
}

void al::Effect::setClipped(bool isClipped)
{
    if (!mInfo->mIsDeleteAtClipping) {
        for (s32 i = 0; mEmitterNum > i; i++) {
            al::EffectEmitter* emitter = mEmitters[i];
            if (emitter->isAlive() && !emitter->mResourceInfo->mIsInfiniteLife) emitter->setStopCalc(isClipped);
        }
    } else if (mIsEmitting) {
        for (s32 j = 0; mEmitterNum > j; j++) {
            al::EffectEmitter* emitter2 = mEmitters[j];
            al::EffectResourceInfo* resourceInfo = emitter2->mResourceInfo;
            if (resourceInfo->mIsInfiniteEmission || resourceInfo->mIsInfiniteLife) {
                if (!isClipped) {
                    const char* materialType = resourceInfo->mMaterialType;
                    const char* materialName = mMaterialName.cstr();
                    if ((((s32)materialType | (s32)materialName) == 0 || (materialType && materialName && al::isEqualString(materialType, materialName))) && emitter2->isNeedEmit()) emitEmitter(emitter2, NULL);
                } else if (emitter2->isAlive()) {
                    emitter2->tryDelete(false);
                }
            }
        }
    }
}

void al::Effect::kill()
{
    for (s32 i = 0; mEmitterNum > i; i++) {
        al::EffectEmitter* emitters = mEmitters[i];
        al::EffectResourceInfo* resourceInfo = emitters->mResourceInfo;
        if (resourceInfo->mIsInfiniteEmission || resourceInfo->mIsInfiniteLife) emitters->tryDelete(false);
        emitters->releaseIfDead();
    }
    mIsEmitting = false;
}

al::Effect::Effect(al::EffectSystem* effectSystem, al::EffectInfo* info, sead::Vector3f* transPtr, sead::Matrix34f* mtx)
{
    mName = info->mName;
    mEmitters = NULL;
    mTransPtr = transPtr;
    mEmitterNum = 0;
    mInfo = info;
    mFollowMtx = NULL;
    mIsEmitting = false;
    if (!mInfo->mJointName) mFollowMtx = mtx;
    s32 resourceNum = info->mResourceNum;
    mEmitterNum = resourceNum;
    mEmitters = (al::EffectEmitter**)operator new[](resourceNum << 2);
    for (s32 i = 0; mEmitterNum > i; i++) {
        al::EffectResourceInfo* effectResourceInfo = &info->mResourceInfos[i];
        mEmitters[i] = new al::EffectEmitter(effectSystem, effectResourceInfo);
    }
}

void al::KeyPose::init(const al::ByamlIter& iter)
{
    al::tryGetQuat(&mQuat, iter);
    al::tryGetTrans(&mTrans, iter);
    mPlacementInfo = new al::ByamlIter(iter);
}

al::KeyPose::KeyPose()
{
    f32 y;
    f32 x = sead::Quatf::unit.x;
    f32 s_00430504 = flt((s32)data_00430504);
    f32 courseMiniature = flt((s32)data_0043050C);
    mQuat.z = data_00430508;
    mQuat.w = courseMiniature;
    mQuat.x = x;
    mQuat.y = s_00430504;
    f32 x2 = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    mTrans.z = sead::Vector3f::zero.z;
    mPlacementInfo = NULL;
    mTrans.x = x2;
    mTrans.y = y;
    unk20 = 0.0f;
}

f32 getBgmVolumeRate(s32 volumeType)
{
    f32 x;
    if (data_003EF5C0 == volumeType) {
        x = data_003EF5C4;
    } else {
        x = data_003EF5C8 == volumeType ? data_003EF5CC : (data_003EF5D0 == volumeType ? data_003EF5D4 : (data_003EF5D8 == volumeType ? data_003EF5DC : (data_003EF5E0 == volumeType ? data_003EF5E4 : -1.0f)));
    }
    return x;
}

bool al::Collider::findCollidePos(al::SphereInterpolator* interpolator, sead::Vector3f* position, f32* radius, al::SphereHitInfo* hitInfos, u32 maxHitInfoNum)
{
    sead::Vector3f stepFix;
    f32 stepRadius;
    sead::Vector3f fixSum;
    sead::Vector3f movedPosition;
    sead::Vector3f stepPosition;
    sead::Vector3f vector;
    s32 isHit;
    s32 isCollided = 0;
    s32 v2 = isCollided;
    al::TriangleFilterBase* triangleFilter = mTriangleFilter;
    al::CollisionPartsFilterBase* partsFilter = mPartsFilter;
    fixSum.x = 0.0f;
    fixSum.y = 0.0f;
    fixSum.z = 0.0f;
    while (bits(interpolator->mPreviousRate) != 0x3F800000 || bits(interpolator->mRate) != 0x3F800000) {
        interpolator->calcInterp(&stepPosition, &stepRadius, NULL);
        if ((mFlags & 2) == 0) {
            isHit = al::checkStrikeSphere_002673A8(stepPosition, partsFilter, triangleFilter, stepRadius);
        } else {
            movedPosition.setAdd(stepPosition, fixSum);
            vector = movedPosition;
            isHit = al::checkStrikeSphereMovingReaction(vector, partsFilter, triangleFilter, stepRadius);
        }
        if (isHit != 0) {
            isCollided = 1;
            obtainMoreCollisionHitInfo(hitInfos, maxHitInfoNum);
            stepFix.x = 0.0f;
            stepFix.y = 0.0f;
            stepFix.z = 0.0f;
            calcResultVec(hitInfos, &stepFix, NULL, v2, v2);
            fixSum.setAdd(fixSum, stepFix);
            if (interpolator->mRate >= 1.0f) break;
        }
        interpolator->nextStep();
    }
    interpolator->calcInterp(position, radius, NULL);
    position->setAdd(*position, fixSum);
    if (isCollided != 0) {
        storeCurrentHitInfo(hitInfos);
        mHitInfoNum = v2;
    }
    return isCollided;
}

void al::setColliderFilterTriangle(al::LiveActor* actor, al::TriangleFilterBase* filter)
{
    actor->mCollider->mTriangleFilter = filter;
}

void al::Collider::storeCurrentHitInfo(al::SphereHitInfo* hitInfos)
{
    for (s32 i = 0; mHitInfoNum > (u32)i; i++) {
        al::SphereHitInfo* sphereHitInfo = &hitInfos[i];
        sead::Vector3f* normal = &sphereHitInfo->mTriangle.getNormal(0);
        if (!al::isFloorPolygon(*normal, *mGravityPtr)) {
            if (!al::isWallPolygon(*normal, *mGravityPtr)) {
                if (mCeilingDepth < sphereHitInfo->mDepth) {
                    mCeilingHitInfo.mTriangle.mCollisionParts = sphereHitInfo->mTriangle.mCollisionParts;
                    mCeilingHitInfo.mTriangle.mPrism = sphereHitInfo->mTriangle.mPrism;
                    mCeilingHitInfo.mTriangle.mNormals[0] = sphereHitInfo->mTriangle.mNormals[0];
                    mCeilingHitInfo.mTriangle.mNormals[1] = sphereHitInfo->mTriangle.mNormals[1];
                    mCeilingHitInfo.mTriangle.mNormals[2] = sphereHitInfo->mTriangle.mNormals[2];
                    mCeilingHitInfo.mTriangle.mNormals[3] = sphereHitInfo->mTriangle.mNormals[3];
                    mCeilingHitInfo.mTriangle.mVertices[0] = sphereHitInfo->mTriangle.mVertices[0];
                    mCeilingHitInfo.mTriangle.mVertices[1] = sphereHitInfo->mTriangle.mVertices[1];
                    mCeilingHitInfo.mTriangle.mVertices[2] = sphereHitInfo->mTriangle.mVertices[2];
                    mCeilingHitInfo.mDepth = sphereHitInfo->mDepth;
                    mCeilingHitInfo.mHitPosition = sphereHitInfo->mHitPosition;
                    mCeilingHitInfo.mSpherePosition = sphereHitInfo->mSpherePosition;
                    mCeilingHitInfo.mMovingReaction = sphereHitInfo->mMovingReaction;
                    mCeilingHitInfo.mHitLocation = sphereHitInfo->mHitLocation;
                    mCeilingDepth = sphereHitInfo->mDepth;
                }
            } else if (mWallDepth < sphereHitInfo->mDepth) {
                mWallHitInfo.mTriangle.mCollisionParts = sphereHitInfo->mTriangle.mCollisionParts;
                mWallHitInfo.mTriangle.mPrism = sphereHitInfo->mTriangle.mPrism;
                mWallHitInfo.mTriangle.mNormals[0] = sphereHitInfo->mTriangle.mNormals[0];
                mWallHitInfo.mTriangle.mNormals[1] = sphereHitInfo->mTriangle.mNormals[1];
                mWallHitInfo.mTriangle.mNormals[2] = sphereHitInfo->mTriangle.mNormals[2];
                mWallHitInfo.mTriangle.mNormals[3] = sphereHitInfo->mTriangle.mNormals[3];
                mWallHitInfo.mTriangle.mVertices[0] = sphereHitInfo->mTriangle.mVertices[0];
                mWallHitInfo.mTriangle.mVertices[1] = sphereHitInfo->mTriangle.mVertices[1];
                mWallHitInfo.mTriangle.mVertices[2] = sphereHitInfo->mTriangle.mVertices[2];
                mWallHitInfo.mDepth = sphereHitInfo->mDepth;
                mWallHitInfo.mHitPosition = sphereHitInfo->mHitPosition;
                mWallHitInfo.mSpherePosition = sphereHitInfo->mSpherePosition;
                mWallHitInfo.mMovingReaction = sphereHitInfo->mMovingReaction;
                mWallHitInfo.mHitLocation = sphereHitInfo->mHitLocation;
                mWallDepth = sphereHitInfo->mDepth;
            }
        } else if (mFloorDepth < sphereHitInfo->mDepth) {
            mFloorHitInfo.mTriangle.mCollisionParts = sphereHitInfo->mTriangle.mCollisionParts;
            mFloorHitInfo.mTriangle.mPrism = sphereHitInfo->mTriangle.mPrism;
            mFloorHitInfo.mTriangle.mNormals[0] = sphereHitInfo->mTriangle.mNormals[0];
            mFloorHitInfo.mTriangle.mNormals[1] = sphereHitInfo->mTriangle.mNormals[1];
            mFloorHitInfo.mTriangle.mNormals[2] = sphereHitInfo->mTriangle.mNormals[2];
            mFloorHitInfo.mTriangle.mNormals[3] = sphereHitInfo->mTriangle.mNormals[3];
            mFloorHitInfo.mTriangle.mVertices[0] = sphereHitInfo->mTriangle.mVertices[0];
            mFloorHitInfo.mTriangle.mVertices[1] = sphereHitInfo->mTriangle.mVertices[1];
            mFloorHitInfo.mTriangle.mVertices[2] = sphereHitInfo->mTriangle.mVertices[2];
            mFloorHitInfo.mDepth = sphereHitInfo->mDepth;
            mFloorHitInfo.mHitPosition = sphereHitInfo->mHitPosition;
            mFloorHitInfo.mSpherePosition = sphereHitInfo->mSpherePosition;
            mFloorHitInfo.mMovingReaction = sphereHitInfo->mMovingReaction;
            mFloorHitInfo.mHitLocation = sphereHitInfo->mHitLocation;
            mFloorDepth = sphereHitInfo->mDepth;
        }
    }
}

void al::Collider::setCollisionPartsFilter(al::CollisionPartsFilterBase* filter)
{
    mPartsFilter = filter;
}

// Goes on step by step until something is hit or the end is reached.
static bool moveUntilHit(al::Collider* collider, al::SphereInterpolator* interpolator, al::CollisionPartsFilterBase* partsFilter,
                         al::TriangleFilterBase* triangleFilter, al::SphereHitInfo* hitInfos, u32 maxHitInfoNum, s32* hitNum)
{
    while (interpolator->mPreviousRate != 1.0f || interpolator->mRate != 1.0f) {
        sead::Vector3f position;
        f32 radius;
        interpolator->calcInterp(&position, &radius, NULL);
        bool isHit = (collider->mFlags & 2) != 0 ? al::checkStrikeSphereMovingReaction(position, partsFilter, triangleFilter, radius)
                                                 : al::checkStrikeSphere(position, partsFilter, triangleFilter, radius);
        if (isHit) {
            *hitNum = collider->obtainMoreCollisionHitInfo(hitInfos, maxHitInfoNum);
            return true;
        }
        interpolator->nextStep();
    }
    return false;
}

F3 al::Collider::collide(const sead::Vector3f& velocity)
{
    const f32 cStepLengthMax = 35.0f;
    const f32 cStepRate = 0.9f;

    al::SphereHitInfo* hitInfos;
    u32 maxHitInfoNum;
    if (mMaxHitInfoNum != 0) {
        maxHitInfoNum = mMaxHitInfoNum;
        hitInfos = mHitInfos;
    } else {
        al::getCollisionDirector()->getSphereHitInfoBuffer(&hitInfos, &maxHitInfoNum);
    }

    sead::Vector3f checkPosition = { 0.0f, 0.0f, 0.0f };
    sead::Vector3f moveResult = { 0.0f, 0.0f, 0.0f };
    calcCheckPos(&checkPosition);
    sead::Vector3f currentPosition = mPreviousPosition;
    f32 currentRadius = mPreviousRadius;

    f32 stepLength = mRadius * cStepRate;
    if (!(stepLength < mPreviousRadius * cStepRate)) stepLength = mPreviousRadius * cStepRate;
    if (cStepLengthMax < stepLength) stepLength = cStepLengthMax;

    sead::Vector3f floorMove = { 0.0f, 0.0f, 0.0f };
    if ((mFlags & 1) != 0 && !(mFloorDepth < 0.0f) && mFloorHitInfo.mTriangle.isHostMoved()) {
        mFloorHitInfo.mTriangle.calcForceMovePower(&floorMove, checkPosition);
        const sead::Vector3f& floorNormal = mFloorHitInfo.mTriangle.mNormals[0];
        if (floorNormal.x * floorMove.x + floorNormal.y * floorMove.y + floorNormal.z * floorMove.z > 0.0f) {
            al::verticalizeVec(&floorMove, floorNormal, floorMove);
        }
    }

    mHitInfoNum = 0;
    mFloorDepth = -99999.0f;
    mWallDepth = -99999.0f;
    mCeilingDepth = -99999.0f;
    mFixVector.x = 0.0f;
    mFixVector.y = 0.0f;
    mFixVector.z = 0.0f;

    // First to where the floor carries it, then on by the velocity.
    al::SphereInterpolator interpolator;
    sead::Vector3f move; // where it should go, later what is left of the way
    move.setAdd(checkPosition, floorMove);
    interpolator.startInterp(mPreviousPosition, move, mPreviousRadius, mRadius, stepLength);
    s32 hitNum = 0;
    move.setAdd(checkPosition, floorMove);
    move.setSub(move, mPreviousPosition);
    if (!al::isNearZero(move, 0.001f) || !al::isNearZero(mPreviousRadius - mRadius, 0.001f)) {
        findCollidePos(&interpolator, &currentPosition, &currentRadius, hitInfos, maxHitInfoNum);
    }

    stepLength = mPreviousRadius * cStepRate;
    if (cStepLengthMax < stepLength) stepLength = cStepLengthMax;
    move.setAdd(currentPosition, velocity);
    interpolator.startInterp(currentPosition, move, mRadius, mRadius, stepLength);
    hitNum = 0;
    if (!moveUntilHit(this, &interpolator, mPartsFilter, mTriangleFilter, hitInfos, maxHitInfoNum, &hitNum)) {
        moveResult.setSub(currentPosition, checkPosition);
        moveResult.setAdd(moveResult, velocity);
    } else {
        // Slides along what it hits.
        sead::Vector3f fixSum = { 0.0f, 0.0f, 0.0f };
        bool isFirst = true;
        u32 startIndex = 0;
        for (;;) {
            sead::Vector3f fixVector = { 0.0f, 0.0f, 0.0f };
            sead::Vector3f fixNormal = { 0.0f, 0.0f, 0.0f };
            calcResultVec(hitInfos, &fixVector, &fixNormal, isFirst, startIndex);
            isFirst = false;
            startIndex += hitNum;

            interpolator.calcInterp(&currentPosition, &currentRadius, &move);
            currentPosition.setAdd(currentPosition, fixVector);
            fixSum.setAdd(fixSum, fixVector);

            sead::Vector3f fixDirection = fixVector;
            if (al::isNearZero(fixDirection, 0.001f)) fixDirection = fixNormal;
            al::normalizeOrZero(&fixDirection);
            f32 moveIntoWall = move.x * fixDirection.x + move.y * fixDirection.y + move.z * fixDirection.z;
            if (moveIntoWall < 0.0f) move.setMulAdd(-moveIntoWall, fixDirection, move);
            if (velocity.x * move.x + velocity.y * move.y + velocity.z * move.z < 0.0f) break;

            sead::Vector3f endPosition;
            endPosition.setAdd(currentPosition, move);
            interpolator.startInterp(currentPosition, endPosition, currentRadius, mRadius, stepLength);
            interpolator.nextStep();
            hitNum = 0;
            moveUntilHit(this, &interpolator, mPartsFilter, mTriangleFilter, hitInfos, maxHitInfoNum, &hitNum);
            if (interpolator.mRate < 1.0f) continue;

            interpolator.calcInterpPos(&currentPosition);
            if (hitNum > 0) {
                calcResultVec(hitInfos, &fixVector, NULL, false, startIndex);
                currentPosition.setAdd(currentPosition, fixVector);
            }
            break;
        }
        storeCurrentHitInfo(hitInfos);
        mFixVector = fixSum;
        moveResult.setSub(currentPosition, checkPosition);
    }

    mPreviousPosition.setAdd(checkPosition, moveResult);
    mPreviousRadius = mRadius;
    if (mFloorDepth >= 0.0f) {
        mTimeInAir = 0;
        mLastFloorNormal = mFloorHitInfo.mTriangle.mNormals[0];
    } else if (mTimeInAir < mTimeInAir + 1) {
        mTimeInAir++;
    }
    return pack(moveResult.x, moveResult.y, moveResult.z);
}

void al::HitSensor::validateBySystem()
{
    if (!mIsValidBySystem) {
        if (mMaxSensorNum != 0 && mIsValid) mHitGroup->add(this);
        mIsValidBySystem = true;
        mSensorNum = 0;
    }
}

void al::HitSensor::invalidateBySystem()
{
    if (mIsValidBySystem) {
        if (mMaxSensorNum != 0 && mIsValid) mHitGroup->remove(this);
        mIsValidBySystem = false;
        mSensorNum = 0;
    }
}

void al::HitSensor::update()
{
    if (!mFollowPos) {
        sead::Matrix34f* followMtx = mFollowMtx;
        if (!followMtx) return;
        transformVector(&mPosition, followMtx, &mFollowPosOffset);
        return;
    }
    al::LiveActor* parentActor = mParentActor;
    sead::Matrix34f* baseMtx = parentActor->getBaseMtx();
    if (!baseMtx) {
        mPosition.setAdd(*mFollowPos, mFollowPosOffset);
        return;
    }
    rotateVector(&mPosition, baseMtx, &mFollowPosOffset);
    mPosition.setAdd(mPosition, *mFollowPos);
}

bool al::LiveActor::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    return false;
}

void al::LiveActor::attackSensor(al::HitSensor* self, al::HitSensor* other)
{

}

void al::LiveActor::updateCollider()
{
    s32 fixedMove[4];
    sead::Vector3f* vector3f2;
    sead::Vector3f* vector3f3;
    sead::Vector3f* vector3f4;
    F3 q1;
    if (mPoseKeeper) {
        sead::Vector3f* velocity = &al::getVelocity(this);
        if (!mCollider) {
            vector3f2 = al::getTransPtr(this);
            vector3f3 = velocity;
            vector3f4 = vector3f2;
        } else {
            if (mFlags.mIsCollideOff) {
                sead::Vector3f* vector3f6 = al::getTransPtr(this);
                vector3f6->setAdd(*vector3f6, *velocity);
                mCollider->clear();
                return;
            }
            sead::Vector3f* vector3f5 = al::getTransPtr(this);
            q1 = mCollider->collide(*velocity);
            f32 x5 = q1.v[0];
            f32 x6 = q1.v[1];
            f32 x7 = q1.v[2];
            vector3f4 = vector3f5;
            vector3f3 = (sead::Vector3f*)fixedMove;
            vector3f2 = vector3f4;
            field<f32>(fixedMove, 0x0) = x5;
            field<f32>(fixedMove, 0x4) = x6;
            field<f32>(fixedMove, 0x8) = x7;
        }
        vector3f2->setAdd(*vector3f4, *vector3f3);
    }
}

void al::initNerve(al::LiveActor* actor, al::Nerve* nerve, s32 maxStates)
{
    al::NerveKeeper* nerveKeeper = new al::NerveKeeper(actor, nerve, maxStates);
    actor->initNerveKeeper(nerveKeeper);
}

void al::LiveActor::initNerveKeeper(al::NerveKeeper* nerveKeeper)
{
    mNerveKeeper = nerveKeeper;
}

void al::initActorEffectKeeper(al::LiveActor* actor, const al::ActorInitInfo& info, const char* effectName)
{
    void* effectKeeper = operator new(0x14);
    void* newEffectKeeper = effectKeeper;
    if (newEffectKeeper) {
        sead::Matrix34f* baseMtx_ = actor->getBaseMtx();
        sead::Vector3f* transPtr = al::getTransPtr(actor);
        new (newEffectKeeper) al::EffectKeeper(info.mEffectSystem, effectName, transPtr, baseMtx_);
        effectKeeper = newEffectKeeper;
    }
    al::ModelKeeper* modelKeeper = actor->mModelKeeper;
    void* createdKeeper = effectKeeper;
    actor->mEffectKeeper = (al::EffectKeeper*)effectKeeper;
    if (!modelKeeper) return;
    ((al::EffectKeeper*)createdKeeper)->connectToModel(modelKeeper);
}

void al::LiveActor::initAfterPlacement()
{

}

void al::initMaterialProjTex1dRelTransY(al::LiveActor* actor, f32 offset, f32 heightScale)
{
    al::ActorMaterialCtrl* actorMaterialCtrl = actor->mActorMaterialCtrl;
    if (!actorMaterialCtrl) {
        void* newMaterialCtrl = operator new(4);
        if (!newMaterialCtrl) {
            actorMaterialCtrl = NULL;
        } else {
            new (newMaterialCtrl) al::ActorMaterialCtrl();
            actorMaterialCtrl = (al::ActorMaterialCtrl*)newMaterialCtrl;
        }
    }
    void* projTexCtrl = operator new(0xC);
    void* newProjTexCtrl = projTexCtrl;
    if (newProjTexCtrl) {
        sead::Vector3f* trans = &al::getTrans(actor);
        projTexCtrl = newProjTexCtrl;
        new (projTexCtrl) al::ProjTex1dCtrlFixed(trans->y + offset, heightScale);
    }
    field<s32>(actorMaterialCtrl, 0x0) = (s32)projTexCtrl;
    actor->initActorMaterialCtrl(actorMaterialCtrl);
}

void al::LiveActor::init(const al::ActorInitInfo& info)
{

}

void al::LiveActor::control()
{

}

void al::Collider::calcResultVec(al::SphereHitInfo* hitInfos, sead::Vector3f* fixVector, sead::Vector3f* fixNormal, bool isFirst, u32 startIndex)
{
    sead::Vector3f maxFix;
    sead::Vector3f hitFix;
    sead::Vector3f maxNormal;
    sead::Vector3f hitNormal;
    sead::Vector3f minFix;
    sead::Vector3f minNormal;
    f32 y;
    f32 z;
    s32 newFlags;
    u32 infoIndex = startIndex;
    mFlags &= ~0x38;
    u32 checkIndex = infoIndex;
    while (mHitInfoNum > checkIndex) {
        al::SphereHitInfo* checkInfo = &hitInfos[checkIndex];
        hitFix.x = flt((s32)checkInfo->mTriangle.mNormals);
        if (!al::isFloorPolygon(checkInfo->mTriangle.mNormals[0], *mGravityPtr)) {
            if (!al::isWallPolygon(*(sead::Vector3f*)bits(hitFix.x), *mGravityPtr)) {
                if (!checkInfo->isCollisionAtFace()) goto L2F;
                newFlags = mFlags | 32;
            } else {
                if (!checkInfo->isCollisionAtFace()) goto L2F;
                newFlags = mFlags | 16;
            }
            mFlags = newFlags;
        } else if (checkInfo->isCollisionAtFace()) {
            mFlags |= 8;
        }
    L2F:;
        checkIndex = (s32)checkIndex + 1;
    }
    maxFix.x = 0.0f;
    maxFix.y = 0.0f;
    maxFix.z = 0.0f;
    minFix.x = 0.0f;
    minFix.y = 0.0f;
    minFix.z = 0.0f;
    maxNormal.x = 0.0f;
    maxNormal.y = 0.0f;
    maxNormal.z = 0.0f;
    minNormal.x = 0.0f;
    minNormal.y = 0.0f;
    minNormal.z = 0.0f;
    while (mHitInfoNum > infoIndex) {
        al::SphereHitInfo* hitInfo = &hitInfos[infoIndex];
        if (1 != 0) {
            if (!al::isFloorPolygon(hitInfo->mTriangle.mNormals[0], *mGravityPtr)) {
                bool isWall = al::isWallPolygon(hitInfo->mTriangle.mNormals[0], *mGravityPtr);
                u8 flags = mFlags;
                if (!isWall) {
                    if ((flags & 32) != 0) goto L62;
                } else if ((flags & 16) != 0) {
                    goto L62;
                }
            } else if ((mFlags & 8) != 0) {
                goto L62;
            }
            hitInfo->calcFixVector(&hitFix, &hitNormal);
            goto L66;
        }
    L62:;
        hitInfo->calcFixVectorNormal(&hitFix, &hitNormal);
    L66:;
        f32 x25 = hitFix.x;
        if (maxFix.x < x25) {
            maxFix.x = x25;
        } else {
            f32 x26 = minFix.x;
            if (x25 > x26) x25 = x26;
            minFix.x = x25;
        }
        y = hitFix.y;
        if (maxFix.y < y) {
            maxFix.y = y;
        } else {
            f32 y2 = minFix.y;
            if (y > y2) y = y2;
            minFix.y = y;
        }
        z = hitFix.z;
        if (maxFix.z < z) {
            maxFix.z = z;
        } else {
            f32 z2 = minFix.z;
            if (z > z2) z = z2;
            minFix.z = z;
        }
        if (!fixNormal) {
            if ((mFlags & 2) == 0) goto L101;
        } else {
            f32 x27 = hitNormal.x;
            if (maxNormal.x < x27) {
                maxNormal.x = x27;
            } else {
                f32 x28 = minNormal.x;
                if (x27 > x28) x27 = x28;
                minNormal.x = x27;
            }
            f32 y3 = hitNormal.y;
            if (maxNormal.y < y3) {
                maxNormal.y = y3;
            } else {
                f32 y4 = minNormal.y;
                if (y3 > y4) y3 = y4;
                minNormal.y = y3;
            }
            f32 z3 = hitNormal.z;
            if (maxNormal.z < z3) {
                maxNormal.z = z3;
                if ((mFlags & 2) == 0) goto L101;
            } else {
                f32 z4 = minNormal.z;
                if (z3 > z4) z3 = z4;
                minNormal.z = z3;
                if ((mFlags & 2) == 0) goto L101;
            }
        }
        if (hitInfo->mTriangle.isHostMoved()) {
            f32 x29 = hitInfo->mMovingReaction.x;
            f32 y5 = hitInfo->mMovingReaction.y;
            if (!(0.0f > hitFix.x * x29 + hitFix.y * y5 + hitFix.z * hitInfo->mMovingReaction.z)) {
                if (maxFix.x < x29) {
                    maxFix.x = x29;
                } else {
                    f32 x30 = minFix.x;
                    if (x29 > x30) x29 = x30;
                    minFix.x = x29;
                }
                if (maxFix.y < y5) {
                    maxFix.y = y5;
                } else {
                    f32 y6 = minFix.y;
                    if (!(y5 > y6)) y6 = y5;
                    minFix.y = y6;
                }
                f32 z5 = hitInfo->mMovingReaction.z;
                if (maxFix.z < z5) {
                    maxFix.z = z5;
                } else {
                    f32 z6 = minFix.z;
                    if (z5 > z6) z5 = z6;
                    minFix.z = z5;
                }
                if (fixNormal) {
                    f32 x31 = hitInfo->mMovingReaction.x;
                    if (maxNormal.x < x31) {
                        maxNormal.x = x31;
                    } else {
                        f32 x32 = minNormal.x;
                        if (x31 > x32) x31 = x32;
                        minNormal.x = x31;
                    }
                    f32 y7 = hitInfo->mMovingReaction.y;
                    if (maxNormal.y < y7) {
                        maxNormal.y = y7;
                    } else {
                        f32 y8 = minNormal.y;
                        if (y7 > y8) y7 = y8;
                        minNormal.y = y7;
                    }
                    f32 z7 = hitInfo->mMovingReaction.z;
                    if (maxNormal.z < z7) {
                        maxNormal.z = z7;
                    } else {
                        f32 z8 = minNormal.z;
                        if (z7 > z8) z7 = z8;
                        minNormal.z = z7;
                    }
                }
            }
        }
    L101:;
        infoIndex = (s32)infoIndex + 1;
    }
    sead::Vector3f* vector3f = fixVector;
    vector3f->setAdd(maxFix, minFix);
    if (fixNormal) {
        vector3f = fixNormal;
        vector3f->setAdd(maxNormal, minNormal);
    }
}

u32 al::Collider::obtainMoreCollisionHitInfo(al::SphereHitInfo* hitInfos, u32 maxHitInfoNum)
{
    u32 strikeNum = al::getStrikeSphereInfoNum();
    s32 addNum = 0;
    s32 strikeIndex = addNum;
    if ((s32)strikeNum != 0) {
        while (mHitInfoNum + addNum < maxHitInfoNum) {
            al::SphereHitInfo* strikeInfo = al::getStrikeSphereInfo(strikeIndex);
            s32 infoIndex = mHitInfoNum + addNum;
            s32 wordIndex = infoIndex * 0x11;
            addNum++;
            field<s32>(hitInfos, wordIndex * 8) = (s32)strikeInfo->mTriangle.mCollisionParts;
            s32 hitInfo = (s32)((u8*)hitInfos + wordIndex * 8);
            field<s32>(hitInfo, 0x4) = (s32)strikeInfo->mTriangle.mPrism;
            field<s32>(hitInfo, 0x8) = bits(strikeInfo->mTriangle.mNormals[0].x);
            field<s32>(hitInfo, 0xC) = bits(strikeInfo->mTriangle.mNormals[0].y);
            field<s32>(hitInfo, 0x10) = bits(strikeInfo->mTriangle.mNormals[0].z);
            field<f32>(hitInfo, 0x14) = strikeInfo->mTriangle.mNormals[1].x;
            field<f32>(hitInfo, 0x18) = strikeInfo->mTriangle.mNormals[1].y;
            field<s32>(hitInfo, 0x1C) = bits(strikeInfo->mTriangle.mNormals[1].z);
            field<s32>(hitInfo, 0x20) = bits(strikeInfo->mTriangle.mNormals[2].x);
            field<s32>(hitInfo, 0x24) = bits(strikeInfo->mTriangle.mNormals[2].y);
            field<s32>(hitInfo, 0x28) = bits(strikeInfo->mTriangle.mNormals[2].z);
            field<s32>(hitInfo, 0x2C) = bits(strikeInfo->mTriangle.mNormals[3].x);
            field<s32>(hitInfo, 0x30) = bits(strikeInfo->mTriangle.mNormals[3].y);
            field<s32>(hitInfo, 0x34) = bits(strikeInfo->mTriangle.mNormals[3].z);
            field<s32>(hitInfo, 0x38) = bits(strikeInfo->mTriangle.mVertices[0].x);
            field<s32>(hitInfo, 0x3C) = bits(strikeInfo->mTriangle.mVertices[0].y);
            field<s32>(hitInfo, 0x40) = bits(strikeInfo->mTriangle.mVertices[0].z);
            field<s32>(hitInfo, 0x44) = bits(strikeInfo->mTriangle.mVertices[1].x);
            field<s32>(hitInfo, 0x48) = bits(strikeInfo->mTriangle.mVertices[1].y);
            field<s32>(hitInfo, 0x4C) = bits(strikeInfo->mTriangle.mVertices[1].z);
            field<s32>(hitInfo, 0x50) = bits(strikeInfo->mTriangle.mVertices[2].x);
            field<s32>(hitInfo, 0x54) = bits(strikeInfo->mTriangle.mVertices[2].y);
            field<s32>(hitInfo, 0x58) = bits(strikeInfo->mTriangle.mVertices[2].z);
            field<s32>(hitInfo, 0x5C) = bits(strikeInfo->mDepth);
            field<s32>(hitInfo, 0x60) = bits(strikeInfo->mHitPosition.x);
            field<s32>(hitInfo, 0x64) = bits(strikeInfo->mHitPosition.y);
            field<s32>(hitInfo, 0x68) = bits(strikeInfo->mHitPosition.z);
            field<s32>(hitInfo, 0x6C) = bits(strikeInfo->mSpherePosition.x);
            strikeIndex++;
            field<s32>(hitInfo, 0x70) = bits(strikeInfo->mSpherePosition.y);
            field<s32>(hitInfo, 0x74) = bits(strikeInfo->mSpherePosition.z);
            field<s32>(hitInfo, 0x78) = bits(strikeInfo->mMovingReaction.x);
            field<s32>(hitInfo, 0x7C) = bits(strikeInfo->mMovingReaction.y);
            field<s32>(hitInfo, 0x80) = bits(strikeInfo->mMovingReaction.z);
            field<u8>(hitInfo, 0x84) = strikeInfo->mHitLocation;
            if ((u32)strikeIndex >= strikeNum) goto L70;
        }
        u32 hitInfoNum = mHitInfoNum;
        mHitInfoNum = maxHitInfoNum;
        return maxHitInfoNum - hitInfoNum;
    }
L70:;
    mHitInfoNum += addNum;
    return addNum;
}

bool al::EffectEmitter::tryDelete(bool isKillParticle)
{
    nw::eft::Handle* handle = mHandle;
    nw::eft::EmitterSet* emitterSet = handle->mEmitterSet;
    if (!emitterSet || handle->mEmitterSetId != emitterSet->mId || emitterSet->mEmitterNum <= 0) return false;
    if (emitterSet->mIsStopCalc != 0) emitterSet->mIsStopCalc = 0;
    if (!isKillParticle) {
        if (emitterSet->mIsFade == 0) emitterSet->mIsFade = 1;
    } else if (!emitterSet->mHasEndlessParticles) {
        emitterSet->kill();
    } else {
        emitterSet->killEndlessEmitters();
    }
    return true;
}

void al::ModelKeeper::initSilhouetteMaterial()
{
    s32 i = 0;
    S_0025C74C_C* resModel = mModelCtr->unkC;
    s32 materialNum = field<s32>(resModel, 0xBC);
    if (materialNum > 0) {
        s32 v2 = data_003A2D5C & 1;
        s32 v3 = (u32)(data_003DAEF0 << 0x1E) >> 6;
        do {
            s32 dictOffset = field<s32>(resModel, 0xC0);
            s32 material = (s32)(dictOffset != 0 ? (u8*)resModel + dictOffset + 0xC0 : NULL);
            if (material != 0) {
                s32 node = material + (i << 4);
                s32 materialOffset = field<s32>(node, 0x28);
                material = materialOffset == 0 ? 0 : node + materialOffset + 0x28;
            }
            field<s32>(material, 0x118) = 1;
            field<s32>(material, 0x11C) = field<s32>(material, 0x11C) & ~0x70 | 0x41;
            field<s32>(material, 0x124) = field<s32>(material, 0x124) & ~0x3000000 | v3;
            field<s32>(material, 0x158) = field<s32>(material, 0x158) & ~0x70 | 0x11;
            i++;
            field<s32>(material, 0x160) = field<s32>(material, 0x160) & (-0x778) | 0x30;
            field<s32>(material, 0x12C) = 3;
            field<s32>(material, 0x140) = field<s32>(material, 0x140) & ~0x100 | v2 << 8;
            field<s32>(material, 0x14C) = field<s32>(material, 0x14C) & ~0xF | 6;
            field<f32>(material, 0x130) = 0.0f;
            field<f32>(material, 0x134) = 0.0f;
            field<f32>(material, 0x138) = 0.0f;
            field<f32>(material, 0x13C) = 0.3f;
            field<s32>(material, 0x150) = 0x4D000000;
            field<s32>(material, 0x148) = field<s32>(material, 0x148) & (s32)0xFF00FFF8 | 0x100000;
            field<s32>(material, 0x2B8) = 0;
            field<s32>(material, 0x2D0) = 0;
        } while (i < materialNum);
    }
}

void al::initActorByInitActorFile(al::LiveActor* actor, const al::ActorInitInfo& info, const sead::SafeString& actorName, const sead::SafeString& archivePath, const char* suffix)
{
    f32 b3184;
    const char* b2180;
    const char* animArcName2;
    f32 transOffset2;
    const char* b133c;
    s32 b1188[45];
    f32 transOffset;
    f32 b33c;
    s32 b338;
    s32 b2a8[70];
    const char* b178;
    const char* animArcName;
    s32 b154;
    const char* b150;
    const char* b14c;
    f32 bfc;
    f32 bf8;
    s32 size2;
    s32 y;
    const char* animArchivePath;
    f32 z;
    al::Resource* resource = al::findOrCreateResource(archivePath);
    sead::FormatFixedSafeString<128> yamlName;
    al::createFileNameBySuffix(&yamlName, "InitActor", suffix);
    al::ByamlIter initActorIter(resource->getByml(yamlName));
    field<s32>(b2a8, 0xC) = 0;
    if (initActorIter.tryGetStringByKey((const char**)((s32)b2a8 + 0xC), "Pose")) {
        s32 poseName = field<s32>(b2a8, 0xC);
        field<s32>(b2a8, 0x4) = poseName;
        if (poseName != 0) {
            s32 i = 0;
            while (!al::isEqualString((const char*)((s32*)&data_003EF600)[i * 2], (const char*)field<s32>(b2a8, 0x4))) {
                i++;
                if (i >= 4) goto L39;
            }
            s32 initPoseFunction = data_003EF604[i * 2];
            if (initPoseFunction != 0) ((void (*)(s32))initPoseFunction)((s32)actor);
        }
    }
L39:;
    al::initActorSRT(actor, info);
    al::ByamlIter modelIter;
    if (initActorIter.tryGetIterByKey(&modelIter, "Model")) {
        animArcName = NULL;
        modelIter.tryGetStringByKey(&animArcName, "AnimArc");
        field<s32>(b2a8, 0x110) = 1;
        modelIter.tryGetIntByKey((s32*)((s32)b2a8 + 0x110), "BlendAnimMax");
        s32 animArcName3 = (s32)animArcName;
        if (animArcName3 == 0) {
            animArchivePath = NULL;
        } else {
            new (b2a8) sead::FormatFixedSafeString<256>("ObjectData/%s", animArcName3);
            animArchivePath = ((sead::SafeString*)b2a8)->cstr();
        }
        const char* archivePathString = archivePath.cstr();
        al::initActorModel(actor, info, initActorIter, archivePathString, field<s32>(b2a8, 0x110), animArchivePath);
    }
    if (actor->mModelKeeper) {
        s32 hasModel = al::isExistModel(actor);
        if (hasModel != 0) {
            field<s32>(b2a8, 0x4) = (s32)b2a8 + 0xC;
            const char* lightYamlName = "InitLight";
            field<s32>(b2a8, 0x8) = 64;
            field<u8>(b2a8, 0x4B) = 0;
            field<u8>(b2a8, 0xC) = 0;
            field<s32>(b2a8, 0x0) = (s32)data_003D7AF8;
            if (suffix) {
                ((sead::BufferedSafeString*)b2a8)->format("InitLight_%s", suffix);
                if (al::isExistModelResourceYaml(actor, ((sead::SafeString*)b2a8)->cstr(), NULL)) lightYamlName = ((sead::SafeString*)b2a8)->cstr();
            }
            if (al::isExistModelResourceYaml(actor, lightYamlName, NULL)) {
                al::ByamlIter lightIter(al::getModelResourceYaml(actor, lightYamlName, NULL));
                al::initActorLight(actor, lightIter);
            }
        }
    }
    new ((void*)((s32)b2a8 + 16)) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 16), "MaterialController")) {
        new (b2a8) al::ByamlIter();
        if (!((al::ByamlIter*)((s32)b2a8 + 16))->tryGetIterByKey((al::ByamlIter*)b2a8, "ProjTex1dRelTransY")) {
            if (((al::ByamlIter*)((s32)b2a8 + 16))->tryGetIterByKey((al::ByamlIter*)b2a8, "ProjTex1dLocalTransY")) {
                field<f32>(b2a8, 0x8) = 0.0f;
                ((al::ByamlIter*)b2a8)->tryGetFloatByKey((f32*)((s32)b2a8 + 8), "Offset");
                transOffset = 300.0f;
                ((al::ByamlIter*)b2a8)->tryGetFloatByKey(&transOffset, "HeightScale");
                al::initMaterialProjTex1dFollowTransY(actor, field<f32>(b2a8, 0x8), transOffset);
            }
        } else {
            transOffset2 = 0.0f;
            ((al::ByamlIter*)b2a8)->tryGetFloatByKey(&transOffset2, "Offset");
            field<f32>(b2a8, 0x8) = 300.0f;
            ((al::ByamlIter*)b2a8)->tryGetFloatByKey((f32*)((s32)b2a8 + 8), "HeightScale");
            al::initMaterialProjTex1dRelTransY(actor, transOffset2, field<f32>(b2a8, 0x8));
        }
    }
    new ((void*)((s32)b2a8 + 8)) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 8), "Executor")) {
        field<s32>(b2a8, 0x0) = 0;
        if (!((al::ByamlIter*)((s32)b2a8 + 8))->tryGetStringByKey((const char**)b2a8, "CategoryName")) {
            al::initExecutorDefault(actor, info);
        } else {
            al::initExecutor(actor, info, (const char*)field<s32>(b2a8, 0x0));
        }
    }
    field<s32>(b2a8, 0x4) = (s32)b2a8 + 0xC;
    field<s32>(b2a8, 0x8) = 128;
    field<u8>(b2a8, 0x8B) = 0;
    field<u8>(b2a8, 0xC) = 0;
    field<s32>(b2a8, 0x0) = (s32)data_003D7ABC;
    al::createFileNameBySuffix((sead::BufferedSafeString*)b2a8, "InitSensor", suffix);
    field<s32>(b2a8, 0x90) = (s32)b2a8 + 0x98;
    field<s32>(b2a8, 0x94) = 128;
    field<u8>(b2a8, 0x117) = 0;
    field<u8>(b2a8, 0x98) = 0;
    field<s32>(b2a8, 0x8C) = (s32)data_003D7ABC;
    al::createFileNameBySuffix((sead::BufferedSafeString*)((s32)b2a8 + 0x8C), "init", suffix);
    al::ByamlIter byamlIter;
    sead::FormatFixedSafeString<128> string("%s.byml", ((sead::SafeString*)b2a8)->cstr());
    if (!resource->isExistFile(string)) {
        new ((void*)((s32)b1188 + 0x28)) sead::FormatFixedSafeString<128>("%s.byml", ((sead::SafeString*)((s32)b2a8 + 0x8C))->cstr());
        if (!resource->isExistFile(*(sead::SafeString*)((s32)b1188 + 0x28))) goto L1D1;
        al::ByamlIter byamlIter3(resource->getByml(*(sead::SafeString*)((s32)b2a8 + 0x8C)));
        byamlIter3.tryGetIterByKey(&byamlIter, "Sensor");
        if (byamlIter.getSize() <= 0) goto L1D1;
    } else {
        al::ByamlIter byamlIter6(resource->getByml(*(sead::SafeString*)b2a8));
        byamlIter = byamlIter6;
    }
    size2 = byamlIter.getSize();
    if (size2 > 0) {
        al::initHitSensor(actor, size2);
        s32 j = 0;
        do {
            new ((void*)((s32)b1188 + 64)) al::ByamlIter();
            if (byamlIter.tryGetIterByIndex((al::ByamlIter*)((s32)b1188 + 64), j)) {
                b2180 = NULL;
                if (((al::ByamlIter*)((s32)b1188 + 64))->tryGetStringByKey(&b2180, "Name")) {
                    b150 = NULL;
                    if (((al::ByamlIter*)((s32)b1188 + 64))->tryGetStringByKey(&b150, "Type")) {
                        b3184 = 0.0f;
                        ((al::ByamlIter*)((s32)b1188 + 64))->tryGetFloatByKey(&b3184, "Radius");
                        b154 = 8;
                        ((al::ByamlIter*)((s32)b1188 + 64))->tryGetIntByKey(&b154, "MaxCount");
                        s32 x89 = bits(sead::Vector3f::zero.x);
                        y = bits(sead::Vector3f::zero.y);
                        field<s32>(b1188, 0x30) = bits(sead::Vector3f::zero.z);
                        field<s32>(b1188, 0x28) = x89;
                        field<s32>(b1188, 0x2C) = y;
                        al::tryGetByamlV3f((sead::Vector3f*)((s32)b1188 + 0x28), *(al::ByamlIter*)((s32)b1188 + 64));
                        s32 v80 = alSensorFunction::findSensorTypeByName(b150);
                        if (v80 == 0xD) b154 = 0;
                        al::addHitSensor(actor, b2180, v80, (u16)b154, b3184, *(sead::Vector3f*)((s32)b1188 + 0x28));
                        b14c = NULL;
                        ((al::ByamlIter*)((s32)b1188 + 64))->tryGetStringByKey(&b14c, "Joint");
                        const char* p11 = b14c;
                        if (p11) al::setHitSensorJointMtx(actor, b2180, p11);
                    }
                }
            }
            j++;
        } while (j < size2);
    }
L1D1:;
    al::ByamlIter byamlIter2;
    if (initActorIter.tryGetIterByKey(&byamlIter2, "Collision")) {
        b178 = NULL;
        byamlIter2.tryGetStringByKey(&b178, "Name");
        field<s32>(b2a8, 0x4) = (s32)b2a8 + 0xC;
        field<s32>(b2a8, 0x8) = 256;
        field<u8>(b2a8, 0x10B) = 0;
        field<u8>(b2a8, 0xC) = 0;
        field<s32>(b2a8, 0x0) = (s32)data_003D7AD0;
        if (!b178) b178 = al::getBaseName(al::getResourceName(resource));
        al::HitSensor* hitSensor2 = NULL;
        field<s32>(b2a8, 0x10C) = 0;
        if (byamlIter2.tryGetStringByKey((const char**)((s32)b2a8 + 0x10C), "Sensor")) hitSensor2 = al::getHitSensor(actor, (const char*)field<s32>(b2a8, 0x10C));
        sead::Matrix34f* matrix34f = NULL;
        animArcName2 = NULL;
        byamlIter2.tryGetStringByKey(&animArcName2, "Joint");
        const char* animArcName22 = animArcName2;
        if (animArcName22) matrix34f = al::getJointMtxPtr(actor, animArcName22);
        al::initActorCollisionWithResource(actor, resource, b178, hitSensor2, matrix34f, suffix);
    }
    new ((void*)((s32)b2a8 + 16)) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 16), "Collider")) {
        b33c = 0.0f;
        ((al::ByamlIter*)((s32)b2a8 + 16))->tryGetFloatByKey(&b33c, "Radius");
        s32 y2 = bits(sead::Vector3f::zero.y);
        field<s32>(b2a8, 0x4) = bits(sead::Vector3f::zero.x);
        field<s32>(b2a8, 0x8) = y2;
        al::tryGetByamlV3f((sead::Vector3f*)((s32)b2a8 + 4), *(al::ByamlIter*)((s32)b2a8 + 16));
        actor->initCollider(0, b33c, field<f32>(b2a8, 0x8));
    }
    new ((void*)((s32)b2a8 + 8)) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 8), "Effect")) {
        b133c = NULL;
        if (((al::ByamlIter*)((s32)b2a8 + 8))->tryGetStringByKey(&b133c, "Name")) al::initActorEffectKeeper(actor, info, b133c);
    }
    field<s32>(b2a8, 0x10) = 0;
    field<s32>(b2a8, 0x0) = 0;
    if (al::tryGetLayoutSoundInfo(initActorIter, (const char**)((s32)b2a8 + 16), (s32*)b2a8)) al::initActorSeKeeper(actor, sead::SafeString((const char*)field<s32>(b2a8, 0x10)), field<s32>(b2a8, 0x0), NULL, NULL);
    new ((void*)((s32)b2a8 + 8)) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 8), "Rail") && al::isExistRail(info)) actor->initRailKeeper(info);
    new (b2a8) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)b2a8, "Switch")) {
        s32 v124 = ((al::ByamlIter*)b2a8)->isExistKey("UseAppear");
        if (v124 != 0) {
            al::IUseStageSwitch* iUseStageSwitch = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch) iUseStageSwitch = &((al::IUseStageSwitch&)*actor);
            al::initStageSwitchAppear(iUseStageSwitch, info);
        }
        s32 v128 = ((al::ByamlIter*)b2a8)->isExistKey("UseKill");
        if (v128 != 0) {
            al::IUseStageSwitch* iUseStageSwitch2 = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch2) iUseStageSwitch2 = &((al::IUseStageSwitch&)*actor);
            al::initStageSwitchKill(iUseStageSwitch2, info);
        }
        s32 v132 = ((al::ByamlIter*)b2a8)->isExistKey("UseDeadOn");
        if (v132 != 0) {
            al::IUseStageSwitch* iUseStageSwitch3 = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch3) iUseStageSwitch3 = &((al::IUseStageSwitch&)*actor);
            al::initSwitchDeadOn(iUseStageSwitch3, info);
        }
        s32 v136 = ((al::ByamlIter*)b2a8)->isExistKey("UseReadA");
        if (v136 != 0) {
            al::IUseStageSwitch* iUseStageSwitch4 = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch4) iUseStageSwitch4 = &((al::IUseStageSwitch&)*actor);
            al::initStageSwitchA(iUseStageSwitch4, info);
        }
        s32 v140 = ((al::ByamlIter*)b2a8)->isExistKey("UseWriteA");
        if (v140 != 0) {
            al::IUseStageSwitch* iUseStageSwitch5 = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch5) iUseStageSwitch5 = &((al::IUseStageSwitch&)*actor);
            al::initStageSwitchWriteA(iUseStageSwitch5, info);
        }
        s32 v144 = ((al::ByamlIter*)b2a8)->isExistKey("UseReadB");
        if (v144 != 0) {
            al::IUseStageSwitch* iUseStageSwitch6 = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch6) iUseStageSwitch6 = &((al::IUseStageSwitch&)*actor);
            al::initStageSwitchB(iUseStageSwitch6, info);
        }
        s32 v148 = ((al::ByamlIter*)b2a8)->isExistKey("UseWriteB");
        if (v148 != 0) {
            al::IUseStageSwitch* iUseStageSwitch7 = (al::IUseStageSwitch*)(void*)actor;
            if (iUseStageSwitch7) iUseStageSwitch7 = &((al::IUseStageSwitch&)*actor);
            al::initStageSwitchWriteB(iUseStageSwitch7, info);
        }
    }
    al::initActorClipping(actor, info);
    field<s32>(b2a8, 0x4) = (s32)b2a8 + 0xC;
    field<s32>(b2a8, 0x8) = 128;
    field<u8>(b2a8, 0x8B) = 0;
    field<u8>(b2a8, 0xC) = 0;
    field<s32>(b2a8, 0x0) = (s32)data_003D7ABC;
    al::createFileNameBySuffix((sead::BufferedSafeString*)b2a8, "InitClipping", suffix);
    al::ByamlIter byamlIter5;
    new (b1188) sead::FormatFixedSafeString<128>("%s.byml", ((sead::SafeString*)b2a8)->cstr());
    if (!resource->isExistFile(*(sead::SafeString*)b1188)) {
        field<s32>(b2a8, 0x90) = (s32)b2a8 + 0x98;
        field<s32>(b2a8, 0x94) = 128;
        field<u8>(b2a8, 0x117) = 0;
        field<u8>(b2a8, 0x98) = 0;
        field<s32>(b2a8, 0x8C) = (s32)data_003D7ABC;
        al::createFileNameBySuffix((sead::BufferedSafeString*)((s32)b2a8 + 0x8C), "InitActor", suffix);
        sead::FormatFixedSafeString<128> string2("%s.byml", ((sead::SafeString*)((s32)b2a8 + 0x8C))->cstr());
        if (resource->isExistFile(string2)) {
            al::ByamlIter byamlIter4(resource->getByml(*(sead::SafeString*)((s32)b2a8 + 0x8C)));
            byamlIter4.tryGetIterByKey(&byamlIter5, "Clipping");
        }
    } else {
        new ((void*)((s32)b2a8 + 0x90)) al::ByamlIter(resource->getByml(*(sead::SafeString*)b2a8));
        copy<2>(&byamlIter5, (void*)((s32)b2a8 + 0x90));
    }
    string.mBuffer[104] = 0;
    byamlIter5.tryGetBoolByKey((bool*)&string.mBuffer[104], "Invalidate");
    if (string.mBuffer[104] != 0) al::invalidateClipping(actor);
    bf8 = 0.0f;
    if (!byamlIter5.tryGetFloatByKey(&bf8, "Radius")) {
        if (actor->mModelKeeper) {
            sead::Vector3f* vector3f = &al::getScale(actor);
            f32 x190 = vector3f->x;
            f32 y3 = vector3f->y;
            if (!(x190 > 0.0f)) x190 = -x190;
            if (!(y3 > 0.0f)) y3 = -y3;
            z = vector3f->z;
            if (!(x190 > y3)) x190 = y3;
            if (!(z > 0.0f)) z = -z;
            if (x190 > z) z = x190;
            al::setClippingInfo(actor, NULL, al::calcModelBoundingRadius(actor) * z);
        }
    } else {
        al::setClippingInfo(actor, NULL, bf8);
    }
    bfc = 0.0f;
    if (byamlIter5.tryGetFloatByKey(&bfc, "NearClipDistance")) al::setNearClipDistance(actor, bfc);
    new ((void*)((s32)b2a8 + 8)) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 8), "GroupClipping")) {
        b338 = 16;
        ((al::ByamlIter*)((s32)b2a8 + 8))->tryGetIntByKey(&b338, "MaxCount");
        al::initGroupClipping(actor, info, b338);
    }
    if (actor->mModelKeeper) {
        s32 v187 = al::isExistModel(actor);
        if (v187 != 0) {
            field<s32>(b2a8, 0x4) = (s32)b2a8 + 0xC;
            const char* p16 = "InitShadow";
            field<s32>(b2a8, 0x8) = 64;
            field<u8>(b2a8, 0x4B) = 0;
            field<u8>(b2a8, 0xC) = 0;
            field<s32>(b2a8, 0x0) = (s32)data_003D7AF8;
            if (suffix) {
                ((sead::BufferedSafeString*)b2a8)->format("InitShadow_%s", suffix);
                if (al::isExistModelResourceYaml(actor, ((sead::SafeString*)b2a8)->cstr(), NULL)) p16 = ((sead::SafeString*)b2a8)->cstr();
            }
            if (al::isExistModelResourceYaml(actor, p16, NULL)) al::initActorShadow(actor, info, p16);
        }
    }
    new (b2a8) al::ByamlIter();
    if (initActorIter.tryGetIterByKey((al::ByamlIter*)b2a8, "Flag")) {
        new ((void*)((s32)b2a8 + 8)) al::ByamlIter();
        if (((al::ByamlIter*)b2a8)->tryGetIterByKey((al::ByamlIter*)((s32)b2a8 + 8), "MaterialCode")) al::validateMaterialCode(actor);
    }
    const char* p17 = al::getBaseName(actorName.cstr());
    al::initActorActionKeeper(actor, p17, suffix, NULL);
    if (actor->mModelKeeper && !al::tryStartActionIfExist(actor, p17)) {
        al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
        if (actorActionKeeper) actorActionKeeper->startActionWithAnim(p17);
    }
    if (actor->getNerveKeeper()) {
        al::NerveKeeper* nerveKeeper6 = actor->getNerveKeeper();
        if (nerveKeeper6->mActionCtrl) actor->startNerveAction();
    }
    if (!actor->mSubActorKeeper) al::initSubActorKeeper(actor, info, suffix, 0);
}

void al::ModelKeeper::enableMaterialFog()
{
    s32 i = 0;
    S_0025C74C_C* resModel = mModelCtr->unkC;
    s32 materialNum = field<s32>(resModel, 0xBC);
    if (materialNum > 0) {
        do {
            s32 dictOffset = field<s32>(resModel, 0xC0);
            s32 material = (s32)(dictOffset != 0 ? (u8*)resModel + dictOffset + 0xC0 : NULL);
            if (material != 0) {
                s32 node = material + (i << 4);
                s32 materialOffset = field<s32>(node, 0x28);
                material = materialOffset == 0 ? 0 : node + materialOffset + 0x28;
            }
            i++;
            field<s32>(material, 0x18) |= 16;
            field<s32>(material, 0x29C) = 0;
        } while (i < materialNum);
    }
}

al::ModelKeeper::ModelKeeper()
{
    mModelCtr = NULL;
    mModelName = NULL;
    field<s32>(this, 0x8) = 0;
    mSilhouetteModel = NULL;
}

al::Resource* al::findOrCreateResource(const sead::SafeString& path)
{
    return alProjectInterface::getSystemKit()->mResourceSystem->findOrCreateResource(path);
}

al::Resource* al::ResourceSystem::findOrCreateResource(const sead::SafeString& path)
{
    al::ResourceCategoryIter categoryIter;
    al::Resource* resource = findResourceCore(path, NULL);
    if (resource) return resource;
    const char* currentCategoryName = findCategoryName(path);
    if (!currentCategoryName) {
        currentCategoryName = mCurrentCategoryName;
        if (!currentCategoryName) currentCategoryName = "\203\126\201\133\203\223" /* シーン */;
    }
    al::findResourceCategory(&categoryIter, this, currentCategoryName);
    al::ResourceCategoryBuffer* buffer = categoryIter.mBuffer;
    s32 capacity = buffer->mCapacity;
    al::ResourceCategory** categories = buffer->mBuffer;
    s32 categoryIndex = categoryIter.mIndex + buffer->mHead;
    if (capacity <= categoryIndex) categoryIndex -= capacity;
    return createResource(path, categories[categoryIndex]);
}

void al::getAreaChildInfoByIndex(al::ByamlIter* child, const al::ByamlIter& iter, s32 index)
{
    al::ByamlIter byamlIter;
    if (((al::ByamlIter&)iter).tryGetIterByKey(&byamlIter, "AreaChildren")) byamlIter.tryGetIterByIndex(child, index);
}

void al::AnimPlayerSimple::setFrameRate(f32 frameRate)
{
    nw::gfx::AnimEvaluator* animObj = mAnimObj;
    animObj->mAnimFrameController.mStepFrame = frameRate;
    if (frameRate == 0.0f) {
        animObj->mIsCacheDirty = true;
        animObj->updateCache();
    }
    bindAnim(mAnimObj);
    mIsPlaying = true;
}

bool al::isExistModelResourceYaml(al::LiveActor* actor, const char* name, const char* suffix)
{
    return al::isExistResourceYaml(actor->mModelKeeper->mModelCtr->mResource, name, suffix);
}

bool al::isExistResourceYaml(al::Resource* resource, const char* name, const char* suffix)
{
    s32 fileName[54];
    if (!suffix) {
        new (fileName) sead::FormatFixedSafeString<64>("%s.byml", name);
        return resource->isExistFile(*(sead::SafeString*)fileName);
    }
    field<s32>(fileName, 0x4) = (s32)fileName + 0xC;
    field<s32>(fileName, 0x8) = 128;
    field<u8>(fileName, 0x8B) = 0;
    field<u8>(fileName, 0xC) = 0;
    field<s32>(fileName, 0x0) = (s32)data_003D7ABC;
    al::createFileNameBySuffix((sead::BufferedSafeString*)fileName, name, suffix);
    new ((void*)((s32)fileName + 0x8C)) sead::FormatFixedSafeString<64>("%s.byml", ((sead::SafeString*)fileName)->cstr());
    return resource->isExistFile(*(sead::SafeString*)((s32)fileName + 0x8C));
}

const char* al::getMaterialCodeName(s32 floorCode, s32 materialCode)
{
    return floorCode == 2 || floorCode == 3 ? sFloorCodeNames[floorCode] : sFloorCodeNames[materialCode + 4];
}

bool al::ClippingActorInfoList::isExist(al::LiveActor* actor)
{
    s32 infoNum = mInfoNum;
    s32 i = 0;
    if (infoNum > 0) {
        al::ClippingActorInfo** infos = mInfos;
        while (infos[i]->mActor != actor) {
            i++;
            if (infoNum <= i) return false;
        }
        return true;
    }
    return false;
}

al::Resource* al::ModelCtr::getAnimResource()
{
    al::Resource* animResource = mAnimResource;
    return !animResource ? mResource : animResource;
}

void al::LiveActor::initPoseKeeper(al::ActorPoseKeeperBase* poseKeeper)
{
    mPoseKeeper = poseKeeper;
}

u8* al::getAnimResourceYaml(al::LiveActor* actor, const char* name, const char* suffix)
{
    bool isExist = al::isExistResourceYaml(actor->mModelKeeper->mModelCtr->mResource, name, suffix);
    al::ModelCtr* modelCtr = actor->mModelKeeper->mModelCtr;
    if (!isExist) return al::getResourceYaml(modelCtr->getAnimResource(), name, suffix);
    return al::getResourceYaml(modelCtr->mResource, name, suffix);
}

u8* al::getResourceYaml(al::Resource* resource, const char* name, const char* suffix)
{
    s32 fileName[39];
    if (suffix) {
        field<s32>(fileName, 0x4) = (s32)fileName + 0xC;
        field<s32>(fileName, 0x8) = 128;
        field<u8>(fileName, 0x8B) = 0;
        field<u8>(fileName, 0xC) = 0;
        field<s32>(fileName, 0x0) = (s32)data_003D7ABC;
        al::createFileNameBySuffix((sead::BufferedSafeString*)fileName, name, suffix);
        name = ((sead::SafeString*)fileName)->cstr();
    }
    return resource->getByml(name);
}

void al::ActionEffectCtrl::startAction(const char* actionName)
{
    al::Effect* effects;
    mActionName = actionName;
    for (s32 i = 0; mInfoNum > i; i++) {
        al::ActionEffectInfo* actionEffectInfo = &mInfos[i];
        if (actionEffectInfo->mIsActive && !al::isEqualString(mActionName, actionEffectInfo->mActionInfo->mActionName)) {
            al::IUseEffectKeeper* user = mUser;
            al::EffectKeeper* effectKeeper = user->getEffectKeeper();
            const char* effectName = actionEffectInfo->mEffectName;
            s32 j = 0;
            if (effectKeeper->mEffectNum > 0) {
                for (;;) {
                    effects = effectKeeper->mEffects[j];
                    if (al::isEqualString(effects->mName, effectName)) break;
                    j++;
                    if (effectKeeper->mEffectNum <= j) goto L58;
                }
                if (effects->isExistLoopResource()) {
                    const char* actionName2 = mActionName;
                    for (s32 k = 0; mInfoNum > k; k++) {
                        al::ActionEffectInfo* actionEffectInfo2 = &mInfos[k];
                        if (actionEffectInfo2 != actionEffectInfo && actionEffectInfo2->mActionInfo->mIsKeepEmitter && al::isEqualString(actionEffectInfo2->mEffectName, actionEffectInfo->mEffectName) && al::isEqualString(actionEffectInfo2->mActionInfo->mActionName, actionName2) && actionEffectInfo2->mActionInfo->mStartFrame <= 0) goto L58;
                    }
                    al::tryDeleteEffect(mUser, actionEffectInfo->mEffectName);
                }
            }
        L58:;
            actionEffectInfo->mIsActive = false;
        }
    }
    for (s32 m = 0; mInfoNum > m; m++) {
        al::ActionEffectInfo* actionEffectInfo3 = &mInfos[m];
        if (al::isEqualString(mActionName, actionEffectInfo3->mActionInfo->mActionName)) {
            actionEffectInfo3->mIsActive = true;
            if (actionEffectInfo3->mActionInfo->mStartFrame < 0) al::tryEmitEffect(mUser, actionEffectInfo3->mEffectName, NULL);
        }
    }
}

void al::HitSensorKeeper::validateBySystem()
{
    for (s32 i = 0; mSensorNum > i; i++) {
        mSensors[i]->validateBySystem();
    }
}

void alActorSystemFunction::addToExecutorMovement(al::LiveActor* actor)
{
    actor->mActorExecuteInfo->mRequestKeeper->request(actor, cExecuteRequest_AddMovement);
}

f32 al::getActionFrame(al::LiveActor* actor)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActionAnimCtrl* animCtrl = actorActionKeeper->mAnimCtrl;
        if (animCtrl) return animCtrl->getActionFrame();
    }
    return al::getAnimFrame(actor, cActionAnimType_None);
}

f32 al::getAnimFrame(al::LiveActor* actor, ActionAnimType animType)
{
    if (animType == cActionAnimType_None) {
        al::ModelCtr* modelCtr = actor->mModelKeeper->mModelCtr;
        al::AnimPlayerSkl* sklAnim = modelCtr->mSklAnim;
        if (sklAnim) return sklAnim->getAnimFrame(0);
        al::AnimPlayerSimple* mclAnim = modelCtr->mMclAnim;
        if (!mclAnim) {
            mclAnim = modelCtr->mMtpAnim;
            if (!mclAnim) {
                mclAnim = modelCtr->mMtsAnim;
                if (!mclAnim) {
                    al::AnimPlayerMat* matAnim = modelCtr->mMatAnim;
                    if (matAnim) return matAnim->getAnimFrame(0);
                    mclAnim = modelCtr->mVisAnim;
                    if (!mclAnim) return 0.0f;
                }
            }
        }
        return mclAnim->getFrame();
    }
    if (animType == cActionAnimType_Skl) return actor->mModelKeeper->mModelCtr->mSklAnim->getAnimFrame(0);
    if (animType == cActionAnimType_Mcl) return actor->mModelKeeper->mModelCtr->mMclAnim->getFrame();
    if (animType == cActionAnimType_Mtp) return actor->mModelKeeper->mModelCtr->mMtpAnim->getFrame();
    if (animType == cActionAnimType_Mts) return actor->mModelKeeper->mModelCtr->mMtsAnim->getFrame();
    if (animType == cActionAnimType_Mat) return actor->mModelKeeper->mModelCtr->mMatAnim->getAnimFrame(0);
    if (animType == cActionAnimType_Vis) return actor->mModelKeeper->mModelCtr->mVisAnim->getFrame();
    return 0.0f;
}

al::LightDirector* al::getLightDirector()
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    return liveActorKit->mLightDirector;
}

void al::lerpColor(sead::Color4f* out, const sead::Color4f& start, const sead::Color4f& end, f32 rate)
{
    f32 x = 1.0f - rate;
    out->r = start.r * x + end.r * rate;
    out->g = start.g * x + end.g * rate;
    out->b = start.b * x + end.b * rate;
    out->a = start.a * x + end.a * rate;
}

u32 al::Resource::getFileSize(const sead::SafeString& path)
{
    u32 fileSize;
    sead::ArchiveFileDevice* fileDevice = mDevice;
    fileSize = 0;
    fileDevice->tryGetFileSize(&fileSize, path);
    return fileSize;
}

void al::CollisionParts::resetAllMtxPrivate(const sead::Matrix34f& mtx)
{
    copyMatrix(&mPrevBaseMtx, (sead::Matrix34f*)&mtx);
    copyMatrix(&mBaseMtx, (sead::Matrix34f*)&mtx);
    copyMatrix(&mNextBaseMtx, (sead::Matrix34f*)&mtx);
    invertMatrix(&mPrevBaseInvMtx, &mPrevBaseMtx);
    copyMatrix(&mBaseInvMtx, &mPrevBaseInvMtx);
    al::calcMtxScale(&mInvMtxScale, mBaseInvMtx);
    f32 x24 = mInvMtxScale.x;
    f32 y = mInvMtxScale.y;
    f32 z = mInvMtxScale.z;
    mInvScale = (x24 + y + z) * 0.33333334f;
    mInvScaleReciprocal = 3.0f / (x24 + y + z);
}

void al::CollisionParts::syncMtx(const sead::Matrix34f& mtx)
{
    copyMatrix(&mNextBaseMtx, (sead::Matrix34f*)&mtx);
    makeEqualScale(&mNextBaseMtx);
}

f32 al::CollisionParts::makeEqualScale(sead::Matrix34f* mtx)
{
    sead::Vector3f mtxScale;
    al::calcMtxScale(&mtxScale, *mtx);
    sead::Vector3f difference;
    difference.x = mtxScale.x - mtxScale.y;
    difference.y = mtxScale.y - mtxScale.z;
    difference.z = mtxScale.z - mtxScale.x;
    if (al::isNearZero(difference, 0.001f)) return mtxScale.x;

    f32 baseScale = 1.0f;
    f32 scaleX, scaleY, scaleZ;
    if (mEqualScaleType == 1) {
        baseScale = (mtxScale.x + mtxScale.y + mtxScale.z) * (1.0f / 3.0f);
        scaleX = baseScale / mtxScale.x;
        scaleY = baseScale / mtxScale.y;
        scaleZ = baseScale / mtxScale.z;
    } else if (mEqualScaleType == 2) {
        scaleX = 1.0f / mtxScale.x;
        scaleY = 1.0f / mtxScale.y;
        scaleZ = 1.0f / mtxScale.z;
    }
    for (s32 i = 0; i < 3; i++) {
        mtx->m[i][0] *= scaleX;
        mtx->m[i][1] *= scaleY;
        mtx->m[i][2] *= scaleZ;
    }
    return baseScale;
}

s32 al::getAreaObjArg3(al::AreaObj* areaObj)
{
    s32 arg;
    s32 arg2;
    al::ByamlIter* placementInfo = areaObj->mPlacementInfo;
    if (placementInfo) {
        arg = -1;
        if (placementInfo->tryGetIntByKey(&arg, "Arg3")) {
            arg2 = arg;
            return arg2;
        }
    }
    arg2 = -1;
    return arg2;
}

s32 al::getAreaObjArg7(al::AreaObj* areaObj)
{
    s32 arg;
    s32 arg2;
    al::ByamlIter* placementInfo = areaObj->mPlacementInfo;
    if (placementInfo) {
        arg = -1;
        if (placementInfo->tryGetIntByKey(&arg, "Arg7")) {
            arg2 = arg;
            return arg2;
        }
    }
    arg2 = -1;
    return arg2;
}

s32 al::getAreaObjArg6(al::AreaObj* areaObj)
{
    s32 arg;
    s32 arg2;
    al::ByamlIter* placementInfo = areaObj->mPlacementInfo;
    if (placementInfo) {
        arg = -1;
        if (placementInfo->tryGetIntByKey(&arg, "Arg6")) {
            arg2 = arg;
            return arg2;
        }
    }
    arg2 = -1;
    return arg2;
}

s32 al::getAreaObjArg5(al::AreaObj* areaObj)
{
    s32 arg;
    s32 arg2;
    al::ByamlIter* placementInfo = areaObj->mPlacementInfo;
    if (placementInfo) {
        arg = -1;
        if (placementInfo->tryGetIntByKey(&arg, "Arg5")) {
            arg2 = arg;
            return arg2;
        }
    }
    arg2 = -1;
    return arg2;
}

s32 al::getAreaObjArg4(al::AreaObj* areaObj)
{
    s32 arg;
    s32 arg2;
    al::ByamlIter* placementInfo = areaObj->mPlacementInfo;
    if (placementInfo) {
        arg = -1;
        if (placementInfo->tryGetIntByKey(&arg, "Arg4")) {
            arg2 = arg;
            return arg2;
        }
    }
    arg2 = -1;
    return arg2;
}

bool al::isExistModel(al::LiveActor* actor)
{
    s32 modelKeeper = (s32)actor->mModelKeeper;
    if (modelKeeper != 0) modelKeeper = 1;
    return modelKeeper;
}

bool al::tryGetByamlS16(s16* value, const al::ByamlIter& iter, const char* key)
{
    s32 readValue;
    s32 isFound = 0;
    readValue = isFound;
    if (((al::ByamlIter&)iter).tryGetIntByKey(&readValue, key)) {
        isFound = 1;
        *value = readValue;
    }
    return isFound;
}

bool al::isEqualStringPtr(const char* a, const char* b)
{
    s32 isEqual;
    if (strcasecmp(a, b) == 0) {
        isEqual = 1;
    } else {
        isEqual = 0;
    }
    return isEqual;
}

void al::offStageSwitchA(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_A);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* stageSwitchAccesser3 = stageSwitchAccesser;
    if (stageSwitchAccesser3) stageSwitchAccesser3->offSwitch();
}

bool al::ByamlIter::isTypeArray()
{
    u8* data = mRootNode;
    return data && *data == 0xC0 ? 1 : 0;
}

al::LiveActor* al::getShadow(al::LiveActor* actor, const char* name)
{
    return actor->mShadowKeeper->findShadow(name);
}

void al::AnimResourceTable::add(const char* name, void* resource)
{
    al::AnimResource* animResource = &mResources[mResourceNum];
    animResource->mName = al::createStringIfInStack(name);
    animResource->mResource = resource;
    mResourceNum++;
}

al::AnimResourceTable::AnimResourceTable(s32 maxResourceNum)
{
    mResourceNum = 0;
    mResources = NULL;
    void* resources = operator new[](maxResourceNum << 3);
    if (resources) constructArray(resources, (void*)&construct<al::AnimResource>, 8, maxResourceNum);
    mResources = (al::AnimResource*)resources;
}

bool al::isExistAnimResourceYaml(al::LiveActor* actor, const char* name, const char* suffix)
{
    s32 animResource;
    if (al::isExistResourceYaml(actor->mModelKeeper->mModelCtr->mResource, name, suffix)) {
        animResource = 1;
    } else {
        animResource = (s32)actor->mModelKeeper->mModelCtr->getAnimResource();
        if (animResource != 0) return al::isExistResourceYaml(actor->mModelKeeper->mModelCtr->getAnimResource(), name, suffix);
    }
    return animResource;
}

bool alAnimFunction::checkPass(f32 frame, f32 frameRate, f32 checkFrame)
{
    return checkFrame >= 0.0f && frame - frameRate < checkFrame && frame >= checkFrame ? 1 : 0;
}

void al::onStageSwitch(al::StageSwitchAccesser* accesser)
{
    if (-1 == accesser->mSwitchId >> 0x1F) return;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mStageSwitchDirector->onSwitch(accesser);
}

// Is there a switch at all (its number isn't -1)?
bool al::StageSwitchAccesser::FUN_0024e734()
{
    return (mSwitchId >> 0x1F) + 1;
}

sead::Vector3f* al::getScalePtr(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    return (sead::Vector3f*)vcall<s32>(poseKeeper, 0x1C);
}

al::Resource* al::getModelResource(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelCtr->mResource;
}

bool al::ByamlIter::isTypeContainer()
{
    s32 isContainer;
    u8* data = mRootNode;
    if (data) {
        u8 nodeType = *data;
        if (nodeType == 0xC0 || nodeType == 0xC1) {
            isContainer = 1;
            return isContainer;
        }
    }
    isContainer = 0;
    return isContainer;
}

const char* al::createStringIfInStack(const char* string)
{
    const char* result = string;
    if (al::isInStack((void*)string)) {
        s32 bufferSize = (s32)strlen(result) + 1;
        void* copiedString = operator new[](bufferSize);
        snprintf((const char*)copiedString, bufferSize, "%s", string);
        result = (const char*)copiedString;
    }
    return result;
}

bool cfl::closeHiddenDatabase()
{
    s32 v = 1;
    if (cfl::isInitialized()) {
        if (cfl::isInitialized()) {
            cfl::Manager* manager = cfl::getManager();
            if (manager->mIsBusy) return v;
        }
        u16* p = &sCflHiddenDatabase->mRegisterData[97].mName[9];
        if (field<u8>(p, 0xA08) != 0) {
            field<s32>(p, 0xA04) = 0;
            v = 0;
            field<u8>(p, 0xA08) = 0;
        }
    }
    return v;
}

u32 cfl::getHiddenDatabaseBufferSize()
{
    return 0x3D860;
}

CflResult cfl::openHiddenDatabase(void* buffer)
{
    CflResult result = cCflResult_InvalidParam;
    if (buffer) {
        result = cCflResult_NotInitialized;
        if (cfl::isInitialized()) {
            if (cfl::isInitialized()) {
                cfl::Manager* manager = cfl::getManager();
                if (manager->mIsBusy) goto L22;
            }
            u16* p = &sCflHiddenDatabase->mRegisterData[97].mName[9];
            if (field<u8>(p, 0xA08) == 0) {
                field<s32>(p, 0xA04) = (s32)buffer;
                __aeabi_memclr(buffer, 0x3D860);
                cfl::FileAccessor* sCflDatabaseFile2 = sCflDatabaseFile;
                sCflDatabaseFile2->mIsWrite = false;
                sCflDatabaseFile2->mIsFlush = true;
                cfl::openFile(sCflDatabaseFile2, (s32)&cfl::onHiddenFileOpened);
                result = sCflDatabaseFile2->mResult;
            }
        }
    }
L22:;
    CflResult v5 = result;
    if (result != cCflResult_Busy) return v5;
    return cfl::waitAsync();
}

al::NerveKeeper::NerveKeeper(void* host, al::Nerve* nerve, s32 maxStates)
{
    mNerve = NULL;
    mStep = 0;
    mStateCtrl = NULL;
    mActionCtrl = NULL;
    mHost = host;
    mNextNerve = nerve;
    if (maxStates > 0) {
        mStateCtrl = new al::NerveStateCtrl(maxStates);
    }
}

Spotlight* al::NerveKeeper::update()
{
    al::Nerve* nerve;
    if (!mNextNerve) {
        nerve = mNerve;
    } else {
        al::NerveStateCtrl* stateCtrl = mStateCtrl;
        if (stateCtrl) {
            stateCtrl->tryEndCurrentState();
            mStateCtrl->startState(mNextNerve);
        }
        nerve = mNextNerve;
        mNextNerve = NULL;
        mNerve = nerve;
        mStep = 0;
    }
    nerve->execute(this);
    mStep++;
    al::Nerve* nextNerve = mNextNerve;
    if (nextNerve) {
        al::NerveStateCtrl* stateCtrl2 = mStateCtrl;
        if (stateCtrl2) {
            stateCtrl2->tryEndCurrentState();
            mStateCtrl->startState(mNextNerve);
        }
        nextNerve = mNextNerve;
        mNextNerve = NULL;
        mNerve = nextNerve;
        mStep = 0;
    }
    return (Spotlight*)nextNerve;
}

void al::initActorAudioKeeper(al::LiveActor* actor, const al::ActorSeInfo& info)
{
    al::AudioKeeper* newAudioKeeper = new al::AudioKeeper(info.mUserName, info.mMaxSeNum);
    al::ModelKeeper* modelKeeper = actor->mModelKeeper;
    actor->mAudioKeeper = newAudioKeeper;
    if (modelKeeper) {
        void* createdKeeper = newAudioKeeper;
        field<s32>(createdKeeper, 0x30) = (s32)new al::JointMtxFinder(actor->mModelKeeper);
    }
    al::AudioKeeper* audioKeeper = actor->mAudioKeeper;
    if (!info.mTransPtr) {
        audioKeeper->initSource2D(info);
        return;
    }
    audioKeeper->initSource3D(info);
}

void al::AudioKeeper::initSource2D(const al::ActorSeInfo& info)
{
    unk2C = (s32)new al::SoundPosition2D();
    al::SeEmitterSourceFactory sourceSetting;
    sourceSetting.mDefaultSourceName = "\212\302\213\253\211\271\214\271" /* 環境音源 */;
    init(info, &sourceSetting);
}

al::AudioKeeper::AudioKeeper(const sead::SafeString& name, s32 maxSeNum)
    : mIsValid(false), mActionHolder(NULL), mEmitterHolder(NULL), mSeList(NULL),
      mName(sead::HeapSafeString::allocBuffer(name.calcLength() + 1), name.calcLength() + 1)
{
    *(s32*)&mName = (s32)data_003DA190;
    mName.copy(name);
    unk2C = 0;
    mJointMtxFinder = NULL;
    mMapSoundCode = NULL;
    unk38 = 0;
    mVolumeControl = NULL;
    mSeList = new al::SeList(al::getSoundDirector(), maxSeNum);
    mVolumeControl = new al::SoundVolumeControl(1);
    al::splitStringAtColon(&mUserName, &mActionGroupName, mName);
}

sead::Vector3f& rp::tryGetPlayerTrans(al::LiveActor* actor)
{
    if (!al::getPlayerActor()) return (sead::Vector3f&)sead::Vector3f::zero;
    return rp::getPlayerPos();
}

void alActorSystemFunction::addToExecutorDraw(al::LiveActor* actor)
{
    actor->mActorExecuteInfo->mRequestKeeper->request(actor, cExecuteRequest_AddDraw);
}

void alActorSystemFunction::removeFromExecutorDraw(al::LiveActor* actor)
{
    actor->mActorExecuteInfo->mRequestKeeper->request(actor, cExecuteRequest_RemoveDraw);
}

void al::createFileNameBySuffix(sead::BufferedSafeString* fileName, const char* name, const char* suffix)
{
    if (!suffix) {
        fileName->format(name);
        return;
    }
    fileName->format("%s_%s", name, suffix);
}

void alActorSystemFunction::removeFromExecutorMovement(al::LiveActor* actor)
{
    actor->mActorExecuteInfo->mRequestKeeper->request(actor, cExecuteRequest_RemoveMovement);
}

// Puts the actor on the list for the request and takes it off the opposite one.
void al::ExecuteRequestKeeper::request(al::LiveActor* actor, ExecuteRequest request)
{
    s32 actorNum;
    al::ExecuteRequestInfo* oppositeInfo = NULL;
    s32 requestInfo = field<s32>(this, request * 4);
    if (request == cExecuteRequest_AddMovement) {
        oppositeInfo = mRemoveMovement;
    } else if (request == cExecuteRequest_RemoveMovement) {
        oppositeInfo = mAddMovement;
    } else if (request == cExecuteRequest_AddDraw) {
        oppositeInfo = mRemoveDraw;
    } else if (request == cExecuteRequest_RemoveDraw) {
        oppositeInfo = mAddDraw;
    }
    s32 i = 0;
    if (oppositeInfo->mActorNum > 0) {
        do {
            al::LiveActor** actors = oppositeInfo->mActors;
            al::LiveActor** actorSlot = &actors[i];
            if (*actorSlot != actor) {
                actorNum = oppositeInfo->mActorNum;
            } else {
                s32 actorNum2 = oppositeInfo->mActorNum;
                if (actorNum2 > i) *actorSlot = actors[actorNum2 - 1];
                actorNum = oppositeInfo->mActorNum - 1;
                oppositeInfo->mActorNum = actorNum;
            }
            i++;
        } while (actorNum > i);
    }
    s32 requestActorNum = field<s32>(requestInfo, 0x4);
    s32 j = 0;
    if (requestActorNum > 0) {
        s32 requestActors = field<s32>(requestInfo, 0x8);
        do {
            if ((u32)field<s32>(requestActors, j * 4) == (u32)(s32)actor) return;
            j++;
        } while (requestActorNum > j);
    }
    field<s32>(requestInfo, 0x4) = requestActorNum + 1;
    field<s32>(field<s32>(requestInfo, 0x8), requestActorNum * 4) = (s32)actor;
}

void al::HitSensorKeeper::update()
{
    for (s32 i = 0; mSensorNum > i; i++) {
        mSensors[i]->update();
    }
}

void al::LiveActor::calcAnim()
{
    if (!mFlags.mIsDead && (!mFlags.mIsClipped || mFlags.mIsDrawClipping)) {
        if (mPoseKeeper) alLiveActorFunction::calcAnimDirect(this);
        if (getAudioKeeper()) getAudioKeeper()->update();
    }
}

void al::onStageSwitchB(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_B);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* stageSwitchAccesser3 = stageSwitchAccesser;
    if (stageSwitchAccesser3) al::onStageSwitch(stageSwitchAccesser3);
}

bool al::isValidStageSwitchB(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_B);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return false;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* stageSwitchAccesser3 = stageSwitchAccesser;
    if (stageSwitchAccesser3) return stageSwitchAccesser3->FUN_0024e734();
    return false;
}

s32 al::checkStrikeSphereMovingReaction(const sead::Vector3f& position, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter, f32 radius)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::CollisionDirector* collisionDirector = liveActorKit->mCollisionDirector;
    collisionDirector->mPartsFilter = partsFilter;
    collisionDirector->mTriangleFilter = triangleFilter;
    return collisionDirector->checkStrikeSphere(position, true, radius);
}

void al::setColliderRadius(al::LiveActor* actor, f32 radius)
{
    actor->mCollider->mRadius = radius;
}

void al::validateShadow(al::LiveActor* actor)
{
    al::ShadowKeeper* shadowKeeper = actor->mShadowKeeper;
    if (!shadowKeeper->mIsHidden) return;
    shadowKeeper->update();
    shadowKeeper->show();
}

bool al::listenStageSwitchOnOffA(al::IUseStageSwitch* user, const al::FunctorBase& onSwitchOn, const al::FunctorBase& onSwitchOff)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchListener* listener;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_A);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (stageSwitchAccesser) stageSwitchAccesser2->isTypeKillDeadOn();
    }
    if (!stageSwitchAccesser || !stageSwitchAccesser->FUN_0024e734()) return false;
    listener = new al::StageSwitchListener();
    (listener)->setOnFunctor(onSwitchOn);
    (listener)->setOffFunctor(onSwitchOff);
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mStageSwitchDirector->registerListener(listener, stageSwitchAccesser);
    return true;
}

void al::calcMtxScale(sead::Vector3f* scale, const sead::Matrix34f& mtx)
{
    f32 m = mtx.m[0][0];
    f32 m2 = mtx.m[1][0];
    f32 m3 = mtx.m[2][0];
    scale->x = __builtin_sqrtf(m * m + m2 * m2 + m3 * m3);
    f32 m4 = mtx.m[0][1];
    f32 m5 = mtx.m[1][1];
    f32 m6 = mtx.m[2][1];
    scale->y = __builtin_sqrtf(m4 * m4 + m5 * m5 + m6 * m6);
    f32 m7 = mtx.m[0][2];
    f32 m8 = mtx.m[1][2];
    f32 m9 = mtx.m[2][2];
    scale->z = __builtin_sqrtf(m7 * m7 + m8 * m8 + m9 * m9);
}

bool al::isMclAnimPlaying(al::LiveActor* actor, const char* animName)
{
    return al::isEqualString(animName, actor->mModelKeeper->mModelCtr->mMclAnim->getPlayingAnimName());
}

void startBgm(const sead::SafeString& bgmName)
{
    const char* bgmNameString = bgmName.cstr();
    SoundSystem* soundSystem = getSoundSystem();
    soundSystem->mBgmPlayer->startBgm(bgmNameString);
}

bool al::BgmPlayer::startBgm(const char* bgmName)
{
    s32 bgmLabel;
    bool isStarted;
    if (!mIsMute) {
        mLinePlayer->stop(0);
        s32 i = 0;
        while (!al::isEqualString((const char*)((s32*)&data_003E2AF0)[i * 2], bgmName)) {
            i++;
            if ((u32)i < 9) continue;
            bgmLabel = 0;
        L1C:;
            isStarted = mLinePlayer->start((const char*)bgmLabel, 0);
            return isStarted;
        }
        bgmLabel = data_003E2AF4[i * 2];
        goto L1C;
    }
    isStarted = false;
    return isStarted;
}

void al::BgmDirector::startBgm(const char* bgmName)
{
    if (!isEnableStart()) return;
    mLineDirector->startStageLine(bgmName);
}

void al::BgmDirector::startLineStarBgm(const char* bgmName)
{
    if (!isEnableStart()) return;
    mLineDirector->startStarLine(bgmName);
}

u8* al::getModelResourceYaml(al::LiveActor* actor, const char* name, const char* suffix)
{
    return al::getResourceYaml(actor->mModelKeeper->mModelCtr->mResource, name, suffix);
}

void al::initExecutor(al::LiveActor* actor, const al::ActorInitInfo& info, const char* tableName)
{
    al::registerExecutorActor(actor, info.mExecuteDirector, tableName, tableName);
}

bool al::isCollidedGround(al::LiveActor* actor)
{
    return actor->mCollider->mFloorDepth >= 0.0f ? 1 : 0;
}

bool al::isCollidedWallVelocity(al::LiveActor* actor)
{
    s32 isCollided;
    if (actor->mCollider->mWallDepth >= 0.0f) {
        sead::Vector3f* velocity = &al::getVelocity(actor);
        sead::Vector3f* wallNormal = &actor->mCollider->mWallHitInfo.mTriangle.mNormals[0];
        if (velocity->x * wallNormal->x + velocity->y * wallNormal->y + velocity->z * wallNormal->z < 0.0f) {
            isCollided = 1;
            return isCollided;
        }
    }
    isCollided = 0;
    return isCollided;
}

bool al::isCollidedCeilingVelocity(al::LiveActor* actor)
{
    s32 isCollided;
    if (actor->mCollider->mCeilingDepth >= 0.0f) {
        sead::Vector3f* velocity = &al::getVelocity(actor);
        sead::Vector3f* ceilingNormal = &actor->mCollider->mCeilingHitInfo.mTriangle.mNormals[0];
        if (velocity->x * ceilingNormal->x + velocity->y * ceilingNormal->y + velocity->z * ceilingNormal->z < 0.0f) {
            isCollided = 1;
            return isCollided;
        }
    }
    isCollided = 0;
    return isCollided;
}

bool rp::isPlayerPropellerRise(al::HitSensor* playerSensor)
{
    s32 v = field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0xD8);
    return vcall<bool>(v, 0x4);
}

void al::showSilhouetteModel(al::LiveActor* actor)
{
    al::LiveActor* silhouetteModel = actor->mModelKeeper->mSilhouetteModel;
    if (silhouetteModel->mFlags.mIsHideModel) {
        if (!silhouetteModel->mFlags.mIsDead && !silhouetteModel->mFlags.mIsClipped) {
            al::ModelKeeper* modelKeeper = silhouetteModel->mModelKeeper;
            if (modelKeeper) modelKeeper->show();
            if (silhouetteModel->mShadowKeeper && !silhouetteModel->mFlags.mIsHideShadow) al::validateShadow(silhouetteModel);
            alActorSystemFunction::addToExecutorDraw(silhouetteModel);
        }
        silhouetteModel->mFlags.mIsHideModel = false;
    }
}

void al::startMtpAnim(al::LiveActor* actor, const char* animName)
{
    actor->mModelKeeper->mModelCtr->mMtpAnim->startAnim(animName);
}

f32 al::getColliderRadius(al::LiveActor* actor)
{
    return actor->mCollider->mRadius;
}

void al::copyPose(al::LiveActor* actor, al::LiveActor* source)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x3C, (s32)source->mPoseKeeper);
}

void al::makeMtxSRT(sead::Matrix34f* mtx, al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x40, (s32)mtx);
    al::scaleMtx(mtx, *(sead::Vector3f*)vcall<s32>(poseKeeper, 0x4));
}

void al::initActorPoseTRSV(al::LiveActor* actor)
{
    al::ActorPoseKeeperTRSV* poseKeeper = new al::ActorPoseKeeperTRSV();
    actor->initPoseKeeper((al::ActorPoseKeeperBase*)poseKeeper);
}

void sead::PtrArrayImpl::erase(s32 a1, s32 a2)
{
    if (a1 < 0 || a2 < 0) return;
    s32 ptrNum = mPtrNum;
    if (ptrNum >= a1 + a2) {
        if (ptrNum > a1 + a2) {
            void** ptrs = mPtrs;
            moveMemory(&ptrs[a1], &ptrs[a1 + a2], (ptrNum - (a1 + a2)) * 4);
        }
        mPtrNum -= a2;
    }
}

bool al::isObjectName(const al::ByamlIter& iter, const char* objectName)
{
    const char* name;
    name = NULL;
    bool isEqual = ((al::ByamlIter&)iter).tryGetStringByKey(&name, "name");
    if (isEqual) isEqual = al::isEqualString(name, objectName);
    return isEqual;
}

void al::getLinksInfoByIndex(al::ByamlIter* linkIter, const al::ActorInitInfo& info, s32 index)
{
    al::ByamlIter byamlIter;
    if (info.mPlacementInfo->tryGetIterByKey(&byamlIter, "GenerateChildren")) byamlIter.tryGetIterByIndex(linkIter, index);
}

void al::initChildActorWithArchiveNameNoPlacementInfo(al::LiveActor* actor, const al::ActorInitInfo& info, const sead::SafeString& archiveName, const char* suffix)
{
    sead::FormatFixedSafeString<256> string("ObjectData/%s", archiveName.cstr());
    al::ByamlIter byamlIter;
    al::ActorInitInfo actorInitInfo;
    actorInitInfo.initViewIdHost(&byamlIter, info);
    al::initActorByInitActorFile(actor, actorInitInfo, archiveName.cstr(), string, suffix);
}

bool al::listenStageSwitchOnKill(al::IUseStageSwitch* user, const al::FunctorBase& onKill)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchListener* listener;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_Kill);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return false;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    if (stageSwitchAccesser && stageSwitchAccesser->FUN_0024e734()) {
        listener = new al::StageSwitchListener();
        (listener)->setOnFunctor(onKill);
        al::LiveActorKit* liveActorKit = al::getLiveActorKit();
        liveActorKit->mStageSwitchDirector->registerListener(listener, stageSwitchAccesser);
        return true;
    }
    return false;
}

// Asked by an enemy that is dying: was it the last one of its group?
bool rp::isAllOtherMembersDead(EnemyCounter* group)
{
    s32 memberNum;
    s32 deadNum = 0;
    s32 memberIndex = deadNum;
    if (group->mMemberNum > 0) {
        do {
            IUseEnemyCounter* member = group->mMembers[memberIndex];
            bool isDead = member->isEnemyDead();
            memberNum = group->mMemberNum;
            if (isDead) deadNum++;
            memberIndex++;
        } while (memberNum > memberIndex);
    }
    return group->mItemMemberCount - 1 == deadNum ? 1 : 0;
}

void rp::popCountUpTimer(al::LiveActor* actor)
{
    sead::Vector3f* vector3f = &al::getTrans(actor);
    sead::Quatf* quatf = &al::getQuat(actor);
    ItemCountUpTimer* countUpTimer = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpTimer(actor);
    al::updatePoseQuat(countUpTimer, *quatf);
    al::setTrans(countUpTimer, *vector3f);
    countUpTimer->appear();
}

void al::setMclAnimFrameAndStop(al::LiveActor* actor, f32 frame)
{
    actor->mModelKeeper->mModelCtr->mMclAnim->setFrame(frame);
    actor->mModelKeeper->mModelCtr->mMclAnim->setFrameRate(0.0f);
}

bool al::tryStartMclAnimIfExist(al::LiveActor* actor, const char* animName)
{
    al::AnimPlayerSimple* mclAnim = actor->mModelKeeper->mModelCtr->mMclAnim;
    if (!mclAnim || !mclAnim->isAnimExist(animName)) return false;
    actor->mModelKeeper->mModelCtr->mMclAnim->startAnim(animName);
    return true;
}

s32* al::getActorParamS32(al::LiveActor* actor, const char* name)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActorParamHolder* paramHolder = actorActionKeeper->mParamHolder;
        if (paramHolder) return paramHolder->getParamS32(name);
    }
    return (s32*)data_003A985C;
}

void al::attachToJointAndUpdate(al::LiveActor* actor, al::LiveActor* parent, const char* jointName)
{
    if (actor->mFlags.mIsDead) actor->appear();
    al::updatePoseMtx(actor, al::getJointMtxPtr(parent, jointName));
    alLiveActorFunction::calcAnimDirect(actor);
}

void alLiveActorFunction::calcAnimDirect(al::LiveActor* actor)
{
    sead::Matrix34f matrix;
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x40, (s32)&matrix);
    if (actor->mModelKeeper) {
        al::ActorPoseKeeperBase* poseKeeper2 = actor->mPoseKeeper;
        al::setModelMtxAndScale(actor, matrix, *(sead::Vector3f*)vcall<s32>(poseKeeper2, 0x4));
    }
    if (actor->mCollisionParts) {
        al::ActorPoseKeeperBase* poseKeeper3 = actor->mPoseKeeper;
        al::scaleMtx(&matrix, *(sead::Vector3f*)vcall<s32>(poseKeeper3, 0x4));
        al::syncCollisionMtx(actor, &matrix);
    }
    if (actor->getEffectKeeper()) actor->getEffectKeeper()->update();
    al::SubActorKeeper* subActorKeeper = actor->mSubActorKeeper;
    if (subActorKeeper) alSubActorFunction::tryCalcAnim(subActorKeeper);
}

void al::initActorSeKeeper(al::LiveActor* actor, const sead::SafeString& userName, s32 maxSeNum, sead::Vector3f* transPtr, sead::Matrix34f* baseMtx)
{
    sead::Vector3f* vector3f = transPtr;
    sead::Matrix34f* matrix34f = baseMtx;
    if (!vector3f) {
        vector3f = al::getTransPtr(actor);
        matrix34f = actor->getBaseMtx();
    }
    al::ActorSeInfo actorSeInfo;
    actorSeInfo.mUserName.mStringTop = userName.mStringTop;
    actorSeInfo.mMaxSeNum = maxSeNum;
    actorSeInfo.mTransPtr = vector3f;
    actorSeInfo.mBaseMtx = matrix34f;
    al::initActorAudioKeeper(actor, actorSeInfo);
}

void al::initActorShadow(al::LiveActor* actor, const al::ActorInitInfo& info, const char* suffix)
{
    al::ShadowKeeper* shadowKeeper;
    if (al::isExistModel(actor) && al::isExistModelResourceYaml(actor, suffix, NULL)) {
        al::ByamlIter byamlIter(al::getModelResourceYaml(actor, suffix, NULL));
        shadowKeeper = new al::ShadowKeeper();
        (shadowKeeper)->init(actor, info, byamlIter);
        actor->mShadowKeeper = shadowKeeper;
    }
}

void al::initActorPoseTRSV(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Vector3f& rotate)
{
    actor->mPoseKeeper = (al::ActorPoseKeeperBase*)new al::ActorPoseKeeperTRSV();
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    poseKeeper->mTrans.x = trans.x;
    poseKeeper->mTrans.y = trans.y;
    poseKeeper->mTrans.z = trans.z;
    al::ActorPoseKeeperBase* poseKeeper2 = actor->mPoseKeeper;
    copy<3>((void*)vcall<s32>(poseKeeper2, 0x18), &rotate);
}

void al::LiveActor::movement()
{
    sead::Matrix34f matrix;
    al::SubActorKeeper* isDead = (al::SubActorKeeper*)mFlags.mIsDead;
    if (!isDead) {
        if (mFlags.mIsClipped) {
            isDead = (al::SubActorKeeper*)mFlags.mIsDrawClipping;
            if (!isDead) return;
        }
        al::ModelKeeper* modelKeeper = mModelKeeper;
        if (modelKeeper) modelKeeper->updateAnim();
        if (mFlags.mIsValidMaterialCode && al::isCollidedGround(this)) {
            if (mEffectKeeper) al::setEffectMaterialCode(&((al::IUseEffectKeeper&)*this), al::getCollidedFloorMaterialCodeName(this));
            if (mAudioKeeper) {
                const char* soundCodeName = al::getCollidedFloorSoundCodeName(this);
                mAudioKeeper->setMapSoundCode(soundCodeName);
            }
        }
        al::HitSensorKeeper* hitSensorKeeper = mHitSensorKeeper;
        if (hitSensorKeeper) {
            hitSensorKeeper->attackSensor();
            isDead = (al::SubActorKeeper*)mFlags.mIsDead;
            if (isDead) return;
        }
        al::NerveKeeper* nerveKeeper = mNerveKeeper;
        if (nerveKeeper) {
            nerveKeeper->update();
            isDead = (al::SubActorKeeper*)mFlags.mIsDead;
            if (isDead) return;
        }
        control();
        isDead = (al::SubActorKeeper*)mFlags.mIsDead;
        if (!isDead) {
            updateCollider();
            if (!mModelKeeper) {
                al::EffectKeeper* effectKeeper = mEffectKeeper;
                if (effectKeeper) effectKeeper->update();
                al::AudioKeeper* audioKeeper = mAudioKeeper;
                if (audioKeeper) audioKeeper->update();
                if (mCollisionParts) {
                    al::ActorPoseKeeperBase* poseKeeper = mPoseKeeper;
                    vcall<void>(poseKeeper, 0x40, (s32)&matrix);
                    al::ActorPoseKeeperBase* poseKeeper2 = mPoseKeeper;
                    al::scaleMtx(&matrix, *(sead::Vector3f*)vcall<s32>(poseKeeper2, 0x4));
                    al::syncCollisionMtx(this, &matrix);
                }
            }
            al::ActorActionKeeper* actorActionKeeper = mActorActionKeeper;
            if (actorActionKeeper) actorActionKeeper->update();
            if (mShadowKeeper) {
            }
            al::HitSensorKeeper* hitSensorKeeper2 = mHitSensorKeeper;
            if (hitSensorKeeper2) hitSensorKeeper2->update();
            al::ModelKeeper* modelKeeper2 = mModelKeeper;
            if (modelKeeper2) modelKeeper2->mModelCtr->clearAnimUpdated();
            al::ActorLightCtrl* actorLightCtrl = mActorLightCtrl;
            if (actorLightCtrl && field<s32>(actorLightCtrl, 0x8) == 0) actorLightCtrl->update(mActorExecuteInfo->mDrawer);
            isDead = mSubActorKeeper;
            if (isDead) alSubActorFunction::tryMovement(isDead);
        }
    }
}

void al::updateHitSensors(al::LiveActor* actor)
{
    actor->mHitSensorKeeper->update();
}

void al::initActorActionKeeper(al::LiveActor* actor, const char* modelName, const char* suffix, const char* hitReactionFileName)
{
    al::ActorActionKeeper* actorActionKeeper = al::ActorActionKeeper::tryCreate(actor, modelName, suffix, hitReactionFileName);
    actor->mActorActionKeeper = actorActionKeeper;
    if (!actorActionKeeper) return;
    actorActionKeeper->init();
}

void al::initActorModel(al::LiveActor* actor, const al::ActorInitInfo& info, const char* archivePath, s32 blendAnimMax, const char* animArchivePath)
{
    sead::Matrix34f matrix;
    al::ModelKeeper* modelKeeper;
    modelKeeper = new al::ModelKeeper();
    (modelKeeper)->initResource(archivePath, animArchivePath, false);
    (modelKeeper)->enableMaterialFog();
    (modelKeeper)->createModel(blendAnimMax, NULL);
    actor->mModelKeeper = modelKeeper;
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x40, (s32)&matrix);
    al::ActorPoseKeeperBase* poseKeeper2 = actor->mPoseKeeper;
    al::setModelMtxAndScale(actor, matrix, *(sead::Vector3f*)vcall<s32>(poseKeeper2, 0x4));
}

void al::setScale(al::LiveActor* actor, const sead::Vector3f& scale)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    s32 scalePtr = vcall<s32>(poseKeeper, 0x1C);
    field<s32>(scalePtr, 0x0) = bits(scale.x);
    field<s32>(scalePtr, 0x4) = bits(scale.y);
    field<s32>(scalePtr, 0x8) = bits(scale.z);
}

void PlayerTrigger::set(PlayerCollisionTrigger trigger)
{
    unk4 |= lsl(1, trigger);
}

s32 snprintf(const char* buffer, u32 size, const char* format, ...)
{
    const char* out[2] = { buffer, size != 0 ? buffer + size - 1 : buffer };   // where the next one goes, and the end
    va_list args;
    va_start(args, format);
    s32 length = _printf_char_common(format, out, args, (void*)&_snputc);
    va_end(args);
    if (size != 0) putCharToBuffer(0, out);
    return length;
}

void al::updatePoseRotate(al::LiveActor* actor, const sead::Vector3f& rotate)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x30, (s32)&rotate);
}

al::AreaObjGroup* al::createLinkAreaGroup(al::LiveActor* actor, const al::ActorInitInfo& info, const char* linkName, const char* groupName, const char* areaName)
{
    al::AreaObjGroup* group;
    al::AreaObj* areaObj;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    s32 childNum = al::getAreaChildrenNum(*placementInfo);
    if (childNum > 0) {
        s32 areaNum = 0;
        if (linkName) {
            s32 j = 0;
            do {
                al::ByamlIter byamlIter;
                al::getAreaChildInfoByIndex(&byamlIter, *placementInfo, j);
                if (al::isObjectName(byamlIter, linkName)) areaNum++;
                j++;
            } while (j < childNum);
        } else {
            areaNum = childNum;
        }
        if (areaNum > 0) {
            group = new al::AreaObjGroup(groupName);
            (group)->createBuffer(areaNum);
            for (s32 k = 0; k < childNum; k++) {
                al::ByamlIter byamlIter;
                al::getAreaChildInfoByIndex(&byamlIter, *placementInfo, k);
                if (!linkName || al::isObjectName(byamlIter, linkName)) {
                    areaObj = new al::AreaObj(areaName);
                    vcall<void>(areaObj, 0x8, (s32)&byamlIter);
                    (group)->registerAreaObj(areaObj);
                }
            }
            return group;
        }
    }
    return NULL;
}

void al::initGroupClipping(al::LiveActor* actor, const al::ActorInitInfo& info, s32 maxActorNum)
{
    s32 groupId = alPlacementFunction::getClippingGroupId(info);
    if (groupId < 0) return;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mClippingDirector->initGroupClipping(actor, groupId, maxActorNum);
}

void al::initActorClipping(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mClippingDirector->registerActor(actor, info.mClippingViewId);
}

// The table "Enemy[Movement]", in Japanese.
void al::initExecutorEnemyMovement(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    al::registerExecutorActor(actor, info.mExecuteDirector, "\223\107[Movement]" /* 敵[Movement] */, "\223\107[Movement]" /* 敵[Movement] */);
}

bool rp::isPlayerInAreaObj(S_0026F5E4* areaHolder)
{
    return al::isInAreaObj(areaHolder->mAreaObjGroup, rp::getPlayerPos());
}

bool al::isInAreaObj(al::AreaObjGroup* group, const sead::Vector3f& position)
{
    if (!group) return (s32)group;
    s32 isInside = (s32)group->findAreaObj(position);
    if (isInside != 0) isInside = 1;
    return isInside;
}

al::Triangle::Triangle()
{
    mCollisionParts = NULL;
    mPrism = NULL;
    mNormals[0] = sead::Vector3f::zero;
    mNormals[1] = sead::Vector3f::zero;
    mNormals[2] = sead::Vector3f::zero;
    mNormals[3] = sead::Vector3f::zero;
    mVertices[0] = sead::Vector3f::zero;
    mVertices[1] = sead::Vector3f::zero;
    mVertices[2] = sead::Vector3f::zero;
}

bool al::isNearZero(const sead::Vector3f& vector, f32 tolerance)
{
    f32 x = vector.x;
    f32 y = vector.y;
    f32 z = vector.z;
    return x * x + y * y + z * z < tolerance * tolerance ? 1 : 0;
}

bool rp::isKuriboTowerChildPressed(al::LiveActor* child)
{
    return al::isNerve(child, &sKuriboTowerChildNrvHipDropPressDown);
}

void al::showShadow(al::LiveActor* actor)
{
    bool isHideModel = actor->mFlags.mIsHideModel;
    actor->mFlags.mIsHideShadow = false;
    if (isHideModel) return;
    al::validateShadow(actor);
}

void al::validateCollisionParts(al::LiveActor* actor)
{
    sead::Matrix34f matrix;
    al::CollisionParts* collisionParts = actor->mCollisionParts;
    collisionParts->validate();
    if (collisionParts->mSyncMtx) {
        collisionParts->resetAllMtx();
        return;
    }
    al::makeMtxSRT(&matrix, actor);
    collisionParts->resetAllMtx(matrix);
}

void al::updatePoseMtx(al::LiveActor* actor, sead::Matrix34f* mtx)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x38, (s32)mtx);
}

bool al::isExistShadow(al::LiveActor* actor)
{
    al::ShadowKeeper* shadowKeeper = actor->mShadowKeeper;
    if (!shadowKeeper) return (s32)shadowKeeper;
    return shadowKeeper->isExistShadow();
}

void al::initActorSRT(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (!actor->mPoseKeeper) {
        actor->mPoseKeeper = (al::ActorPoseKeeperBase*)new al::ActorPoseKeeperTRSV();
    }
    vector3.x = 0.0f;
    vector3.y = 0.0f;
    vector3.z = 0.0f;
    al::tryGetTrans(&vector3, info);
    al::setTrans(actor, vector3);
    vector2.x = 0.0f;
    vector2.y = 0.0f;
    vector2.z = 0.0f;
    al::tryGetRotate(&vector2, info);
    al::updatePoseRotate(actor, vector2);
    vector.x = 1.0f;
    vector.y = 1.0f;
    vector.z = 1.0f;
    al::tryGetScale(&vector, info);
    al::setScale(actor, vector);
}

void al::initActorPoseTFSV(al::LiveActor* actor)
{
    al::ActorPoseKeeperTFSV* poseKeeper = new al::ActorPoseKeeperTFSV();
    actor->initPoseKeeper((al::ActorPoseKeeperBase*)poseKeeper);
}

void al::setRotate(al::LiveActor* actor, const sead::Vector3f& rotate)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    copy<3>((void*)vcall<s32>(poseKeeper, 0x18), &rotate);
}

void al::hideShadow(al::LiveActor* actor)
{
    actor->mFlags.mIsHideShadow = true;
    al::hideShadowKeeper(actor);
}

bool al::isExistRail(al::LiveActor* actor)
{
    al::RailKeeper* railKeeper = actor->mRailKeeper;
    if (!railKeeper) return (s32)railKeeper;
    return railKeeper->isExistRail();
}

bool al::tryReceiveMsgPushAndAddVelocity(al::LiveActor* actor, u32 msg, al::HitSensor* other, al::HitSensor* self, f32 power)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if ((s32)msg != 0x29) return false;
    vector2.setSub(self->mPosition, other->mPosition);
    vector3 = vector2;
    if (al::normalizeOrZero(&vector3)) vector3 = *&sead::Vector3f::ez;
    sead::Vector3f* vector3f = &al::getVelocity(actor);
    f32 x13 = power - (vector3f->x * vector3.x + vector3f->y * vector3.y + vector3f->z * vector3.z);
    if (x13 > 0.0f) {
        sead::Vector3f* vector3f2 = al::getVelocityPtr(actor);
        vector.setMul(vector3, x13);
        vector4 = vector;
        vector3f2->setAdd(*vector3f2, vector4);
    }
    return true;
}

void al::AnimPlayerSimple::calcAnim()
{
    if (!mIsPlaying || mIsUpdated) return;
    nw::gfx::AnimEvaluator* animObj = mAnimObj;
    animObj->updateFrame();
}

void nw::gfx::AnimBinding::evaluate(s32 timing)
{
    nw::anim::ResAnimGroupMemberPtr resAnimGroupMemberPtr2;
    s32 result[17]; // an nw::anim::AnimResult: the table, the flags, then the values
    s32 value;
    s32 b44[2];
    nw::anim::ResAnimGroupMemberPtr resAnimGroupMemberPtr;
    nw::anim::ResAnimGroup* resAnimGroup3;
    s32 membersOffset2;
    s32 v32;
    s32 v35;
    void* blendOperationsBegin2;
    s32 v39;
    nw::anim::ResAnimGroupMember* member2;
    s32 v43;
    for (s32 v = 0; (s32)((u8*)mAnimGroupsEnd + -(s32)mAnimGroupsBegin) >> 2 > v; v++) {
        nw::gfx::AnimGroup* animGroupsBegin = mAnimGroupsBegin[v];
        if (animGroupsBegin && (u8)animGroupsBegin->mResAnimGroup->mEvaluationTiming == timing) {
            for (s32 v2 = 0; mMaxAnimObjectNumPerGroup > v2; v2++) {
                void* animObjectsBegin = mAnimObjectsBegin[v * mMaxAnimObjectNumPerGroup + v2];
                if (animObjectsBegin) {
                    s32 v3 = field<s32>(animObjectsBegin, 0xC);
                    if (v3 == 0) {
                        ((nw::gfx::AnimEvaluator*)animObjectsBegin)->updateCacheIfDirty();
                        s32 v6 = 0;
                        s32 v7 = -1;
                        s32 v8 = v6;
                        s32 v9 = field<s32>(field<s32>(animObjectsBegin, 0x54), 0x18);
                        if (v9 > 0) {
                            do {
                                s32 v10 = field<s32>(field<s32>(animObjectsBegin, 0x24), v8 * 4);
                                if (v10 != sNotFoundIndex) {
                                    void* targetFilter = animGroupsBegin->mTargetFilter;
                                    if (targetFilter) {
                                        s32 targetIndicesBegin = animGroupsBegin->mTargetIndicesBegin[v10];
                                        if (v7 != targetIndicesBegin) {
                                            v6 = ((s32 (*)(s32, s32))targetFilter)((s32)animGroupsBegin, targetIndicesBegin) ^ 1;
                                            v7 = targetIndicesBegin;
                                        }
                                        if ((s8)v6 != 0) goto LAF;
                                    }
                                    nw::anim::ResAnimGroup* resAnimGroup = animGroupsBegin->mResAnimGroup;
                                    s32 membersOffset = resAnimGroup->mMembersOffset;
                                    s32 v12 = (s32)(membersOffset == 0 ? NULL : (u8*)resAnimGroup + membersOffset + 0x14);
                                    if (v12 != 0) {
                                        s32 v13 = v12 + (v10 << 4);
                                        s32 v14 = field<s32>(v13, 0x28);
                                        v12 = v14 == 0 ? 0 : v13 + v14 + 0x28;
                                    }
                                    resAnimGroupMemberPtr.mMember = (nw::anim::ResAnimGroupMember*)v12;
                                    field<s32>(b44, 0x4) = (s32)(field<s32>(v12, 0x10) == 3 && field<s32>(v12, 0x14) == 0 ? b44 : animGroupsBegin->mTargetsBegin[v10]);
                                    s32 v15 = (s32)(membersOffset == 0 ? NULL : (u8*)resAnimGroup + membersOffset + 0x14);
                                    if (v15 != 0) {
                                        s32 v16 = v15 + (v10 << 4);
                                        s32 v17 = field<s32>(v16, 0x28);
                                        v15 = v17 == 0 ? 0 : v16 + v17 + 0x28;
                                    }
                                    void* blendOperationsBegin = animGroupsBegin->mBlendOperationsBegin[field<s32>(v15, 0xC)];
                                    if (!blendOperationsBegin) {
                                        value = vcall<s32>(animObjectsBegin, 0x18, field<s32>(b44, 0x4), v10);
                                    } else {
                                        field<s32>(result, 0x4) = 0;
                                        field<s32>(result, 0x0) = (s32)data_003D9100;
                                        s32 v19 = vcall<s32>(animObjectsBegin, 0x18, (s32)result, v10);
                                        value = v19;
                                        if (v19 != 0) vcall<void>(blendOperationsBegin, 0x14, field<s32>(b44, 0x4), value);
                                    }
                                    nw::anim::ResAnimGroupMember* member = resAnimGroupMemberPtr.mMember;
                                    s32 v23 = member->mObjectType != cAnimObjectType_TransformNode || member->mMemberType != 0 ? 0 : 1;
                                    if (v23 == 0 && value != 0) nw::gfx::setAnimValue(&resAnimGroupMemberPtr, animGroupsBegin->mTargetObjectsBegin[v10], (void*)field<s32>(b44, 0x4));
                                }
                            LAF:;
                                v8++;
                            } while (v8 < v9);
                        }
                    } else if (v3 != 1) {
                        vcall<void>(animObjectsBegin, 0x20);
                        nw::anim::ResAnimGroup* resAnimGroup2 = animGroupsBegin->mResAnimGroup;
                        if ((s32)(resAnimGroup2->mFlags & 1) == 0) {
                            s32 memberNum = resAnimGroup2->mMemberNum;
                            s32 v28 = 0;
                            s32 v29 = -1;
                            s32 v30 = v28;
                            if (memberNum > 0) {
                                do {
                                    void* targetFilter2 = animGroupsBegin->mTargetFilter;
                                    if (targetFilter2) {
                                        s32 targetIndicesBegin2 = animGroupsBegin->mTargetIndicesBegin[v30];
                                        if (v29 != targetIndicesBegin2) {
                                            v28 = ((s32 (*)(s32, s32))targetFilter2)((s32)animGroupsBegin, targetIndicesBegin2) ^ 1;
                                            v29 = targetIndicesBegin2;
                                        }
                                        if ((s8)v28 != 0) goto L16B;
                                    }
                                    resAnimGroup3 = animGroupsBegin->mResAnimGroup;
                                    membersOffset2 = resAnimGroup3->mMembersOffset;
                                    v32 = (s32)(membersOffset2 == 0 ? NULL : (u8*)resAnimGroup3 + membersOffset2 + 0x14);
                                    if (v32 != 0) {
                                        s32 v33 = v32 + (v30 << 4);
                                        s32 v34 = field<s32>(v33, 0x28);
                                        v32 = v34 == 0 ? 0 : v33 + v34 + 0x28;
                                    }
                                    resAnimGroupMemberPtr2.mMember = (nw::anim::ResAnimGroupMember*)v32;
                                    field<s32>(b44, 0x4) = (s32)(field<s32>(v32, 0x10) == 3 && field<s32>(v32, 0x14) == 0 ? b44 : animGroupsBegin->mTargetsBegin[v30]);
                                    v35 = (s32)(membersOffset2 == 0 ? NULL : (u8*)resAnimGroup3 + membersOffset2 + 0x14);
                                    if (v35 != 0) {
                                        s32 v36 = v35 + (v30 << 4);
                                        s32 v37 = field<s32>(v36, 0x28);
                                        v35 = v37 == 0 ? 0 : v36 + v37 + 0x28;
                                    }
                                    blendOperationsBegin2 = animGroupsBegin->mBlendOperationsBegin[field<s32>(v35, 0xC)];
                                    if (!blendOperationsBegin2) {
                                        v39 = vcall<s32>(animObjectsBegin, 0x18, field<s32>(b44, 0x4), v30);
                                    } else {
                                        field<s32>(result, 0x4) = 0;
                                        field<s32>(result, 0x0) = (s32)data_003D9100;
                                        v39 = vcall<s32>(animObjectsBegin, 0x18, (s32)result, v30);
                                        if (v39 != 0) vcall<void>(blendOperationsBegin2, 0x14, field<s32>(b44, 0x4), v39);
                                    }
                                    member2 = resAnimGroupMemberPtr2.mMember;
                                    v43 = member2->mObjectType != cAnimObjectType_TransformNode || member2->mMemberType != 0 ? 0 : 1;
                                    if (v43 == 0 && v39 != 0) nw::gfx::setAnimValue(&resAnimGroupMemberPtr2, animGroupsBegin->mTargetObjectsBegin[v30], (void*)field<s32>(b44, 0x4));
                                L16B:;
                                    v30++;
                                } while (v30 < memberNum);
                            }
                        } else {
                            s32 memberNum2 = resAnimGroup2->mMemberNum;
                            for (s32 i = 0; i < memberNum2; i++) {
                                void* targetFilter3 = animGroupsBegin->mTargetFilter;
                                if (!targetFilter3 || ((s32 (*)(s32, s32))targetFilter3)((s32)animGroupsBegin, animGroupsBegin->mTargetIndicesBegin[i]) != 0) vcall<void>(animObjectsBegin, 0x18, (s32)animGroupsBegin->mTargetsBegin[i], i);
                            }
                        }
                    } else {
                        if (field<s32>(animObjectsBegin, 0x64) != field<s32>(animObjectsBegin, 0x68) && field<u8>(animObjectsBegin, 0x58) != 0) {
                            if (field<s32>(animObjectsBegin, 0x54) != 0) {
                                for (s32 j = 0; field<s32>(field<s32>(field<s32>(animObjectsBegin, 0x8), 0x8), 0x10) > j; j++) {
                                    s32 v48 = field<s32>(field<s32>(animObjectsBegin, 0x14), j * 4);
                                    if (v48 != sNotFoundIndex) vcall<void>(animObjectsBegin, 0x18, field<s32>(animObjectsBegin, 0x64) + (v48 << 6), j);
                                }
                            }
                            field<u8>(animObjectsBegin, 0x58) = 0;
                        }
                        s32 v51 = field<s32>(field<s32>(animObjectsBegin, 0x54), 0x18);
                        for (s32 k = 0; k < v51; k++) {
                            s32 v52 = field<s32>(field<s32>(animObjectsBegin, 0x24), k * 4);
                            if (v52 != sNotFoundIndex) {
                                void* targetFilter4 = animGroupsBegin->mTargetFilter;
                                if (!targetFilter4 || ((s32 (*)(s32, s32))targetFilter4)((s32)animGroupsBegin, animGroupsBegin->mTargetIndicesBegin[v52]) != 0) ((nw::gfx::TransformAnimEvaluator*)animObjectsBegin)->evaluateToTarget((nw::gfx::CalculatedTransform*)animGroupsBegin->mTargetsBegin[v52], v52);
                            }
                        }
                    }
                }
            }
        }
    }
}

void nn::math::MTX34MultScale(sead::Matrix34f* out, sead::Matrix34f* mtx, sead::Vector3f* scale)
{
    f32 m;
    f32 m2 = mtx->m[0][3];
    f32 m3 = mtx->m[1][3];
    m = mtx->m[2][3];
    f32 x = scale->x;
    f32 y = scale->y;
    f32 z = scale->z;
    f32 x2 = mtx->m[0][1] * y;
    f32 x3 = mtx->m[0][2] * z;
    f32 x4 = mtx->m[1][0] * x;
    f32 x5 = mtx->m[1][1] * y;
    f32 x6 = mtx->m[1][2] * z;
    f32 x7 = mtx->m[2][0] * x;
    f32 x8 = mtx->m[2][1] * y;
    f32 x9 = mtx->m[2][2] * z;
    out->m[0][0] = mtx->m[0][0] * x;
    out->m[0][1] = x2;
    out->m[0][2] = x3;
    out->m[0][3] = m2;
    out->m[1][0] = x4;
    out->m[1][1] = x5;
    out->m[1][2] = x6;
    out->m[1][3] = m3;
    out->m[2][0] = x7;
    out->m[2][1] = x8;
    out->m[2][2] = x9;
    out->m[2][3] = m;
}

void al::ModelKeeper::setModelMtx(sead::Matrix34f* mtx)
{
    al::setGfxModelWorldMtx(mModelCtr->mGfxModel, mtx);
}

void al::setGfxModelWorldMtx(nw::gfx::Model* model, sead::Matrix34f* mtx)
{
    sead::Matrix34f matrix4;
    sead::Matrix34f matrix3;
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    if (!model) {
        if ((s32)(0x200 & ~model->mWorldTransform.mFlags) != 0) goto L36;
    } else {
        nw::ut::internal::RuntimeTypeInfo* typeInfo = model->getRuntimeTypeInfo();
        for (;;) {
            nw::ut::internal::RuntimeTypeInfo* currentTypeInfo = typeInfo;
            if (currentTypeInfo == &sSkeletalModelTypeInfo) break;
            typeInfo = typeInfo->mParent;
            nw::ut::internal::RuntimeTypeInfo* runtimeTypeInfo7 = typeInfo;
            if (!runtimeTypeInfo7) {
                if ((s32)(0x200 & ~model->mWorldTransform.mFlags) == 0) goto L46;
                goto L36;
            }
        }
        if (!model) {
            if ((s32)(0x200 & ~model->mWorldTransform.mFlags) != 0) goto L36;
        } else {
            field<u8>(field<s32>(model, 0x220), 0x18) = 0;
            u8 v = field<u8>(model, 0x230);
            if (v == 0) func_002D5AD0((S_002D5AD0*)field<s32>(model, 0x220), mtx);
            s32 v4 = (1 & ~field<s32>(field<s32>(field<s32>(model, 0x220), 0x8), 0x28)) == 0 ? 1 : 0;
            if (v4 != 0) {
                nn::math::MTX34InvTranspose(&matrix4, &model->mWorldMatrix);
                nn::math::MTX34Mult(&model->mNormalMtx, mtx, &matrix4);
                return;
            }
            if ((s32)(0x200 & ~model->mWorldTransform.mFlags) != 0) goto L36;
        }
    }
L46:;
    nn::math::MTX34Copy(&model->mNormalMtx, mtx);
    return;
L36:;
    nn::math::MTX34Inverse(&matrix3, &model->mWorldMatrix);
    nn::math::MTX34Transpose(&matrix2, &matrix3);
    nn::math::MTX34Mult(&matrix, &matrix3, &matrix2);
    nn::math::MTX34Mult(&model->mNormalMtx, mtx, &matrix);
}

void al::sendMsgPushAndKillVelocityToTarget(al::LiveActor* actor, al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::LiveActor* parentActor = other->mParentActor;
    if (parentActor->receiveMsg(0x29, self, other)) {
        vector.setSub(other->mPosition, self->mPosition);
        vector2 = vector;
        if (al::normalizeOrZero(&vector2)) vector2 = *&sead::Vector3f::ez;
        sead::Vector3f* vector3f = &al::getVelocity(actor);
        if (vector3f->x * vector2.x + vector3f->y * vector2.y + vector3f->z * vector2.z > 0.0f) {
            sead::Vector3f* vector3f2 = &al::getVelocity(actor);
            al::verticalizeVec(al::getVelocityPtr(actor), vector2, *vector3f2);
        }
    }
}

sead::Vector3f* al::getVelocityPtr(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    return (sead::Vector3f*)vcall<s32>(poseKeeper, 0x20);
}

sead::Vector3f& al::getActorVelocity(al::HitSensor* sensor)
{
    return al::getVelocity(sensor->mParentActor);
}

sead::Vector3f& al::getVelocity(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    return *(sead::Vector3f*)vcall<s32>(poseKeeper, 0x8);
}

void al::setSyncRailToNearestPos(al::LiveActor* actor)
{
    sead::Vector3f* vector3f = &al::getTrans(actor);
    actor->mRailKeeper->mRailRider->moveToNearestRail(*vector3f);
    al::setTrans(actor, actor->mRailKeeper->mRailRider->mPosition);
}

void al::LiveActor::startClipped()
{
    al::ModelKeeper* modelKeeper = mModelKeeper;
    mFlags.mIsClipped = true;
    if (modelKeeper) modelKeeper->hide();
    if (!mFlags.mIsDrawClipping) {
        al::HitSensorKeeper* hitSensorKeeper = mHitSensorKeeper;
        if (hitSensorKeeper) hitSensorKeeper->invalidateBySystem();
        if (getEffectKeeper()) getEffectKeeper()->startClipped();
        if (getAudioKeeper()) getAudioKeeper()->invalidate();
    }
    if (mShadowKeeper) al::hideShadowKeeper(this);
    if (mActorExecuteInfo) {
        if (!mFlags.mIsDrawClipping) alActorSystemFunction::removeFromExecutorMovement(this);
        if (mActorExecuteInfo->mDrawer) alActorSystemFunction::removeFromExecutorDraw(this);
    }
    al::SubActorKeeper* subActorKeeper = mSubActorKeeper;
    if (!subActorKeeper) return;
    alSubActorFunction::trySyncClippingStart(subActorKeeper);
}

void al::LiveActor::endClipped()
{
    bool isDrawClipping = mFlags.mIsDrawClipping;
    mFlags.mIsClipped = false;
    if (!isDrawClipping) {
        al::HitSensorKeeper* hitSensorKeeper = mHitSensorKeeper;
        if (hitSensorKeeper) {
            hitSensorKeeper->validateBySystem();
            al::updateHitSensors(this);
        }
        if (getEffectKeeper()) getEffectKeeper()->endClipped();
        if (getAudioKeeper()) getAudioKeeper()->validate();
    }
    if (mActorExecuteInfo) {
        if (!mFlags.mIsDrawClipping) alActorSystemFunction::addToExecutorMovement(this);
        if (mActorExecuteInfo->mDrawer && !mFlags.mIsHideModel) alActorSystemFunction::addToExecutorDraw(this);
    }
    if (!mFlags.mIsHideModel) {
        al::ModelKeeper* modelKeeper = mModelKeeper;
        if (modelKeeper) modelKeeper->show();
    }
    if (mShadowKeeper && !mFlags.mIsHideModel && !mFlags.mIsHideShadow) al::validateShadow(this);
    al::SubActorKeeper* subActorKeeper = mSubActorKeeper;
    if (!subActorKeeper) return;
    alSubActorFunction::trySyncClippingEnd(subActorKeeper);
}

bool al::tryEmitEffect(al::IUseEffectKeeper* user, const char* effectName, sead::Vector3f* position)
{
    return user->getEffectKeeper()->tryEmitEffect(effectName, position);
}

void al::setVelocityZero(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    s32 velocity = vcall<s32>(poseKeeper, 0x20);
    field<f32>(velocity, 0x0) = 0.0f;
    field<f32>(velocity, 0x4) = 0.0f;
    field<f32>(velocity, 0x8) = 0.0f;
}

// Collision made for a special purpose, a movement limit for example, only counts for an actor with the same purpose.
void al::setColliderFilterSpecialPurpose(al::LiveActor* actor, const char* specialPurpose)
{
    void* filter;
    void* newFilter = operator new(8);
    if (newFilter) {
        field<s32>(newFilter, 0x0) = (s32)data_003D78B8;
        field<s32>(newFilter, 0x4) = (s32)specialPurpose;
        filter = newFilter;
    }
    al::Collider* collider = actor->mCollider;
    if (!newFilter) filter = NULL;
    collider->setCollisionPartsFilter((al::CollisionPartsFilterBase*)filter);
}

void al::setVelocity(al::LiveActor* actor, const sead::Vector3f& velocity)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    copy<3>((void*)vcall<s32>(poseKeeper, 0x20), &velocity);
}

void al::startHitReaction(al::LiveActor* actor, const char* reactionName, sead::Vector3f* position)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActorHitReactionCtrl* hitReactionCtrl = actorActionKeeper->mHitReactionCtrl;
        if (hitReactionCtrl) hitReactionCtrl->startReaction(reactionName, position, NULL, NULL);
    }
}

void al::trySyncStageSwitchKill(al::LiveActor* actor)
{
    al::FunctorBase functor;
    s32 function = data_003A9828;
    s32 adjust = data_003A982C;
    field<s32>(&functor, 0x0) = (s32)data_003D5EAC;
    functor.mFunctionAdjustment = adjust;
    functor.mObject = actor;
    functor.mFunction = function;
    if (actor) actor = (al::LiveActor*)(void*)&((al::IUseStageSwitch&)*actor);
    al::listenStageSwitchOnKill((al::IUseStageSwitch*)(void*)actor, functor);
}

void al::hideModel(al::LiveActor* actor)
{
    if (!actor->mFlags.mIsDead && !actor->mFlags.mIsClipped) {
        al::ModelKeeper* modelKeeper = actor->mModelKeeper;
        if (modelKeeper) modelKeeper->hide();
        if (actor->mShadowKeeper) al::hideShadowKeeper(actor);
        alActorSystemFunction::removeFromExecutorDraw(actor);
    }
    actor->mFlags.mIsHideModel = true;
}

// For something that is only there to be seen: no clipping and nothing that others can touch.
void al::startActionWithoutInteraction(al::LiveActor* actor, const char* actionName)
{
    al::tryStartAction(actor, actionName);
    al::invalidateClipping(actor);
    al::invalidateHitSensors(actor);
    al::onDrawClipping(actor);
    al::onCollide(actor);
}

void al::onCollide(al::LiveActor* actor)
{
    al::Collider* collider = actor->mCollider;
    actor->mFlags.mIsCollideOff = false;
    if (!collider) return;
    collider->clear();
}

bool al::tryGetArg3(s32* arg, const al::ActorInitInfo& info)
{
    s32 value;
    s32 isFound;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (placementInfo->isValid() && placementInfo->tryGetIntByKey(&value, "Arg3")) {
        s32 value2 = value;
        if (value2 != -1) {
            isFound = 1;
            *arg = value2;
            return isFound;
        }
    }
    isFound = 0;
    return isFound;
}

f32 al::getSensorRadius(al::LiveActor* actor, const char* name)
{
    al::HitSensor* sensor = actor->mHitSensorKeeper->getSensor(name);
    return sensor->mRadius;
}

void rp::registerPopCoin(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info, s32 num)
{
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerPopCoin(actor, actorName, num, info);
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerCountUpCoin(actor, actorName, num, info);
}

void BrosWeaponHolder::addWeapon(al::LiveActor* weapon)
{
    s32 ptrNum = mWeaponNum;
    if (ptrNum < mMaxWeaponNum) {
        mWeapons[ptrNum] = weapon;
        mWeaponNum++;
    }
}

f32* al::getActorParamF32(al::LiveActor* actor, const char* name)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActorParamHolder* paramHolder = actorActionKeeper->mParamHolder;
        if (paramHolder) return paramHolder->getParamF32(name);
    }
    return (f32*)data_003A9858;
}

void al::offCollide(al::LiveActor* actor)
{
    actor->mFlags.mIsCollideOff = true;
}

void al::LiveActor::initRailKeeper(const al::ActorInitInfo& info)
{
    mRailKeeper = al::tryCreateRailKeeper(*info.mPlacementInfo);
}

bool al::isExistRail(const al::ActorInitInfo& info)
{
    al::ByamlIter railIter;
    bool isExist = info.mPlacementInfo->tryGetIterByKey(&railIter, "Rail");
    if (isExist) isExist = railIter.isTypeContainer();
    return isExist;
}

void al::initActor(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    s32 objectName[2];
    field<s32>(objectName, 0x0) = 0;
    al::tryGetObjectName((const char**)objectName, info);
    sead::FormatFixedSafeString<256> archivePath("ObjectData/%s", field<s32>(objectName, 0x0));
    al::initActorByInitActorFile(actor, info, (const char*)field<s32>(objectName, 0x0), archivePath, NULL);
}

sead::Vector3f* al::getFrontPtr(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    return (sead::Vector3f*)vcall<s32>(poseKeeper, 0x24);
}

void al::resetPosition(al::LiveActor* actor)
{
    if (actor->mPoseKeeper) alLiveActorFunction::calcAnimDirect(actor);
    if (actor->mHitSensorKeeper) {
        alSensorFunction::clearHitSensors(actor);
        alSensorFunction::updateHitSensorsAll(actor);
    }
    al::Collider* collider = actor->mCollider;
    if (collider) collider->clear();
    if (actor->mCollisionParts) al::resetAllCollisionMtx(actor);
    if (!actor->mShadowKeeper) return;
    al::updateShadow(actor);
}

void rp::initItemCoin(al::LiveActor* actor, const al::ActorInitInfo& info, s32 num)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    ((ItemDirector*)iSceneObj)->registerPopCoin(actor, actor->mActorName, num, info);
    al::ISceneObj* iSceneObj2 = al::getSceneObj(cSceneObjId_ItemDirector);
    ((ItemDirector*)iSceneObj2)->registerCountUpCoin(actor, actor->mActorName, num, info);
}

void al::LiveActor::makeActorDead()
{
    if (mPoseKeeper) al::setVelocityZero(this);
    al::HitSensorKeeper* hitSensorKeeper = mHitSensorKeeper;
    mFlags.mIsDead = true;
    if (hitSensorKeeper) hitSensorKeeper->invalidateBySystem();
    alClippingFunction::removeFromClippingTarget(this);
    al::Collider* collider = mCollider;
    if (collider) collider->clear();
    if (mCollisionParts) al::invalidateCollisionParts(this);
    al::ModelKeeper* modelKeeper = mModelKeeper;
    if (modelKeeper) modelKeeper->hide();
    if (getEffectKeeper()) getEffectKeeper()->killAll();
    if (getAudioKeeper()) getAudioKeeper()->invalidate();
    if (mShadowKeeper) al::hideShadowKeeper(this);
    if (mActorExecuteInfo) {
        alActorSystemFunction::removeFromExecutorMovement(this);
        if (mActorExecuteInfo->mDrawer) alActorSystemFunction::removeFromExecutorDraw(this);
    }
    al::SubActorKeeper* subActorKeeper = mSubActorKeeper;
    if (!subActorKeeper) return;
    alSubActorFunction::trySyncDead(subActorKeeper);
}

void al::LiveActor::makeActorAppeared()
{
    al::HitSensorKeeper* hitSensorKeeper = mHitSensorKeeper;
    if (hitSensorKeeper) hitSensorKeeper->validateBySystem();
    mFlags.mIsDead = false;
    if (mFlags.mIsClipped) endClipped();
    if (!mFlags.mIsHideModel) {
        al::ModelKeeper* modelKeeper = mModelKeeper;
        if (modelKeeper) modelKeeper->show();
    }
    al::resetPosition(this);
    if (mCollisionParts) al::validateCollisionParts(this);
    al::ActorLightCtrl* actorLightCtrl = mActorLightCtrl;
    if (actorLightCtrl) {
        s32 calcType = field<s32>(actorLightCtrl, 0x8);
        if (calcType == 1 || calcType == 0) actorLightCtrl->updateOnAppear(mActorExecuteInfo->mDrawer);
    }
    al::HitSensorKeeper* hitSensorKeeper2 = mHitSensorKeeper;
    if (hitSensorKeeper2) hitSensorKeeper2->update();
    alClippingFunction::addToClippingTarget(this);
    if (mActorExecuteInfo) {
        alActorSystemFunction::addToExecutorMovement(this);
        if (!mFlags.mIsHideModel && mActorExecuteInfo->mDrawer) alActorSystemFunction::addToExecutorDraw(this);
    }
    if (getAudioKeeper()) getAudioKeeper()->validate();
    if (mShadowKeeper && !mFlags.mIsHideModel && !mFlags.mIsHideShadow) al::validateShadow(this);
    al::SubActorKeeper* subActorKeeper = mSubActorKeeper;
    if (!subActorKeeper) return;
    alSubActorFunction::trySyncAlive(subActorKeeper);
}

void al::LiveActor::kill()
{
    makeActorDead();
}

bool al::trySyncStageSwitchAppear(al::LiveActor* actor)
{
    al::FunctorBase offFunctor;
    al::FunctorBase onFunctor;
    copy<2>(&offFunctor.mFunction, (void*)&data_003A9828);
    field<s32>(&offFunctor, 0x0) = (s32)data_003D5EAC;
    offFunctor.mObject = actor;
    copy<2>(&onFunctor.mFunction, (void*)&data_003A9820);
    field<s32>(&onFunctor, 0x0) = (s32)data_003D5EAC;
    onFunctor.mObject = actor;
    bool isListening = al::listenStageSwitchOnOffAppear(actor ? &((al::IUseStageSwitch&)*actor) : NULL, onFunctor, offFunctor);
    if (!isListening) {
        actor->makeActorAppeared();
        return false;
    }
    actor->makeActorDead();
    return true;
}

void al::setClippingInfo(al::LiveActor* actor, sead::Vector3f* transPtr, f32 radius)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mClippingDirector->mActorHolder->setClippingInfo(actor, transPtr, radius);
}

void al::calcKeyMoveClippingInfo(sead::Vector3f* center, f32* radius, al::KeyPoseKeeper* keeper, f32 margin)
{
    f32 y;
    f32 z;
    s32 i = 0;
    f32 x = 3.40282347e38f;
    f32 x2 = -3.40282347e38f;
    s32 keyPoseNum = keeper->mKeyPoseNum;
    f32 x3 = x;
    f32 x4 = x;
    f32 x5 = x2;
    f32 x6 = x2;
    if (keyPoseNum > 0) {
        do {
            sead::Vector3f* vector3f = &keeper->getKeyPose(i)->mTrans;
            i++;
            f32 x7 = vector3f->x;
            if (x > x7) x = x7;
            y = vector3f->y;
            if (x3 > y) x3 = y;
            z = vector3f->z;
            if (x4 > z) x4 = z;
            f32 x8 = vector3f->x;
            if (!(x2 > x8)) x2 = x8;
            f32 y2 = vector3f->y;
            if (!(x5 > y2)) x5 = y2;
            f32 z2 = vector3f->z;
            if (!(x6 > z2)) x6 = z2;
        } while (i < keyPoseNum);
    }
    center->x = (x + x2) * 0.5f;
    center->y = (x3 + x5) * 0.5f;
    center->z = (x4 + x6) * 0.5f;
    *radius = margin + __builtin_sqrtf((x2 - x) * (x2 - x) + (x5 - x3) * (x5 - x3) + (x6 - x4) * (x6 - x4)) * 0.5f;
}

al::KeyPoseKeeper* al::createKeyPoseKeeper(const al::ActorInitInfo& info)
{
    al::KeyPoseKeeper* keyPoseKeeper;
    keyPoseKeeper = new al::KeyPoseKeeper();
    (keyPoseKeeper)->init(info);
    return keyPoseKeeper;
}

al::LiveActor::LiveActor(const char* actorName)
{
    mActorName = actorName;
    mPoseKeeper = NULL;
    mActorExecuteInfo = NULL;
    mActorActionKeeper = NULL;
    mCollider = NULL;
    mCollisionParts = NULL;
    mModelKeeper = NULL;
    mNerveKeeper = NULL;
    mHitSensorKeeper = NULL;
    mEffectKeeper = NULL;
    mAudioKeeper = NULL;
    mStageSwitchKeeper = NULL;
    mRailKeeper = NULL;
    mShadowKeeper = NULL;
    mActorLightCtrl = NULL;
    mActorMaterialCtrl = NULL;
    mSubActorKeeper = NULL;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::LiveActorGroup* allActors = liveActorKit->mAllActors;
    allActors->registerActor(this);
}

void al::LiveActor::appear()
{
    makeActorAppeared();
}

void al::initActorWithArchiveName(al::LiveActor* actor, const al::ActorInitInfo& info, const sead::SafeString& archiveName, const char* suffix)
{
    sead::FormatFixedSafeString<256> string("ObjectData/%s", archiveName.cstr());
    al::initActorByInitActorFile(actor, info, archiveName.cstr(), string, suffix);
}

void al::initActorPoseTQSV(al::LiveActor* actor)
{
    al::ActorPoseKeeperTQSV* poseKeeper = new al::ActorPoseKeeperTQSV();
    actor->initPoseKeeper((al::ActorPoseKeeperBase*)poseKeeper);
}

nw::gfx::SkeletonUpdater* nw::gfx::SkeletonUpdater::create(s32 unused, nw::os::IAllocator* allocator)
{
    s32 v = vcall<s32>(allocator, 0x8, 8, 4);
    if (v != 0) {
        field<s32>(v, 0x0) = (s32)data_003D8294;
        field<s32>(v, 0x4) = (s32)allocator;
    }
    return (nw::gfx::SkeletonUpdater*)v;
}

s32 al::getMatAnimNum(S_001C34A0_* resModel)
{
    s32 animRes;
    s32 animNum = 0;
    s32 zero_ = animNum;
    s32 resIndex = animNum;
    for (;;) {
        S_001C34A0__98_0* s_001C34A0__98_0 = resModel->unk98->unk0;
        if (s_001C34A0__98_0->unk6C <= resIndex) break;
        s32 dictOffset = field<s32>(s_001C34A0__98_0, 0x70);
        s32 dict = (s32)(dictOffset != 0 ? (u8*)s_001C34A0__98_0 + dictOffset + 0x70 : (u8*)(void*)zero_);
        if (dict == 0) {
            animRes = 0;
        } else {
            s32 node = dict + (resIndex << 4);
            s32 animOffset = field<s32>(node, 0x28);
            animRes = animOffset != 0 ? animOffset + node + 0x28 : zero_;
        }
        const char* name = (const char*)(animRes + 8);
        s32 nameOffset = field<s32>(animRes, 0x8);
        if (nameOffset != 0) name = &name[nameOffset];
        if (nameOffset == 0) name = (const char*)zero_;
        bool isMcl = al::isEqualSubString(name, ".cmcla");
        if (!isMcl) {
            s32 nameOffset2 = field<s32>(animRes, 0x8);
            const char* name2 = (const char*)(animRes + 8);
            if (nameOffset2 != 0) name2 = &name2[nameOffset2];
            if (nameOffset2 == 0) name2 = (const char*)zero_;
            bool isMtp = al::isEqualSubString(name2, ".cmtpa");
            if (!isMtp) {
                s32 nameOffset3 = field<s32>(animRes, 0x8);
                bool isMts = al::isEqualSubString(nameOffset3 != 0 ? (const char*)(nameOffset3 + animRes + 8) : (const char*)zero_, ".cmtsa");
                if (!isMts) animNum++;
            }
        }
        resIndex++;
    }
    return animNum;
}

void func_002D5AD0(S_002D5AD0* a0, sead::Matrix34f* a1)
{
    sead::Matrix34f matrix3;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    f32 m;
    f32 m2;
    f32 m3;
    s32 v16;
    S_002D5AD0_8* s_002D5AD0_8 = a0->unk8;
    s32 v2 = vcall<s32>(a0, 0xC);
    s32 v4 = vcall<s32>(a0, 0x14);
    s32 v5 = 0;
    s32 v6 = 0;
    f32 x9 = -a1->m[0][3];
    f32 x10 = -a1->m[1][3];
    f32 x11 = -a1->m[2][3];
    s32 v7 = vcall<s32>(a0, 0x1C);
    sead::Matrix34f* matrix34f = (sead::Matrix34f*)field<s32>(v7, 0x4);
    s32 v9 = field<s32>(v7, 0x8);
    while ((u32)v9 != (u32)(s32)matrix34f) {
        if ((field<s32>(field<s32>(v2, 0x4), v5 * 64 + 0x3C) & 0x1001) != 0) {
            s32 v10 = field<s32>(s_002D5AD0_8, 0x1C);
            s32 v11 = (s32)(v10 != 0 ? (u8*)s_002D5AD0_8 + v10 + 0x1C : NULL);
            s32 v12 = v11;
            s32 v13 = 0;
            if (v12 != v13) {
                s32 v14 = v11 + (v5 << 4);
                s32 v15 = field<s32>(v14, 0x28);
                v12 = v15;
                v13 = 0;
                if (v12 != v13) {
                    v16 = v15 + v14 + 0x28;
                    goto L38;
                }
            }
            v16 = 0;
        L38:;
            s32 v18 = (u8)field<s32>(v16, 0xD4);
            s32 v17 = ((u32)v12 >= (u32)v13);
            s32 v19 = v18;
            if (v19 != 0) {
                if (v6 == 0) {
                    invertMatrix(&matrix2, a1);
                    v6 = 1;
                }
                nw::gfx::CalculatedTransform* calculatedTransform = (nw::gfx::CalculatedTransform*)(field<s32>(v4, 0x4) + (v5 << 6));
                s32 v21 = field<s32>(v2, 0x4) + (v5 << 6);
                switch (v18) {
                case 1:
                    nw::gfx::calcWorldBillboardMatrix(matrix34f, calculatedTransform, true, matrix2.m[0][2], matrix2.m[1][2], matrix2.m[2][2]);
                    break;
                case 2:
                    nw::gfx::calcWorldBillboardMatrix(matrix34f, calculatedTransform, true, x9 - calculatedTransform->mMtx.m[0][3], x10 - calculatedTransform->mMtx.m[1][3], x11 - calculatedTransform->mMtx.m[2][3]);
                    break;
                case 3:
                    vector3.x = 0.0f;
                    vector3.y = 0.0f;
                    vector3.z = 1.0f;
                    nw::gfx::calcScreenBillboardMatrix(matrix34f, calculatedTransform, &matrix2, &vector3, field<f32>(v21, 0x4), field<f32>(v21, 0x14), field<f32>(v21, 0x24));
                    break;
                case 4:
                    m = calculatedTransform->mMtx.m[1][3];
                    m2 = calculatedTransform->mMtx.m[0][3];
                    m3 = calculatedTransform->mMtx.m[2][3];
                    vector2.x = -(a1->m[0][1] * m + a1->m[0][2] * m3 + (a1->m[0][3] + a1->m[0][0] * m2));
                    vector2.y = -(a1->m[1][1] * m + a1->m[1][2] * m3 + (a1->m[1][3] + a1->m[1][0] * m2));
                    vector2.z = -(a1->m[2][1] * m + a1->m[2][2] * m3 + (a1->m[2][3] + a1->m[2][0] * m2));
                    vector.x = 0.0f;
                    vector.y = 0.0f;
                    vector.z = 1.0f;
                    nw::eft::normalizeOr(&vector2, &vector2, &vector);
                    nw::gfx::calcScreenBillboardMatrix(matrix34f, calculatedTransform, &matrix2, &vector2, field<f32>(v21, 0x4), field<f32>(v21, 0x14), field<f32>(v21, 0x24));
                    break;
                case 5:
                    nw::gfx::calcWorldBillboardMatrix(matrix34f, calculatedTransform, false, matrix2.m[0][2], matrix2.m[1][2], matrix2.m[2][2]);
                    break;
                case 6:
                    nw::gfx::calcWorldBillboardMatrix(matrix34f, calculatedTransform, false, x9 - calculatedTransform->mMtx.m[0][3], x10 - calculatedTransform->mMtx.m[1][3], x11 - calculatedTransform->mMtx.m[2][3]);
                    break;
                case 0: default:
                    break;
                }
                s32 v35 = calculatedTransform->mFlags & 0x200;
                v17 = (u32)v35 >> 8 & 1;
                v19 = (u32)v35 >> 9;
                if (v19 == 0) {
                    nn::math::MTX34MultScale(&matrix, &calculatedTransform->mMtx, (sead::Vector3f*)(v21 + 0x30));
                    f32 m4 = matrix.m[1][0];
                    f32 m5 = matrix.m[1][1];
                    f32 m6 = matrix.m[1][2];
                    f32 m7 = matrix.m[0][0];
                    f32 m8 = matrix.m[0][1];
                    f32 m9 = matrix.m[0][2];
                    f32 m10 = matrix.m[2][0];
                    f32 m11 = matrix.m[2][1];
                    f32 m12 = matrix.m[2][2];
                    matrix3.m[0][0] = __builtin_sqrtf(m7 * m7 + m4 * m4 + m10 * m10);
                    matrix3.m[0][1] = 0.0f;
                    matrix3.m[0][2] = 0.0f;
                    matrix3.m[0][3] = 0.0f;
                    matrix3.m[1][0] = 0.0f;
                    matrix3.m[1][1] = __builtin_sqrtf(m8 * m8 + m5 * m5 + m11 * m11);
                    matrix3.m[1][2] = 0.0f;
                    matrix3.m[1][3] = 0.0f;
                    matrix3.m[2][0] = 0.0f;
                    matrix3.m[2][1] = 0.0f;
                    matrix3.m[2][2] = __builtin_sqrtf(m9 * m9 + m6 * m6 + m12 * m12);
                    matrix3.m[2][3] = 0.0f;
                    nn::math::MTX33Mult(matrix34f, matrix34f, &matrix3);
                }
            }
            if ((0x240 & ~field<s32>(v16, 0x4)) == 0) {
                s32 v37 = vcall<s32>(a0, 0x24);
                nn::math::MTX34Mult((sead::Matrix34f*)(field<s32>(v37, 0x4) + v5 * 0x30), matrix34f, (sead::Matrix34f*)(v16 + 0xA4));
            }
        }
        matrix34f = (sead::Matrix34f*)((u8*)matrix34f + 0x30);
        v5++;
    }
}

bool sead::FileDevice::tryGetFileSize(u32* size, const sead::SafeString& path)
{
    if (!mPermission || !size) return false;
    return doGetFileSize_(size, path);
}

s32 al::ModelCtr::getGfxResource()
{
    return (s32)mResource->mGraphicsFile;
}

s32 al::LiveActor::func_00327AB8()
{
    return 1;
}

bool al::RailKeeper::isExistRail()
{
    s32 rail = (s32)mRail;
    if (rail != 0) rail = 1;
    return rail;
}

al::KeyPose* al::KeyPoseKeeper::getKeyPose(s32 index)
{
    return &mKeyPoses[index];
}

void al::SphereHitInfo::calcFixVector(sead::Vector3f* fixVector, sead::Vector3f* fixNormal)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f* x;
    f32 y;
    f32 z;
    if (mHitLocation != 1) {
        vector2.setSub(mSpherePosition, mHitPosition);
        al::normalizeOrZero(&vector2);
        vector.setMul(mTriangle.mNormals[0], mDepth);
        f32 x16 = mTriangle.mNormals[0].x;
        f32 y2 = mTriangle.mNormals[0].y;
        f32 z2 = mTriangle.mNormals[0].z;
        fixVector->setMul(vector2, vector.x * vector2.x + vector.y * vector2.y + vector.z * vector2.z);
        fixNormal->setMul(vector2, x16 * vector2.x + y2 * vector2.y + z2 * vector2.z);
        return;
    }
    x = fixVector;
    x->setMul(mTriangle.mNormals[0], mDepth);
    if (fixNormal) {
        x = (sead::Vector3f*)bits(mTriangle.mNormals[0].x);
        y = mTriangle.mNormals[0].y;
        z = mTriangle.mNormals[0].z;
        fixNormal->x = flt((s32)x);
        fixNormal->y = y;
        fixNormal->z = z;
    }
}

f32 al::ActionAnimCtrl::getActionFrame()
{
    al::ActionAnimInfo* currentInfo = mCurrentInfo;
    al::LiveActor* actor = mActor;
    if (!currentInfo) return al::getAnimFrame(actor, cActionAnimType_None);
    return al::getAnimFrame(actor, currentInfo->mActionAnimType);
}

void al::Triangle::calcForceMovePower(sead::Vector3f* power, const sead::Vector3f& position)
{
    sead::Vector3f vector;
    al::CollisionParts* collisionParts = mCollisionParts;
    transformVector(&vector, &collisionParts->mPrevBaseInvMtx, (sead::Vector3f*)&position);
    transformVector(&vector, &collisionParts->mBaseMtx, &vector);
    power->setSub(vector, position);
}

al::HitSensor* al::HitSensorKeeper::getSensor(s32 index)
{
    return mSensors[index];
}

f32* al::ActorParamHolder::getParamF32(const char* name)
{
    s32* value;
    al::ActorParamInfo* actorParamInfo;
    s32 i = 0;
    if (mParamNum > 0) {
        for (;;) {
            actorParamInfo = &mParams[i];
            if (al::isEqualString(actorParamInfo->mName, name)) break;
            i++;
            if (mParamNum <= i) goto L18;
        }
        if (actorParamInfo) {
            value = &actorParamInfo->mValue;
            return (f32*)value;
        }
    }
L18:;
    value = (s32*)data_003AE9E4;
    return (f32*)value;
}

s32* al::ActorParamHolder::getParamS32(const char* name)
{
    s32* value;
    al::ActorParamInfo* actorParamInfo;
    s32 i = 0;
    if (mParamNum > 0) {
        for (;;) {
            actorParamInfo = &mParams[i];
            if (al::isEqualString(actorParamInfo->mName, name)) break;
            i++;
            if (mParamNum <= i) goto L18;
        }
        if (actorParamInfo) {
            value = &actorParamInfo->mValue;
            return value;
        }
    }
L18:;
    value = (s32*)data_003AE9E0;
    return value;
}

void al::ShadowMaskBase::calcShadowScale(sead::Vector3f* scale)
{
    *scale = mSize;
    multiplyComponents(scale, scale, &mSizeRate);
    sead::Vector3f* scalePtr = mScalePtr;
    if (!scalePtr) return;
    multiplyComponents(scale, scale, scalePtr);
}

al::MapSoundCode* al::SoundUserInfo::tryFindMapSoundCode(const sead::SafeString& codeName)
{
    al::MapSoundCode* mapSoundCode;
    s32 i = 0;
    for (;;) {
        sead::PtrArray<al::MapSoundCode>* mapSoundCodes = mMapSoundCodes;
        if (mapSoundCodes->mPtrNum <= i) return NULL;
        mapSoundCode = mapSoundCodes->unsafeAt(i);
        if (al::isEqualString(sead::SafeString(mapSoundCode->mName), codeName)) break;
        i++;
    }
    return mapSoundCode;
}

void al::ShadowVolume::calcShadowDirection(sead::Vector3f* direction, const sead::Vector3f& position)
{
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    sead::Matrix34f* baseMtx = getBaseMtx();
    vector4.x = baseMtx->m[0][1];
    vector4.y = baseMtx->m[1][1];
    vector4.z = baseMtx->m[2][1];
    al::normalizeOrZero(&vector4);
    vector5.x = 0.0f;
    vector5.y = 0.0f;
    vector5.z = 0.0f;
    calcShadowScale(&vector5);
    vector3.x = baseMtx->m[0][3];
    vector3.y = baseMtx->m[1][3];
    vector3.z = baseMtx->m[2][3];
    f32 x9 = -vector4.y;
    f32 x10 = -vector4.z;
    vector2.x = -vector4.x;
    vector2.y = x9;
    vector2.z = x10;
    vector.setMul(vector2, vector5.y);
    vector6 = vector;
    vector3.setAdd(vector3, vector6);
    vector7.setSub(vector3, position);
    f32 x22 = vector7.x;
    y = vector7.y;
    z = vector7.z;
    vector6.x = x22;
    vector6.y = y;
    vector6.z = z;
    direction->x = x22;
    direction->y = y;
    direction->z = z;
    al::normalizeOrZero(direction);
}

al::SoundActionInfo* al::SeActionHolder::getActionInfo(s32 index)
{
    return mActionInfos.unsafeAt(index);
}

sead::PtrArrayImpl* al::SeActionHolder::getActionInfos()
{
    return (sead::PtrArrayImpl*)&mUserInfo->mEmitterInfos;
}

al::MapSoundCode* al::SeActionHolder::tryFindMapSoundCode(const char* codeName)
{
    return mUserInfo->tryFindMapSoundCode(codeName);
}

bool al::SeActionHolder::isExistMapSoundCode()
{
    s32 mapSoundCodes = (s32)mUserInfo->mMapSoundCodes;
    if (mapSoundCodes != 0) mapSoundCodes = 1;
    return mapSoundCodes;
}

bool al::Effect::isExistLoopResource()
{
    s32 emitterNum = mEmitterNum;
    s32 i = 0;
    if (emitterNum > 0) {
        al::EffectEmitter** emitters = mEmitters;
        for (;;) {
            al::EffectResourceInfo* resourceInfo = emitters[i]->mResourceInfo;
            if (resourceInfo->mIsInfiniteEmission || resourceInfo->mIsInfiniteLife) break;
            i++;
            if (emitterNum <= i) return false;
        }
        return true;
    }
    return false;
}

bool al::Triangle::isHostMoved()
{
    return mCollisionParts->mFramesSinceMoved == 0 ? 1 : 0;
}

bool al::ByamlIter::tryConvertInt(s32* value, al::ByamlData* data)
{
    s32 isInt;
    if (data->mType == 0xD1) {
        *value = data->mValue;
        isInt = 1;
    } else {
        isInt = 0;
    }
    return isInt;
}

bool al::ByamlIter::getByamlDataAndKeyName(al::ByamlData* data, const char**key, s32 index)
{
    al::ByamlHashIter dictionary;
    al::ByamlStringTableIter stringTable;
    u8* containerData = mRootNode;
    if (containerData && *containerData == 0xC1) {
        dictionary.mData = (u32*)containerData;
        al::ByamlHashPair* pair = dictionary.getPairByIndex(index);
        if (pair) {
            data->mType = pair->mKeyAndType >> 0x18;
            data->mValue = pair->mValue;
            al::ByamlHeader* header = mHeader;
            stringTable.mTable = (u32*)((u8*)header + header->mKeyTableOffset);
            *key = stringTable.getString(pair->mKeyAndType & 0xFFFFFF);
            return true;
        }
    }
    return false;
}

sead::Matrix34f* al::LiveActor::getBaseMtx()
{
    al::ModelKeeper* modelKeeper = mModelKeeper;
    if (!modelKeeper) return (sead::Matrix34f*)modelKeeper;
    return modelKeeper->mModelCtr->getBaseMtxPtr();
}

al::NerveKeeper* al::LiveActor::getNerveKeeper()
{
    return mNerveKeeper;
}

al::AudioKeeper* al::LiveActor::getAudioKeeper()
{
    return mAudioKeeper;
}

al::EffectKeeper* al::LiveActor::getEffectKeeper()
{
    return mEffectKeeper;
}

f32 func_0036E6F8()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CameraDirector);
    return field<f32>(field<s32>(iSceneObj, 0x10), 0x2B8);
}

f32 al::modf(f32 x, f32 y)
{
    return fmodF(x, y);
}
