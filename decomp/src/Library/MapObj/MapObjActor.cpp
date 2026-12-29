#include "Library/MapObj/MapObjActor.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/BunbunAndPunpunTagObjUpdateBattle.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Demo/DemoActor.hpp"
#include "Demo/DemoCamera.hpp"
#include "Demo/DemoPlayer.hpp"
#include "Demo/DemoPoleGoal.hpp"
#include "Demo/DemoSceneObj.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Demo/DemoSwitch.hpp"
#include "Enemy/BombHei.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/Bug.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KillerGenerator.hpp"
#include "Enemy/KillerGeneratorParts.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/TeresaParts.hpp"
#include "Enemy/Wanwan.hpp"
#include "Enemy/WooGanSand.hpp"
#include "Item/AssistItem.hpp"
#include "Item/AssistItemPool.hpp"
#include "Item/BoomerangFlower.hpp"
#include "Item/BoomerangFlowerPool.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/CoinPopUp.hpp"
#include "Item/CoinPopUpParts.hpp"
#include "Item/Collider.hpp"
#include "Item/CountUpCoin.hpp"
#include "Item/CountUpTimerPool.hpp"
#include "Item/FireFlower.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Item/ItemCountUpTimer.hpp"
#include "Item/ItemDirectorInit.hpp"
#include "Item/ItemPoolEntry.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Item/ItemStateScale.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Item/ItemType.hpp"
#include "Item/KickKoura.hpp"
#include "Item/KinokoOneUp.hpp"
#include "Item/KinokoOneUpFast.hpp"
#include "Item/KinokoPoison.hpp"
#include "Item/KinokoSuper.hpp"
#include "Item/KinokoSuperFast.hpp"
#include "Item/KinokoSuperFastPool.hpp"
#include "Item/KinokoSuperPool.hpp"
#include "Item/LifeTimer.hpp"
#include "Item/PatapataWing.hpp"
#include "Item/PatapataWingPool.hpp"
#include "Item/PoisonPool.hpp"
#include "Item/SuperLeaf.hpp"
#include "Item/SuperLeafPool.hpp"
#include "Item/SuperLeafSpecial.hpp"
#include "Item/SuperLeafSpecialPool.hpp"
#include "Item/SuperStar.hpp"
#include "Item/SuperStarPool.hpp"
#include "Layout/ActionSeCtrl.hpp"
#include "Layout/CourseSelectLayoutUpdate.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/GuideView3DEnable.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/OneUpLayoutStart.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Action/ActionAnimCtrlPlayingAction.hpp"
#include "Library/Action/ActionAnimDataInfoTypes.hpp"
#include "Library/Anim/AnimResourceInit.hpp"
#include "Library/Animation/AnimInterpTableStart.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Area/SwitchKeepOnAreaGroup.hpp"
#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/Camera/CameraLookDir.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Camera/CameraTicketInit.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Clipping/ClippingActorInfoIsGroup.hpp"
#include "Library/Clipping/ClippingActorInfoList.hpp"
#include "Library/Clipping/ClippingDirector.hpp"
#include "Library/Clipping/ClippingFarClipFlag.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Collision/ArrowHitInfo.hpp"
#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Collision/CollisionPartsKeeperOctree.hpp"
#include "Library/Collision/CollisionStrikeSphere.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitSensorDirector.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/HitSensor/SensorPlayerOnly.hpp"
#include "Library/Joint/JointLocalAxisRotator.hpp"
#include "Library/Joint/JointLocalTransController.hpp"
#include "Library/Joint/JointLocalTransControllerDelegate.hpp"
#include "Library/Joint/JointLookAtAppend.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorHitReactionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/AlActorParamInfo.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/LiveActor/SubActorInfo.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/MapObj/Segment.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/QuatLocalAxis.hpp"
#include "Library/Math/QuatRotateX.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Memory/CourseSelectResourceHeap.hpp"
#include "Library/Model/AnimPlayerMat.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Model/JointControllerCallback.hpp"
#include "Library/Nerve/CoinPopUpNrvPopUp.hpp"
#include "Library/Nerve/CountUpCoinNrvCountUp.hpp"
#include "Library/Nerve/CountUpCoinNrvDelay.hpp"
#include "Library/Nerve/CounterCoinNrvFlash.hpp"
#include "Library/Nerve/CounterMarioNrvFlash.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/KinokoOneUpNrvPopUpFront.hpp"
#include "Library/Nerve/KinokoPoisonNrvPopUpFront.hpp"
#include "Library/Nerve/KinokoSuperNrvPopUpFront.hpp"
#include "Library/Nerve/NerveAction.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/RotateMapPartsNrvRotate.hpp"
#include "Library/Nerve/SnowCoverNrvBreak.hpp"
#include "Library/Nerve/SnowCoverNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Nw/AnimInterpolator.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/MathTransform.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/SkeletalModel.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/SoundPlayer.hpp"
#include "Library/Nw/TransformAnimEvaluator.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementStringArg.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Placement/ShapeModelNo.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Rail/RailSectionCalc.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/FileLoaderIsExist.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/SafeString.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeStop.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Library/Sound/SoundPlayerHandle.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchDirector.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Library/Stage/StageSwitchListener.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/FireBar.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "MapObj/PresentBox.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RestartObj.hpp"
#include "MapObj/SnowCover.hpp"
#include "MapObj/SwitchOnAreaGroup.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerFireBallExeMove.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileCoin.hpp"
#include "Save/GameDataFileCollectCoin.hpp"
#include "Save/MysteryBoxReceived.hpp"
#include "Scene/CourseMiniature.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Application.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"
#include "Util/StringFind.hpp"

void* constructArray(void*, void*, s32, s32);
extern s32 data_003A9824;
extern s32 data_003A9838;
extern s32 data_003A983C;
extern f32 data_003A9850;
extern f32 data_003A9854;
extern u8 data_003A9868[];
extern u8 data_003AE8A4[];
extern u8 data_003AE9F0[];
extern u8 data_003D47CC[];
extern u8 data_003D4834[];
extern u8 data_003D4840[];
extern u8 data_003D4854[];
extern u8 data_003D93AC[];
extern u8 data_003D93C4[];
extern const char* data_003F0340;

void rp::initItem(al::LiveActor* actor, const al::ActorInitInfo& info, ItemType itemType)
{
    const char* actorName2;
    const char* actorName3;
    const char* actorName4;
    const char* actorName5;
    const char* actorName6;
    const char* actorName7;
    const char* actorName8;
    const char* actorName10;
    const char* actorName11;
    const char* actorName12;
    const char* actorName13;
    const char* actorName14;
    const char* actorName15;
    const char* actorName16;
    const char* actorName17;
    al::ISceneObj* iSceneObj7;
    s32 kickKouraPool;
    KickKoura* kickKoura_;
    al::ISceneObj* iSceneObj;
    al::ISceneObj* iSceneObj3;
    al::ISceneObj* iSceneObj4;
    al::ISceneObj* iSceneObj5;
    al::ISceneObj* iSceneObj2;
    const char* actorName;
    al::ISceneObj* iSceneObj6;
    switch (itemType) {
    case cItemType_Coin: case cItemType_Coin10: case cItemType_CoinInfinity:
        iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
        ((ItemDirector*)iSceneObj)->registerCountUpCoin(actor, actor->mActorName, 1, info);
        break;
    case cItemType_CoinRandom10: case cItemType_PopCoin10: case cItemType_PopCoinRandom5:
        iSceneObj2 = al::getSceneObj(cSceneObjId_ItemDirector);
        ((ItemDirector*)iSceneObj2)->registerPopCoin(actor, actor->mActorName, 0xA, info);
        return;
    case cItemType_PopCoin:
        iSceneObj3 = al::getSceneObj(cSceneObjId_ItemDirector);
        ((ItemDirector*)iSceneObj3)->registerPopCoin(actor, actor->mActorName, 1, info);
        return;
    case cItemType_PopCoin3:
        iSceneObj4 = al::getSceneObj(cSceneObjId_ItemDirector);
        ((ItemDirector*)iSceneObj4)->registerPopCoin(actor, actor->mActorName, 3, info);
        return;
    case cItemType_PopCoin5: case cItemType_PopCoin5High:
        iSceneObj5 = al::getSceneObj(cSceneObjId_ItemDirector);
        ((ItemDirector*)iSceneObj5)->registerPopCoin(actor, actor->mActorName, 5, info);
        return;
    case cItemType_OneUp:
        actorName = actor->mActorName;
        iSceneObj6 = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj6, 0x52) == 0) {
            ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerOneUp(actor, actorName, 1, info);
            return;
        }
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerOneUp(actor, actorName, 2, info);
        return;
    case cItemType_OneUpFast:
        actorName2 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerOneUpFast(actor, actorName2, info);
        return;
    case cItemType_KinokoSuper:
        actorName3 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerKinokoSuper(actor, actorName3, info);
        return;
    case cItemType_KinokoSuperFast:
        actorName4 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerKinokoSuperFast(actor, actorName4, info);
        return;
    case cItemType_FireFlower:
        actorName5 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerFireFlower(actor, actorName5, info);
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerKinokoSuper(actor, actorName5, info);
        return;
    case cItemType_FireFlowerForce:
        actorName6 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerFireFlower(actor, actorName6, info);
        return;
    case cItemType_SuperLeaf:
        actorName7 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperLeaf(actor, actorName7, info);
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperLeafSpecial(actor, actorName7, info);
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerKinokoSuper(actor, actorName7, info);
        return;
    case cItemType_SuperLeafForce:
        actorName8 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperLeafSpecial(actor, actorName8, info);
        goto LBA;
    case cItemType_SuperLeafNormal:
        goto LBA;
    case cItemType_SuperLeafSpecial:
        actorName10 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperLeafSpecial(actor, actorName10, info);
        return;
    case cItemType_BoomerangFlower:
        actorName11 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerBoomerangFlower(actor, actorName11, info);
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerKinokoSuper(actor, actorName11, info);
        return;
    case cItemType_BoomerangFlowerForce:
        actorName12 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerBoomerangFlower(actor, actorName12, info);
        return;
    case cItemType_SuperStar:
        actorName13 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperStar(actor, actorName13, info);
        return;
    case cItemType_Poison:
        actorName14 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerPoison(actor, actorName14, info);
        return;
    case cItemType_PatapataWing:
        actorName15 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerPatapataWing(actor, actorName15, info);
        return;
    case cItemType_AssistItem:
        actorName16 = actor->mActorName;
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerAssistItem(actor, actorName16, info);
        return;
    case cItemType_KickKoura:
        actorName17 = actor->mActorName;
        iSceneObj7 = al::getSceneObj(cSceneObjId_ItemDirector);
        kickKouraPool = field<s32>(iSceneObj7, 0x48);
        if (field<s32>(kickKouraPool, 0x0) == 0) {
            s32 itemNum = field<s32>(kickKouraPool, 0x4);
            for (s32 i = 0; i < itemNum; i++) {
                kickKoura_ = new KickKoura(*(sead::SafeString*)(kickKouraPool + 0xA2C));
                al::initActorNoPlacementInfo((al::LiveActor*)kickKoura_, info);
                al::invalidateFarClipping((al::LiveActor*)kickKoura_);
                vcall<void>(kickKoura_, 0x18);
                s32 itemCount = field<s32>(kickKouraPool, 0x0);
                if (itemCount < field<s32>(kickKouraPool, 0x4)) {
                    field<s32>(field<s32>(kickKouraPool, 0x8), itemCount * 4) = (s32)kickKoura_;
                    field<s32>(kickKouraPool, 0x0)++;
                }
            }
        }
        if (field<s32>(kickKouraPool, 0x1C) > field<s32>(kickKouraPool, 0x18)) {
            s32 entry = field<s32>(kickKouraPool, 0x24);
            if (entry != 0) {
                field<s32>(kickKouraPool, 0x24) = field<s32>(entry, 0x0);
                field<s32>(entry, 0x0) = (s32)actor;
                field<s32>(entry, 0x4) = (s32)actorName17;
                field<s32>(entry, 0x8) = 1;
                field<s32>(entry, 0xC) = 0;
            }
            s32 entryCount = field<s32>(kickKouraPool, 0x18);
            if (entryCount < field<s32>(kickKouraPool, 0x1C)) {
                field<s32>(field<s32>(kickKouraPool, 0x20), entryCount * 4) = entry;
                field<s32>(kickKouraPool, 0x18)++;
            }
        }
        return;
    case cItemType_None: case cItemType_PoisonFast: case cItemType_Propeller: default:
        break;
    }
    return;
LBA:;
    const char* actorName9 = actor->mActorName;
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperLeaf(actor, actorName9, info);
}

void rp::initItemSuperStar(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* actorName = actor->mActorName;
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperStar(actor, actorName, info);
}

void ItemDirector::registerSuperStar(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    SuperStar* item;
    SuperStarPool* superStarPool = mSuperStarPool;
    s32 createNum = mCreateNum;
    if (superStarPool->mItemNum == 0) {
        if (createNum == -1) createNum = superStarPool->mMaxItemNum;
        for (s32 i = 0; i < createNum; i++) {
            item = new SuperStar(superStarPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)item, info);
            al::invalidateFarClipping((al::LiveActor*)item);
            vcall<void>(item, 0x18);
            s32 itemNum = superStarPool->mItemNum;
            if (itemNum < superStarPool->mMaxItemNum) {
                superStarPool->mItems[itemNum] = item;
                superStarPool->mItemNum++;
            }
        }
    }
    if (superStarPool->mMaxEntryNum > superStarPool->mEntryNum) {
        ItemPoolEntry* freeEntry = superStarPool->mFreeEntry;
        if (freeEntry) {
            superStarPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = 1;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = superStarPool->mEntryNum;
        if (entryNum < superStarPool->mMaxEntryNum) {
            superStarPool->mEntries[entryNum] = freeEntry;
            superStarPool->mEntryNum++;
        }
    }
}

void ItemDirector::registerAssistItem(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    AssistItem* p2;
    AssistItemPool* assistItemPool = mAssistItemPool;
    if (assistItemPool->mItemNum == 0) {
        s32 maxItemNum = assistItemPool->mMaxItemNum;
        for (s32 i = 0; i < maxItemNum; i++) {
            p2 = new AssistItem(assistItemPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)p2, info);
            al::invalidateFarClipping((al::LiveActor*)p2);
            vcall<void>(p2, 0x18);
            s32 itemNum = assistItemPool->mItemNum;
            if (itemNum < assistItemPool->mMaxItemNum) {
                assistItemPool->mItems[itemNum] = p2;
                assistItemPool->mItemNum++;
            }
        }
    }
    if (assistItemPool->mMaxEntryNum > assistItemPool->mEntryNum) {
        ItemPoolEntry* freeEntry = assistItemPool->mFreeEntry;
        if (freeEntry) {
            assistItemPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = 1;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = assistItemPool->mEntryNum;
        if (entryNum < assistItemPool->mMaxEntryNum) {
            assistItemPool->mEntries[entryNum] = freeEntry;
            assistItemPool->mEntryNum++;
        }
    }
}

void rp::initItemPoison(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* actorName = actor->mActorName;
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerPoison(actor, actorName, info);
}

void ItemDirector::registerPoison(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    KinokoPoison* item;
    PoisonPool* poisonPool = mPoisonPool;
    if (poisonPool->mItemNum == 0) {
        s32 maxItemNum = poisonPool->mMaxItemNum;
        for (s32 i = 0; i < maxItemNum; i++) {
            item = new KinokoPoison(poisonPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)item, info);
            al::invalidateFarClipping((al::LiveActor*)item);
            vcall<void>(item, 0x18);
            s32 itemNum = poisonPool->mItemNum;
            if (itemNum < poisonPool->mMaxItemNum) {
                poisonPool->mItems[itemNum] = item;
                poisonPool->mItemNum++;
            }
        }
    }
    if (poisonPool->mMaxEntryNum > poisonPool->mEntryNum) {
        ItemPoolEntry* freeEntry = poisonPool->mFreeEntry;
        if (freeEntry) {
            poisonPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = 1;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = poisonPool->mEntryNum;
        if (entryNum < poisonPool->mMaxEntryNum) {
            poisonPool->mEntries[entryNum] = freeEntry;
            poisonPool->mEntryNum++;
        }
    }
}

void ItemDirector::registerPatapataWing(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    PatapataWing* p2;
    PatapataWingPool* patapataWingPool = mPatapataWingPool;
    if (patapataWingPool->mItemNum == 0) {
        s32 maxItemNum = patapataWingPool->mMaxItemNum;
        for (s32 i = 0; i < maxItemNum; i++) {
            p2 = new PatapataWing(patapataWingPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)p2, info);
            al::invalidateFarClipping((al::LiveActor*)p2);
            vcall<void>(p2, 0x18);
            s32 itemNum = patapataWingPool->mItemNum;
            if (itemNum < patapataWingPool->mMaxItemNum) {
                patapataWingPool->mItems[itemNum] = p2;
                patapataWingPool->mItemNum++;
            }
        }
    }
    if (patapataWingPool->mMaxEntryNum > patapataWingPool->mEntryNum) {
        ItemPoolEntry* freeEntry = patapataWingPool->mFreeEntry;
        if (freeEntry) {
            patapataWingPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = 1;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = patapataWingPool->mEntryNum;
        if (entryNum < patapataWingPool->mMaxEntryNum) {
            patapataWingPool->mEntries[entryNum] = freeEntry;
            patapataWingPool->mEntryNum++;
        }
    }
}

ItemCountUpTimer* ItemDirector::getCountUpTimer(al::LiveActor* actor)
{
    ItemCountUpTimer* items;
    CountUpTimerPool* countUpTimerPool = mCountUpTimerPool;
    s32 i = 0;
    s32 entryNum = countUpTimerPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? countUpTimerPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3B;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = countUpTimerPool->mEntries[i];
            if (entries) {
                countUpTimerPool->mNextItemIndex = (countUpTimerPool->mNextItemIndex + 1) % countUpTimerPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = countUpTimerPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        ItemCountUpTimer* itemCountUpTimer = (u32)itemNum > (u32)j ? countUpTimerPool->mItems[j] : NULL;
                        itemNum = countUpTimerPool->mItemNum;
                        if (itemCountUpTimer->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L35;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3B;
                    items = countUpTimerPool->mItems[j];
                    return items;
                }
            L35:;
                s32 nextItemIndex = countUpTimerPool->mNextItemIndex;
                if ((u32)countUpTimerPool->mItemNum > (u32)nextItemIndex) {
                    items = countUpTimerPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3B:;
    items = NULL;
    return items;
}

void ItemDirector::registerOneUpFast(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    KinokoOneUpFast* p2;
    OneUpFastPool* oneUpFastPool = mOneUpFastPool;
    if (oneUpFastPool->mItemNum == 0) {
        s32 maxItemNum = oneUpFastPool->mMaxItemNum;
        for (s32 i = 0; i < maxItemNum; i++) {
            p2 = new KinokoOneUpFast(oneUpFastPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)p2, info);
            al::invalidateFarClipping((al::LiveActor*)p2);
            vcall<void>(p2, 0x18);
            s32 itemNum = oneUpFastPool->mItemNum;
            if (itemNum < oneUpFastPool->mMaxItemNum) {
                oneUpFastPool->mItems[itemNum] = p2;
                oneUpFastPool->mItemNum++;
            }
        }
    }
    if (oneUpFastPool->mMaxEntryNum > oneUpFastPool->mEntryNum) {
        ItemPoolEntry* freeEntry = oneUpFastPool->mFreeEntry;
        if (freeEntry) {
            oneUpFastPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = 1;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = oneUpFastPool->mEntryNum;
        if (entryNum < oneUpFastPool->mMaxEntryNum) {
            oneUpFastPool->mEntries[entryNum] = freeEntry;
            oneUpFastPool->mEntryNum++;
        }
    }
}

void ItemDirector::registerKinokoSuperFast(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    KinokoSuperFast* p2;
    KinokoSuperFastPool* kinokoSuperFastPool = mKinokoSuperFastPool;
    if (kinokoSuperFastPool->mItemNum == 0) {
        s32 maxItemNum = kinokoSuperFastPool->mMaxItemNum;
        for (s32 i = 0; i < maxItemNum; i++) {
            p2 = new KinokoSuperFast(kinokoSuperFastPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)p2, info);
            al::invalidateFarClipping((al::LiveActor*)p2);
            vcall<void>(p2, 0x18);
            s32 itemNum = kinokoSuperFastPool->mItemNum;
            if (itemNum < kinokoSuperFastPool->mMaxItemNum) {
                kinokoSuperFastPool->mItems[itemNum] = p2;
                kinokoSuperFastPool->mItemNum++;
            }
        }
    }
    if (kinokoSuperFastPool->mMaxEntryNum > kinokoSuperFastPool->mEntryNum) {
        ItemPoolEntry* freeEntry = kinokoSuperFastPool->mFreeEntry;
        if (freeEntry) {
            kinokoSuperFastPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = 1;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = kinokoSuperFastPool->mEntryNum;
        if (entryNum < kinokoSuperFastPool->mMaxEntryNum) {
            kinokoSuperFastPool->mEntries[entryNum] = freeEntry;
            kinokoSuperFastPool->mEntryNum++;
        }
    }
}

void rp::initItemCountUpTimer(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    ItemCountUpTimer* countUpTimer;
    const char* actorName = actor->mActorName;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    s32 pool = field<s32>(iSceneObj, 0x40);
    if (field<s32>(pool, 0x0) == 0) {
        s32 itemNum = field<s32>(pool, 0x4);
        for (s32 i = 0; i < itemNum; i++) {
            countUpTimer = new ItemCountUpTimer(*(sead::SafeString*)(pool + 0xA28));
            al::initActorNoPlacementInfo((al::LiveActor*)countUpTimer, info);
            al::invalidateFarClipping((al::LiveActor*)countUpTimer);
            vcall<void>(countUpTimer, 0x18);
            s32 itemCount = field<s32>(pool, 0x0);
            if (itemCount < field<s32>(pool, 0x4)) {
                field<s32>(field<s32>(pool, 0x8), itemCount * 4) = (s32)countUpTimer;
                field<s32>(pool, 0x0)++;
            }
        }
    }
    if (field<s32>(pool, 0x18) > field<s32>(pool, 0x14)) {
        s32 entry = field<s32>(pool, 0x20);
        if (entry != 0) {
            field<s32>(pool, 0x20) = field<s32>(entry, 0x0);
            field<s32>(entry, 0x0) = (s32)actor;
            field<s32>(entry, 0x4) = (s32)actorName;
            field<s32>(entry, 0x8) = 1;
            field<s32>(entry, 0xC) = 0;
        }
        s32 entryCount = field<s32>(pool, 0x14);
        if (entryCount < field<s32>(pool, 0x18)) {
            field<s32>(field<s32>(pool, 0x1C), entryCount * 4) = entry;
            field<s32>(pool, 0x14)++;
        }
    }
}

void rp::startCounterCoinFlash(al::IUseNerve* counterCoin)
{
    al::setNerve((al::LiveActor*)counterCoin, &sCounterCoinNrvFlash);
}

bool KinokoOneUp::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (!rp::isMsgItemGetOneUp(msg)) return rp::receiveMsgItemCommon(msg, other, self, this, (al::NerveStateBase*)mScaleState);
    vector2.x = 0.0f;
    vector2.y = 100.0f;
    vector2.z = 0.0f;
    vector.setAdd(other->mPosition, vector2);
    rp::getOneUp(vector.x, vector.y, vector.z);
    rp::flashCounterPlayerLeft();
    al::startHitReactionGet(this);
    kill();
    return true;
}

void KinokoOneUp::initAfterPlacement()
{
    if (!mMoveParam || al::isValidStageSwitchAppear(&((al::IUseStageSwitch&)*this))) return;
    al::expandClippingRadiusToGround(this, &mClippingCenter, 1000.0f);
}

void KinokoOneUp::appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sKinokoOneUpNrvPopUpFront);
}

void KinokoOneUp::control()
{
    rp::updateItemScaleState(this, (al::NerveStateBase*)mScaleState);
}

bool KinokoSuper::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!rp::isMsgItemGet(msg) || rp::isPlayerChangingFigure(other)) return rp::receiveMsgItemCommon(msg, other, self, this, (al::NerveStateBase*)mScaleState);
    rp::addItemStockKinokoSuper(al::getTrans(this));
    rp::changePlayerFigureByKinokoSuper(other);
    al::startHitReactionGet(this);
    kill();
    return true;
}

void KinokoSuper::appearPopUpForwardByPose()
{
    sead::Vector3f up;
    sead::Quatf quat;
    sead::Vector3f* vector3f = &al::getFront(this);
    sead::Vector3f* vector3f2 = &al::getGravity(this);
    f32 x9 = -vector3f2->y;
    f32 x10 = -vector3f2->z;
    up.x = -vector3f2->x;
    up.y = x9;
    up.z = x10;
    al::makeQuatUpFront(&quat, up, *vector3f);
    sead::Vector3f* vector3f3 = &al::getTrans(this);
    appearPopUpForward(*vector3f3, quat);
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyItemAppearLight");
}

void KinokoSuper::appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sKinokoSuperNrvPopUpFront);
}

void KinokoSuper::control()
{
    rp::updateItemScaleState(this, (al::NerveStateBase*)mScaleState);
}

// The sensor's actor passes the ring's plane with its next step.
bool rp::isSensorPassThroughRing(al::LiveActor* actor, al::HitSensor* sensor)
{
    al::Plane plane;
    al::Segment segment;
    sead::Vector3f nextPos;
    nextPos.setAdd(sensor->mPosition, al::getVelocity(sensor->mParentActor));
    f32 z = nextPos.z;
    f32 x9 = nextPos.x;
    f32 y = nextPos.y;
    segment.mStart = sensor->mPosition;
    segment.mEnd.x = x9;
    segment.mEnd.y = y;
    segment.mEnd.z = z;
    sead::Matrix34f* baseMtx = actor->getBaseMtx();
    f32 m = baseMtx->m[0][2];
    f32 m2 = baseMtx->m[1][2];
    f32 m3 = baseMtx->m[2][2];
    sead::Vector3f* vector3f = &al::getTrans(actor);
    plane.mNormal.x = m;
    plane.mNormal.y = m2;
    plane.mNormal.z = m3;
    plane.mDistance = m * vector3f->x + m2 * vector3f->y + m3 * vector3f->z;
    s32 hitType = al::calcSegmentPlaneHit(&segment, &plane, NULL);
    if (hitType != 1) hitType = 0;
    return hitType;
}

bool rp::tryInitRingShadowByArg(al::LiveActor* actor, const al::ActorInitInfo& info, sead::Matrix34f* mtx, s32 argIndex)
{
    sead::Vector3f up;
    sead::Vector3f side;
    s32 arg[2];
    field<s32>(arg, 0x0) = -1;
    al::tryGetArg((s32*)arg, info, argIndex);
    if (field<s32>(arg, 0x0) == -1) {
        al::invalidateShadow(actor, "RingShape");
        return false;
    }
    al::calcSideDir(&side, actor);
    sead::Vector3f* vector3f = &al::getTrans(actor);
    sead::Vector3f* vector3f2 = &al::getGravity(actor);
    f32 x17 = -vector3f2->y;
    f32 x18 = -vector3f2->z;
    up.x = -vector3f2->x;
    up.y = x17;
    up.z = x18;
    al::makeMtxUpSidePos(mtx, up, side, *vector3f);
    al::setShadowBaseMtx(actor, mtx, "RingShape");
    al::invalidateShadow(actor, "StickShape");
    return true;
}

bool rp::tryInitShadowLengthByArg(al::LiveActor* actor, const al::ActorInitInfo& info, sead::Vector3f* clippingTrans, s32 argIndex)
{
    s32 shadowLength;
    sead::Vector3f size;
    s32 isSet;
    shadowLength = -1;
    al::tryGetArg(&shadowLength, info, argIndex);
    if (shadowLength == -1) {
        isSet = 0;
    } else {
        sead::Vector3f* vector3f = al::getShadowSize(actor, 0);
        f32 x5 = vector3f->x;
        f32 y = vector3f->y;
        size.z = vector3f->z;
        size.x = x5;
        size.y = y;
        size.y = (f32)shadowLength;
        al::setShadowSize(actor, size, 0);
        al::expandClippingRadiusByShadowLength(actor, clippingTrans, size.y);
        isSet = 1;
    }
    return isSet;
}

bool rp::tryInitShadowLengthRateByArg(al::LiveActor* actor, const al::ActorInitInfo& info, sead::Vector3f* clippingTrans, s32 argIndex)
{
    s32 lengthRate;
    sead::Vector3f size;
    s32 isSet;
    al::ShadowMask** shadow;
    lengthRate = -1;
    al::tryGetArg(&lengthRate, info, argIndex);
    if (lengthRate == -1) {
        isSet = 0;
    } else {
        al::ShadowKeeper* shadowKeeper = actor->mShadowKeeper;
        s32 i = 0;
        s32 shadowNum = shadowKeeper->mShadowNum;
        if (shadowNum > 0) {
            al::ShadowMask** shadows = shadowKeeper->mShadows;
            do {
                if ((u32)shadowNum <= (u32)i) {
                    shadow = shadows;
                } else {
                    s32 maxShadowNum = shadowKeeper->mMaxShadowNum;
                    s32 shadowIndex = shadowKeeper->mFirstIndex + i;
                    if (maxShadowNum <= shadowIndex) shadowIndex -= maxShadowNum;
                    shadow = &shadows[shadowIndex];
                }
                if (!(*shadow)->mIsInvalid) goto L24;
                i++;
            } while (shadowNum > i);
        }
        i = -1;
    L24:;
        sead::Vector3f* vector3f = al::getShadowSize(actor, i);
        f32 x5 = vector3f->x;
        f32 y = vector3f->y;
        size.z = vector3f->z;
        size.x = x5;
        size.y = y;
        size.y = (f32)lengthRate * 0.0011111111f;
        al::setShadowSize(actor, size, i);
        al::expandClippingRadiusByShadowLength(actor, clippingTrans, size.y * 900.0f);
        isSet = 1;
    }
    return isSet;
}

void rp::getCoin(al::LiveActor* actor)
{
    al::stopSeByName(actor ? &((al::IUseAudioKeeper&)*actor) : NULL, "SeSyCoin", 0);
    al::startHitReaction(actor, "\203\122\203\103\203\223\203\121\203\142\203\147" /* コインゲット */);
    rp::addCoin();
}

void rp::startCounterPlayerLeftFlash()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CounterHolder);
    al::setNerve((al::LiveActor*)field<s32>(iSceneObj, 0x14), &sCounterMarioNrvFlash);
}

bool KinokoPoison::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v;
    if (!al::isMsgKickKouraAttack(msg) && !al::isMsgKickStoneAttack(msg) && !al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsgPlayerInvincibleAttack(msg) && !al::isMsg9(msg) && !al::isMsgPlayerStatueTouch(msg)) {
        v = al::tryReceiveMsgPushAndAddVelocity(this, msg, other, self, 1.0f);
        if (v) return true;
    } else {
        rp::startHitReactionAttackerByMsg(msg, self, other);
        al::startHitReactionGet(this);
        kill();
        v = true;
    }
    return v;
}

void KinokoPoison::appearPopUpByPose()
{
    sead::Vector3f up;
    sead::Quatf quat;
    sead::Vector3f* vector3f = &al::getFront(this);
    sead::Vector3f* vector3f2 = &al::getGravity(this);
    f32 x9 = -vector3f2->y;
    f32 x10 = -vector3f2->z;
    up.x = -vector3f2->x;
    up.y = x9;
    up.z = x10;
    al::makeQuatUpFront(&quat, up, *vector3f);
    sead::Vector3f* vector3f3 = &al::getTrans(this);
    appearPopUpForward(*vector3f3, quat);
}

void KinokoPoison::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayerOnly(other)) {
        al::sendMsgPushAndKillVelocityToTarget(this, self, other);
        return;
    }
    if (!al::isSensorEnemyAttack(self) || !al::sendMsgEnemyAttack(other, self)) return;
    al::startHitReactionGet(this);
    kill();
}

void KinokoPoison::appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sKinokoPoisonNrvPopUpFront);
}

s32 al::MapObjActor::func_0018BC34()
{
    return 0;
}

void DemoSceneObjHolder::init(const al::ByamlIter& iter, const al::ActorInitInfo& info, s32 playerFigure, al::LiveActor* playerModel, bool isUseModelHolder)
{
    const char* poleModelName2;
    const char* bc4;
    const char* actorModelName;
    const char* objectName;
    s32 actorInitInfo[6];
    const char* luigiType;
    const char* marioType;
    s32 i;
    void* actor;
    void* p;
    void* p5;
    mPlayerFigure = playerFigure;
    s32 size = ((al::ByamlIter&)iter).getSize();
    if (size != 0 && !mActors) {
        mActorNum = size;
        mActors = (DemoSceneObj**)operator new[](size << 2);
        for (i = 0; mActorNum > i; i++) {
            al::ByamlIter byamlIter;
            ((al::ByamlIter&)iter).tryGetIterByIndex(&byamlIter, i);
            luigiType = "Common";
            al::tryGetStringArg(&luigiType, byamlIter, "LuigiType");
            if (!al::isEqualString(luigiType, "Mario")) {
                if (al::isEqualString(luigiType, "Luigi") && !rp::isPlayerLuigi()) goto L96;
            } else if (rp::isPlayerLuigi()) {
                goto L96;
            }
            marioType = "Common";
            al::tryGetStringArg(&marioType, byamlIter, "MarioType");
            if (!al::isEqualString(marioType, "MiniOnly")) {
                if (al::isEqualString(marioType, "MarioOnly") && mPlayerFigure == 1) goto L96;
            } else if (mPlayerFigure != 1) {
                goto L96;
            }
            new (((al::ActorInitInfo*)actorInitInfo)) al::ActorInitInfo();
            al::initActorInitInfo(((al::ActorInitInfo*)actorInitInfo), &byamlIter, info);
            objectName = "";
            p = NULL;
            al::tryGetObjectName(&objectName, byamlIter);
            if (!al::isEqualString(objectName, "DemoActor")) {
                if (!al::isEqualString(objectName, "DemoSceneGolePole")) {
                    if (!al::isEqualString(objectName, "DemoSceneSwitch")) {
                        if (!al::isEqualString(objectName, "DemoPlayer")) {
                            if (!al::isEqualString(objectName, "DemoCamera")) {
                                if (!al::isEqualString(objectName, "DemoPhoto") || mPhoto) goto L146;
                                bc4 = NULL;
                                if (al::tryGetStringArg(&bc4, byamlIter, "ModelName")) {
                                    sead::FormatFixedSafeString<64> poleModelName("LayoutData/%s.szs", bc4);
                                    al::isExistFile(poleModelName.cstr());
                                }
                                if (!bc4) goto L146;
                                mPhoto = new PhotoLayout("\216\312\220\136" /* 写真 */, bc4, *((al::ActorInitInfo*)actorInitInfo)->mLayoutInitInfo, NULL);
                                goto L146;
                            }
                            if (mCamera) goto L146;
                            void* p4 = operator new(0x74);
                            if (!p4) {
                                mCamera = (DemoCamera*)p4;
                                goto L146;
                            }
                            new (p4) DemoCamera();
                            p5 = p4;
                            mCamera = (DemoCamera*)p5;
                        } else {
                            if (mPlayer) goto L146;
                            void* p6 = operator new(0x94);
                            if (!p6) {
                                mPlayer = (DemoPlayer*)p6;
                                goto L146;
                            }
                            new (p6) DemoPlayer(mPlayerFigure, playerModel, isUseModelHolder);
                            p5 = p6;
                            mPlayer = (DemoPlayer*)p5;
                        }
                        p = p5;
                        goto L13E;
                    }
                    void* demoSwitch_ = operator new(0xB4);
                    if (!demoSwitch_) goto L117;
                    new (demoSwitch_) DemoSwitch("\203\146\203\202\203\130\203\103\203\142\203\140" /* デモスイッチ */);
                    actor = demoSwitch_;
                    if (!actor) goto L117;
                } else {
                    poleModelName2 = "";
                    al::tryGetStringArg(&poleModelName2, byamlIter, "ModelName");
                    void* poleName = operator new(0x4C);
                    if (poleName) {
                        field<s32>(poleName, 0x4) = (s32)((u8*)poleName + 0xC);
                        field<s32>(poleName, 0x8) = 64;
                        field<u8>(field<s32>(poleName, 0x4), 0x3F) = 0;
                        field<s32>(poleName, 0x0) = (s32)data_003DA288;
                        field<u8>(field<s32>(poleName, 0x4), 0x0) = 0;
                        field<s32>(poleName, 0x0) = (s32)data_003D9D0C;
                    }
                    ((sead::BufferedSafeString*)poleName)->format("\203\146\203\202\203\123\201\133\203\213\203\174\201\133\203\213[%s]" /* デモゴールポール[%s] */, poleModelName2);
                    void* golePole = operator new(0xA0);
                    if (!golePole) goto L117;
                    new (golePole) DemoPoleGoal(((sead::SafeString*)poleName)->cstr());
                    actor = golePole;
                    if (!actor) goto L117;
                }
            } else {
                actorModelName = "";
                al::tryGetStringArg(&actorModelName, byamlIter, "ModelName");
                void* actorName = operator new(0x4C);
                if (actorName) {
                    field<s32>(actorName, 0x4) = (s32)((u8*)actorName + 0xC);
                    field<s32>(actorName, 0x8) = 64;
                    field<u8>(field<s32>(actorName, 0x4), 0x3F) = 0;
                    field<s32>(actorName, 0x0) = (s32)data_003DA288;
                    field<u8>(field<s32>(actorName, 0x4), 0x0) = 0;
                    field<s32>(actorName, 0x0) = (s32)data_003D9D0C;
                }
                ((sead::BufferedSafeString*)actorName)->format("\203\146\203\202\203\202\203\146\203\213[%s]" /* デモモデル[%s] */, actorModelName);
                void* demoActor_ = operator new(0x9C);
                if (!demoActor_) goto L117;
                new (demoActor_) DemoActor(((sead::SafeString*)actorName)->cstr());
                actor = demoActor_;
                if (!actor) goto L117;
            }
            p = (u8*)actor + 0x60;
            goto L13E;
        L117:;
            p = NULL;
        L13E:;
            if (p) vcall<void>(p, 0xC, (s32)((al::ActorInitInfo*)actorInitInfo), (s32)&info);
        L146:;
            mActors[i] = (DemoSceneObj*)p;
            goto L148;
        L96:;
            mActors[i] = NULL;
        L148:;
        }
    }
}

DemoSceneObjHolder::DemoSceneObjHolder()
{
    mActors = NULL;
    mPlayer = NULL;
    mCamera = NULL;
    mPhoto = NULL;
    mActorNum = 0;
    mPlayerFigure = 0;
    makeIdentity(&mBaseMtx);
}

void al::setShadowSizeRateAll(al::LiveActor* actor, const sead::Vector3f& rate)
{
    al::ShadowMask** shadows;
    al::ShadowKeeper* shadowKeeper = actor->mShadowKeeper;
    s32 shadowNum = shadowKeeper->mShadowNum;
    s32 i = 0;
    if (shadowNum > 0) {
        do {
            if ((u32)shadowKeeper->mShadowNum <= (u32)i) {
                shadows = shadowKeeper->mShadows;
            } else {
                s32 maxShadowNum = shadowKeeper->mMaxShadowNum;
                s32 shadowIndex = shadowKeeper->mFirstIndex + i;
                if (maxShadowNum <= shadowIndex) shadowIndex -= maxShadowNum;
                shadows = &shadowKeeper->mShadows[shadowIndex];
            }
            f32 y = rate.y;
            f32 z = rate.z;
            i++;
            sead::Vector3f* vector3f = &(*shadows)->mSizeRate;
            vector3f->x = rate.x;
            vector3f->y = y;
            vector3f->z = z;
        } while (i < shadowNum);
    }
}

void al::startMatAnim(al::LiveActor* actor, const char* animName, s32 index)
{
    actor->mModelKeeper->mModelCtr->mMatAnim->startAnim(animName, index);
}

void al::AnimPlayerMat::startAnim(const char* animName, s32 index)
{
    al::AnimResource* animResource = mResourceTable->find(animName);
    if (animResource) {
        void* p = (u32)mAnims.mPtrNum > (u32)index ? mAnims.mPtrs[index] : NULL;
        vcall<void>(p, 0x24, (s32)animResource->mResource, (s32)p);
        nw::gfx::Model* gfxModel = mGfxModel;
        nw::gfx::AnimBinding* animBinding = gfxModel->mAnimBinding;
        s32 materialAnimGroupIndex = gfxModel->mMaterialAnimGroupIndex;
        s32 maxAnimObjectNumPerGroup = animBinding->mMaxAnimObjectNumPerGroup;
        void** animObjectsBegin = animBinding->mAnimObjectsBegin;
        s32 v4 = materialAnimGroupIndex * maxAnimObjectNumPerGroup + index;
        if (!animObjectsBegin[v4]) {
            void* p2 = (u32)mAnims.mPtrNum > (u32)index ? mAnims.mPtrs[index] : NULL;
            if (materialAnimGroupIndex >= 0 && materialAnimGroupIndex < (s32)((u8*)animBinding->mAnimGroupsEnd + -(s32)animBinding->mAnimGroupsBegin) >> 2 && index >= 0 && maxAnimObjectNumPerGroup > index) animObjectsBegin[v4] = p2;
        }
        mIsUpdated = true;
        mIsPlaying = true;
    }
}

// An animation without a name of its own is called like the action.
bool al::ActionAnimCtrl::start(const char* actionName)
{
    s32 v2;
    al::ActionAnimInfo* infos;
    for (s32 i = 0; mInfoNum > i; i++) {
        infos = mInfos[i];
        if (al::isEqualString(infos->mActionName, actionName)) goto L14;
    }
    infos = NULL;
L14:;
    mCurrentInfo = infos;
    if (!infos) {
        v2 = 0;
    } else {
        for (s32 j = 0; infos->mSklAnimNum > j; j++) {
            al::ActionAnimDataInfo* actionAnimDataInfo = &infos->mSklAnims[j];
            const char* name = actionAnimDataInfo->mName;
            if (!name) name = infos->mActionName;
            if (j == 0) {
                if (!al::isSklAnimExist(mActor, name) || (actionAnimDataInfo->mIsKeepAnim && al::isSklAnimPlaying(mActor, name, j))) goto L46;
                if (!al::isEqualString(name, infos->mActionName)) {
                    al::startSklAnimForAction(mActor, name, infos->mActionName, j);
                    goto L46;
                }
            }
            al::startSklAnim(mActor, name, j);
        L46:;
        }
        const char* name2 = infos->mMatAnim.mName;
        const char* name3 = infos->mMclAnim.mName;
        const char* name4 = infos->mMtpAnim.mName;
        if (!name2) name2 = infos->mActionName;
        if (!name3) name3 = infos->mActionName;
        const char* name5 = infos->mMtsAnim.mName;
        if (!name4) name4 = infos->mActionName;
        const char* name6 = infos->mVisAnim.mName;
        if (!name5) name5 = infos->mActionName;
        if (!name6) name6 = infos->mActionName;
        if (al::isMatAnimExist(mActor, name2) && (!infos->mMatAnim.mIsKeepAnim || !al::isMatAnimPlaying(mActor, name2))) al::startMatAnim(mActor, name2, 0);
        if (al::isMclAnimExist(mActor, name3) && (!infos->mMclAnim.mIsKeepAnim || !al::isMclAnimPlaying(mActor, name3))) al::startMclAnim(mActor, name3);
        if (al::isMtpAnimExist(mActor, name4) && (!infos->mMtpAnim.mIsKeepAnim || !al::isMtpAnimPlaying(mActor, name4))) al::startMtpAnim(mActor, name4);
        if (al::isMtsAnimExist(mActor, name5) && (!infos->mMtsAnim.mIsKeepAnim || !al::isMtsAnimPlaying(mActor, name5))) al::startMtsAnim(mActor, name5);
        if (al::isVisAnimExist(mActor, name6) && (!infos->mVisAnim.mIsKeepAnim || !al::isVisAnimPlaying(mActor, name6))) al::startVisAnim(mActor, name6);
        v2 = 1;
    }
    return v2;
}

void al::SubActorKeeper::registerSubActor(al::LiveActor* actor, u32 syncType)
{
    void* p = operator new(0xC);
    if (p) {
        field<s32>(p, 0x0) = 0;
        field<s32>(p, 0x4) = 0;
        field<s32>(p, 0x8) = 0;
    }
    field<s32>(p, 0x0) = (s32)actor;
    field<s32>(p, 0x8) = syncType;
    mSubActors[mSubActorNum] = (al::SubActorInfo*)p;
    mSubActorNum++;
}

al::SubActorKeeper* al::SubActorKeeper::create(al::LiveActor* actor, const al::ActorInitInfo& info, const char* suffix, s32 maxNum)
{
    if (maxNum <= 0 && (!al::isExistModel(actor) || !al::isExistModelResourceYaml(actor, data_003F0340, suffix))) return NULL;
    return new al::SubActorKeeper(actor, info, suffix, maxNum);
}

al::SubActorKeeper::SubActorKeeper(al::LiveActor* actor, const al::ActorInitInfo& info, const char* suffix, s32 maxNum)
{
    s32 addActorNum;
    s32 isAlive[1];
    al::PartsModel* partsModel;
    al::BreakModel* p17;
    void* p = (void*)maxNum;
    mHostActor = actor;
    mMaxSubActorNum = 0;
    u8* initYaml = NULL;
    mSubActorNum = 0;
    mSubActors = NULL;
    s32 creatorNum = 0;
    bool v2 = al::isExistModel(actor);
    if (v2 && al::isExistModelResourceYaml(actor, data_003F0340, suffix)) {
        u8* p3 = al::getModelResourceYaml(mHostActor, data_003F0340, suffix);
        initYaml = p3;
        al::ByamlIter byamlIter4(p3);
        al::ByamlIter initInfoIter;
        bool v6 = byamlIter4.tryGetIterByKey(&initInfoIter, "InitInfo");
        if (v6) {
            addActorNum = 0;
            bool v8 = initInfoIter.tryGetIntByKey(&addActorNum, "AddActorNum");
            if (v8) p = (u8*)p + addActorNum;
        }
        al::ByamlIter byamlIter3;
        bool v11 = byamlIter4.tryGetIterByKey(&byamlIter3, "CreatorList");
        if (v11) creatorNum = byamlIter3.getSize();
    }
    mMaxSubActorNum = (s32)((u8*)p + creatorNum);
    void* p5 = operator new[]((s32)((u8*)p + creatorNum) * 4);
    mSubActors = (al::SubActorInfo**)p5;
    s32 maxSubActorNum = mMaxSubActorNum;
    if (maxSubActorNum > 0) {
        s32 v14 = maxSubActorNum & 1;
        s32 v15 = v14;
        if (v15 == 1) field<s32>(p5, 0x0) = 0;
        s32 maxSubActorNum2 = mMaxSubActorNum;
        s32 v16 = v15 == 1 ? 1 : 0;
        if (maxSubActorNum2 > v14) {
            do {
                v14 += 2;
                mSubActors[v16] = NULL;
                mSubActors[v16 + 1] = NULL;
                v16 += 2;
            } while (mMaxSubActorNum > v14);
        }
    }
    if (initYaml) {
        al::ByamlIter byamlIter(initYaml);
        al::ByamlIter byamlIter2;
        byamlIter.tryGetIterByKey(&byamlIter2, "CreatorList");
        s32 i = 0;
        if (creatorNum > 0) {
            do {
                al::ByamlIter creatorIter;
                byamlIter2.tryGetIterByIndex(&creatorIter, i);
                void* p7 = operator new(0xC);
                if (p7) {
                    field<s32>(p7, 0x0) = 0;
                    field<s32>(p7, 0x4) = 0;
                    p = p7;
                    field<s32>(p7, 0x8) = 0;
                }
                al::SubActorInfo** subActors = mSubActors;
                if (!p7) p = NULL;
                subActors[i] = (al::SubActorInfo*)p;
                al::LiveActor* hostActor = mHostActor;
                const char* objectName = al::getByamlKeyString(creatorIter, "ObjectName");
                const char* modelName = al::getByamlKeyString(creatorIter, "ModelName");
                const char* initFileSuffix = al::getByamlKeyStringOrNULL(creatorIter, "InitFileSuffixName");
                const char* className = al::getByamlKeyStringOrNULL(creatorIter, "ClassName");
                field<u8>(isAlive, 0x0) = 0;
                s32 v30 = creatorIter.tryGetBoolByKey((bool*)isAlive, "IsAlive");
                bool v31 = al::getByamlKeyBool(creatorIter, "IsSyncAppear");
                if (v31) field<s32>(p, 0x8) |= 1;
                bool v33 = al::getByamlKeyBool(creatorIter, "IsSyncClipping");
                if (v33) field<s32>(p, 0x8) |= 2;
                bool v35 = al::getByamlKeyBool(creatorIter, "IsSyncMovement");
                if (v35) field<s32>(p, 0x8) |= 4;
                bool v37 = al::getByamlKeyBool(creatorIter, "IsSyncCalcAnim");
                if (v37) field<s32>(p, 0x8) |= 8;
                if (!className) {
                    field<s32>(p, 0x0) = (s32)new al::LiveActor(objectName);
                    al::initActorWithArchiveName((al::LiveActor*)field<s32>(p, 0x0), info, modelName, initFileSuffix);
                } else {
                    bool v43 = al::isEqualString(className, "PartsModel");
                    if (!v43) {
                        bool v45 = al::isEqualString(className, "BreakModel");
                        if (v45) {
                            const char* p14 = al::getByamlKeyStringOrNULL(creatorIter, "ActionName");
                            const char* p15 = al::getByamlKeyStringOrNULL(creatorIter, "JointName");
                            sead::Matrix34f* matrix34f = NULL;
                            if (p15) matrix34f = al::getJointMtxPtr(hostActor, p15);
                            if (!p14) p14 = "Break";
                            p17 = new al::BreakModel(hostActor, objectName, modelName, matrix34f, p14);
                            al::initCreateActorNoPlacementInfo((al::LiveActor*)p17, info);
                            field<s32>(p, 0x0) = (s32)p17;
                        }
                    } else {
                        const char* fixFileSuffix = al::getByamlKeyStringOrNULL(creatorIter, "FixFileSuffixName");
                        partsModel = new al::PartsModel(objectName);
                        (partsModel)->initPartsModelByFixFile(hostActor, info, modelName, initFileSuffix, fixFileSuffix);
                        field<s32>(p, 0x0) = (s32)partsModel;
                    }
                }
                if (v30 != 0) {
                    s32 v59 = field<s32>(p, 0x0);
                    s32 v60 = field<s32>(v59, 0x0);
                    ((void (*)(s32))(field<u8>(isAlive, 0x0) != 0 ? field<s32>(v60, 0x10) : field<s32>(v60, 0x18)))(v59);
                }
                i++;
                mSubActorNum++;
            } while (i < creatorNum);
        }
    }
}

void al::HitSensorKeeper::invalidate()
{
    for (s32 i = 0; mSensorNum > i; i++) {
        mSensors[i]->invalidate();
    }
}

al::HitSensorKeeper::HitSensorKeeper(s32 maxSensorNum)
{
    mMaxSensorNum = maxSensorNum;
    mSensorNum = 0;
    mSensors = NULL;
    void* p = operator new[](maxSensorNum << 2);
    mSensors = (al::HitSensor**)p;
    s32 maxSensorNum2 = mMaxSensorNum;
    if (maxSensorNum2 > 0) {
        s32 v2 = maxSensorNum2 & 1;
        s32 v3 = v2;
        if (v3 == 1) field<s32>(p, 0x0) = 0;
        s32 maxSensorNum3 = mMaxSensorNum;
        s32 v4 = v3 == 1 ? 1 : 0;
        if (maxSensorNum3 > v2) {
            do {
                v2 += 2;
                mSensors[v4] = NULL;
                mSensors[v4 + 1] = NULL;
                v4 += 2;
            } while (mMaxSensorNum > v2);
        }
    }
}

al::NerveActionCtrl::NerveActionCtrl(alNerveFunction::NerveActionCollector* collector)
{
    s32 index;
    mActionNum = 0;
    mActions = NULL;
    s32 actionNum = collector->mActionNum;
    mActionNum = actionNum;
    void* p = operator new[](actionNum << 2);
    mActions = (al::NerveAction**)p;
    s32 actionNum2 = mActionNum;
    al::NerveAction* firstAction = collector->mFirstAction;
    if (actionNum2 <= 0) {
        index = 0;
    } else {
        index = actionNum2 & 1;
        if (index == 1) {
            field<s32>(p, 0x0) = (s32)firstAction;
            firstAction = firstAction->mNext;
        }
    }
    while (mActionNum > index) {
        mActions[index] = firstAction;
        al::NerveAction* next = firstAction->mNext;
        s32 v3 = (index << 2) + 4;
        index += 2;
        field<s32>(mActions, v3) = (s32)next;
        firstAction = next->mNext;
    }
}

void al::ShadowMask::setInvalid(bool isInvalid)
{
    mIsInvalid = isInvalid;
    if (!isInvalid) return;
    if (mFlags.mIsDead) return;
    kill();
}

bool al::isMatAnimPlaying(al::LiveActor* actor, const char* animName)
{
    s32 ptrNum = actor->mModelKeeper->mModelCtr->mMatAnim->mAnims.mPtrNum;
    s32 i = 0;
    if (ptrNum > 0) {
        while (!al::isEqualString(animName, actor->mModelKeeper->mModelCtr->mMatAnim->getPlayingAnimName(i))) {
            i++;
            if (i >= ptrNum) return false;
        }
        return true;
    }
    return false;
}

bool al::isMtpAnimOneTime(al::LiveActor* actor, const char* animName)
{
    return actor->mModelKeeper->mModelCtr->mMtpAnim->isAnimOneTime(animName);
}

bool al::isMtsAnimOneTime(al::LiveActor* actor, const char* animName)
{
    return actor->mModelKeeper->mModelCtr->mMtsAnim->isAnimOneTime(animName);
}

bool al::isVisAnimPlaying(al::LiveActor* actor, const char* animName)
{
    return al::isEqualString(animName, actor->mModelKeeper->mModelCtr->mVisAnim->getPlayingAnimName());
}

// The number of triangles hit.
s32 al::CollisionDirector::checkStrikeArrow(const sead::Vector3f& start, const sead::Vector3f& dir)
{
    al::ArrowCheckInfo arrow;
    al::ArrowHitInfoPool* arrowHitInfoPool = mArrowHitInfoPool;
    s32 i = 0;
    if (arrowHitInfoPool->mHitInfoNum > 0) {
        do {
            al::ArrowHitInfo* hitInfos = arrowHitInfoPool->mHitInfos[i];
            i++;
            hitInfos->mTriangle.mCollisionParts = (al::CollisionParts*)arrowHitInfoPool->mFreeHitInfo;
            arrowHitInfoPool->mFreeHitInfo = hitInfos;
        } while (arrowHitInfoPool->mHitInfoNum > i);
    }
    arrowHitInfoPool->mHitInfoNum = 0;
    arrow.mPosition = (sead::Vector3f*)&start;
    arrow.mPartsFilter = NULL;
    arrow.mArrow = (sead::Vector3f*)&dir;
    arrow.mTriangleFilter = NULL;
    arrow.mEnd.setAdd(start, dir);
    sead::Vector3f* position = arrow.mPosition;
    f32 minX = 3.40282347e38f;
    f32 x6 = position->x;
    if (minX > x6) minX = x6;
    f32 y = position->y;
    f32 minY = 3.40282347e38f;
    if (minY > y) minY = y;
    f32 z = position->z;
    f32 minZ = 3.40282347e38f;
    if (minZ > z) minZ = z;
    f32 x9 = position->x;
    f32 maxX = -3.40282347e38f;
    if (!(maxX > x9)) maxX = x9;
    f32 y2 = position->y;
    f32 maxY = -3.40282347e38f;
    if (!(maxY > y2)) maxY = y2;
    f32 z2 = position->z;
    f32 maxZ = -3.40282347e38f;
    if (!(maxZ > z2)) maxZ = z2;
    arrow.mBox.mMax.z = maxZ;
    f32 x13 = arrow.mEnd.x;
    if (minX > x13) minX = x13;
    arrow.mBox.mMin.x = minX;
    f32 y3 = arrow.mEnd.y;
    if (minY > y3) minY = y3;
    arrow.mBox.mMin.y = minY;
    f32 z3 = arrow.mEnd.z;
    f32 x14 = maxX;
    f32 x15 = x13;
    if (minZ > z3) minZ = z3;
    f32 x16 = maxY;
    f32 x17 = y3;
    arrow.mBox.mMin.z = minZ;
    if (x14 > x15) x13 = maxX;
    f32 x18 = maxZ;
    f32 x19 = z3;
    arrow.mBox.mMax.x = x13;
    if (x16 > x17) y3 = maxY;
    arrow.mBox.mMax.y = y3;
    if (x18 > x19) z3 = maxZ;
    arrow.mBox.mMax.z = z3;
    arrow.mPartsFilter = mPartsFilter;
    arrow.mTriangleFilter = mTriangleFilter;
    al::CollisionPartsKeeperBase* partsKeeper = mPartsKeeper;
    s32 hitNum = partsKeeper->checkStrikeArrow(mArrowHitInfoPool, arrow);
    mPartsFilter = NULL;
    mTriangleFilter = NULL;
    return hitNum;
}

bool al::killIfInDeathArea(al::LiveActor* actor)
{
    bool v = al::isInDeathArea(al::getTrans(actor));
    if (v) {
        actor->kill();
        v = true;
    }
    return v;
}

// Without the flag the far distance is no reason to clip the actor.
void al::invalidateFarClipping(al::LiveActor* actor)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mClippingDirector->mActorHolder->setFarClipFlag(actor, 0);
}

bool al::JointLocalTransController::calcJoint(sead::Matrix34f* mtx, s32 jointIndex)
{
    sead::Matrix34f matrix;
    if (mJointIndex != jointIndex) return false;
    sead::Vector3f* trans = mTrans;
    matrix.m[0][0] = 1.0f;
    matrix.m[0][1] = 0.0f;
    matrix.m[0][2] = 0.0f;
    matrix.m[1][0] = 0.0f;
    matrix.m[1][1] = 1.0f;
    matrix.m[1][2] = 0.0f;
    matrix.m[2][0] = 0.0f;
    matrix.m[2][1] = 0.0f;
    matrix.m[2][2] = 1.0f;
    matrix.m[0][3] = trans->x;
    matrix.m[1][3] = trans->y;
    matrix.m[2][3] = trans->z;
    al::multMtx(mtx, *mtx, matrix);
    return true;
}

bool al::JointLookAtController::calcJoint(sead::Matrix34f* mtx, s32 jointIndex)
{
    s32 b238[125];
    al::JointLookAtInfo* infos;
    sead::Matrix34f* baseMtx5;
    s32 w;
    s32 isNegative;
    f32 oldQuatRate;
    s32 y;
    s32 z;
    s32 infoNum = mInfoNum;
    s32 i = 0;
    if (infoNum > 0) {
        for (;;) {
            if ((u32)mInfoNum <= (u32)i) {
                infos = mInfos;
            } else {
                s32 maxInfoNum = mMaxInfoNum;
                al::JointLookAtInfo* infos2 = mInfos;
                s32 infoIndex = mFirstIndex + i;
                if (maxInfoNum <= infoIndex) infoIndex -= maxInfoNum;
                infos = &infos2[infoIndex];
            }
            if (infos->mJointIndex == jointIndex) break;
            i++;
            if (i >= infoNum) return false;
        }
        field<s32>(b238, 0x19C) = bits(mtx->m[0][3]);
        field<s32>(b238, 0x1A0) = bits(mtx->m[1][3]);
        field<s32>(b238, 0x1A4) = bits(mtx->m[2][3]);
        copy<3>((void*)((s32)b238 + 16), this);
        ((sead::Vector3f*)((s32)b238 + 16))->setSub(*(sead::Vector3f*)((s32)b238 + 16), *(sead::Vector3f*)((s32)b238 + 0x19C));
        al::normalizeOrZero((sead::Vector3f*)((s32)b238 + 16));
        sead::Matrix34f* baseJointMtx = infos->mBaseJointMtx;
        f32 x9 = infos->mIsLooking ? 0.0f : 0.1f;
        if (!baseJointMtx) {
            sead::Matrix34f* baseMtx = mBaseMtx;
            field<s32>(b238, 0x54) = bits(baseMtx->m[0][2]);
            field<s32>(b238, 0x58) = bits(baseMtx->m[1][2]);
            field<s32>(b238, 0x5C) = bits(baseMtx->m[2][2]);
        } else {
            y = bits(infos->mBaseFront.y);
            z = bits(infos->mBaseFront.z);
            field<s32>(b238, 0x54) = bits(infos->mBaseFront.x);
            field<s32>(b238, 0x58) = y;
            field<s32>(b238, 0x5C) = z;
            rotateVector((sead::Vector3f*)((s32)b238 + 0x54), infos->mBaseJointMtx, (sead::Vector3f*)((s32)b238 + 0x54));
        }
        if (!mIsValid) {
            infos->mIsLooking = false;
            copy<4>(b238, (void*)&sead::Quatf::unit);
        } else if (!(field<f32>(b238, 0x10) * field<f32>(b238, 0x54) + field<f32>(b238, 0x14) * field<f32>(b238, 0x58) + field<f32>(b238, 0x18) * field<f32>(b238, 0x5C) > x9)) {
            infos->mIsLooking = false;
            if (!mIsKeepQuatOutOfView) {
                s32 x14 = bits(sead::Quatf::unit.x);
                s32 v3 = bits(data_00430508);
                CourseMiniature* courseMiniature = data_0043050C;
                field<s32>(b238, 0x4) = (s32)data_00430504;
                field<s32>(b238, 0x0) = x14;
                field<s32>(b238, 0x8) = v3;
                field<s32>(b238, 0xC) = (s32)courseMiniature;
            } else {
                s32 z2 = bits(infos->mTargetQuat.z);
                w = bits(infos->mTargetQuat.w);
                copy<2>(b238, &infos->mTargetQuat);
                field<s32>(b238, 0x8) = z2;
                field<s32>(b238, 0xC) = w;
            }
        } else {
            if (!infos->mBaseJointMtx) {
                sead::Matrix34f* baseMtx2 = mBaseMtx;
                field<s32>(b238, 0x48) = bits(baseMtx2->m[0][0]);
                field<s32>(b238, 0x4C) = bits(baseMtx2->m[1][0]);
                field<s32>(b238, 0x50) = bits(baseMtx2->m[2][0]);
                sead::Matrix34f* baseMtx3 = mBaseMtx;
                field<s32>(b238, 0x90) = bits(baseMtx3->m[0][1]);
                field<s32>(b238, 0x94) = bits(baseMtx3->m[1][1]);
                field<s32>(b238, 0x98) = bits(baseMtx3->m[2][1]);
                sead::Matrix34f* baseMtx4 = mBaseMtx;
                field<s32>(b238, 0x9C) = bits(baseMtx4->m[0][2]);
                field<s32>(b238, 0xA0) = bits(baseMtx4->m[1][2]);
                field<s32>(b238, 0xA4) = bits(baseMtx4->m[2][2]);
                baseMtx5 = mBaseMtx;
            } else {
                copy<3>((void*)((s32)b238 + 0x48), &infos->mBaseSide);
                s32 y2 = bits(infos->mBaseUp.y);
                s32 x15 = bits(infos->mBaseUp.x);
                field<s32>(b238, 0x98) = bits(infos->mBaseUp.z);
                field<s32>(b238, 0x94) = y2;
                field<s32>(b238, 0x90) = x15;
                s32 x16 = bits(infos->mBaseFront.x);
                copy<2>((void*)((s32)b238 + 0xA0), &infos->mBaseFront.y);
                field<s32>(b238, 0x9C) = x16;
                rotateVector((sead::Vector3f*)((s32)b238 + 0x48), infos->mBaseJointMtx, (sead::Vector3f*)((s32)b238 + 0x48));
                rotateVector((sead::Vector3f*)((s32)b238 + 0x90), infos->mBaseJointMtx, (sead::Vector3f*)((s32)b238 + 0x90));
                rotateVector((sead::Vector3f*)((s32)b238 + 0x9C), infos->mBaseJointMtx, (sead::Vector3f*)((s32)b238 + 0x9C));
                baseMtx5 = infos->mBaseJointMtx;
            }
            f32 x29 = field<f32>(b238, 0x10);
            f32 x30 = field<f32>(b238, 0x14);
            f32 x31 = field<f32>(b238, 0x18);
            field<f32>(b238, 0x18C) = field<f32>(b238, 0x48) * x29 + field<f32>(b238, 0x4C) * x30 + field<f32>(b238, 0x50) * x31;
            field<f32>(b238, 0x190) = field<f32>(b238, 0x90) * x29 + field<f32>(b238, 0x94) * x30 + field<f32>(b238, 0x98) * x31;
            field<f32>(b238, 0x194) = field<f32>(b238, 0x9C) * x29 + field<f32>(b238, 0xA0) * x30 + field<f32>(b238, 0xA4) * x31;
            f32 y3 = infos->mJointFront.y;
            f32 z3 = infos->mJointFront.z;
            field<f32>(b238, 0x6C) = infos->mJointFront.x;
            field<f32>(b238, 0x70) = y3;
            field<f32>(b238, 0x74) = z3;
            s32 y4 = bits(infos->mJointUp.y);
            s32 z4 = bits(infos->mJointUp.z);
            field<s32>(b238, 0x78) = bits(infos->mJointUp.x);
            field<s32>(b238, 0x7C) = y4;
            field<s32>(b238, 0x80) = z4;
            copy<3>((void*)((s32)b238 + 0x84), &infos->mJointSide);
            rotateVector((sead::Vector3f*)((s32)b238 + 0x6C), mtx, (sead::Vector3f*)((s32)b238 + 0x6C));
            rotateVector((sead::Vector3f*)((s32)b238 + 0x78), mtx, (sead::Vector3f*)((s32)b238 + 0x78));
            rotateVector((sead::Vector3f*)((s32)b238 + 0x84), mtx, (sead::Vector3f*)((s32)b238 + 0x84));
            al::verticalizeVec((sead::Vector3f*)((s32)b238 + 0x180), sead::Vector3f::ey, *(sead::Vector3f*)((s32)b238 + 0x18C));
            al::normalizeOrZero((sead::Vector3f*)((s32)b238 + 0x180));
            f32 yawCos = field<f32>(b238, 0x180) * sead::Vector3f::ex.x + field<f32>(b238, 0x184) * sead::Vector3f::ex.y + field<f32>(b238, 0x188) * sead::Vector3f::ex.z;
            if (yawCos < -1.0f) {
                yawCos = -1.0f;
            } else if (yawCos > 1.0f) {
                yawCos = 1.0f;
            }
            f32 x53 = asinF(yawCos);
            f32 yaw = x53 > 3.1415927f ? x53 - 6.2831855f : x53;
            copy<3>((void*)((s32)b238 + 0x158), (void*)&sead::Vector3f::ex);
            makeQuat((sead::Quatf*)((s32)b238 + 0x170), &sead::Vector3f::ey, yaw);
            f32 x62 = field<f32>(b238, 0x174);
            f32 x63 = field<f32>(b238, 0x160);
            f32 x64 = field<f32>(b238, 0x178);
            f32 x65 = field<f32>(b238, 0x158);
            f32 x66 = field<f32>(b238, 0x170);
            f32 x67 = field<f32>(b238, 0x15C);
            f32 x68 = field<f32>(b238, 0x17C);
            f32 x69 = x62 * x63 - x64 * x67 + x68 * x65;
            f32 x70 = x64 * x65 - x66 * x63 + x68 * x67;
            f32 x71 = -(x66 * x65) - x62 * x67 - x64 * x63;
            f32 x72 = x66 * x67 - x62 * x65 + x68 * x63;
            field<f32>(b238, 0x158) = x69 * x68 - x70 * x64 + x72 * x62 - x71 * x66;
            field<f32>(b238, 0x15C) = x70 * x68 + x69 * x64 - x72 * x66 - x71 * x62;
            field<f32>(b238, 0x160) = x70 * x66 - x69 * x62 + x72 * x68 - x71 * x64;
            al::verticalizeVec((sead::Vector3f*)((s32)b238 + 0x164), *(sead::Vector3f*)((s32)b238 + 0x158), *(sead::Vector3f*)((s32)b238 + 0x18C));
            al::normalizeOrZero((sead::Vector3f*)((s32)b238 + 0x164));
            f32 pitchCos = field<f32>(b238, 0x164) * sead::Vector3f::ey.x + field<f32>(b238, 0x168) * flt((s32)data_004305D8) + field<f32>(b238, 0x16C) * data_004305DC;
            if (pitchCos < -1.0f) {
                pitchCos = -1.0f;
            } else if (pitchCos > 1.0f) {
                pitchCos = 1.0f;
            }
            f32 pitch = asinF(pitchCos);
            f32* p = &infos->mYawMin;
            if (pitch > 3.1415927f) pitch -= 6.2831855f;
            f32 yawMin = *p;
            f32 yawMax = p[1];
            if (yaw < yawMin) {
                yaw = yawMin;
            } else if (yaw > yawMax) {
                yaw = yawMax;
            }
            f32 pitchMin = infos->mPitchMin;
            f32 pitchMax = infos->mPitchMax;
            if (pitch < pitchMin) {
                pitch = pitchMin;
            } else if (pitch > pitchMax) {
                pitch = pitchMax;
            }
            infos->mIsLooking = true;
            makeQuat((sead::Quatf*)((s32)b238 + 0x1C8), &sead::Vector3f::ey, yaw);
            f32 x90 = -sead::Vector3f::ex.z;
            f32 x91 = -sead::Vector3f::ex.y;
            field<f32>(b238, 0x1A8) = -sead::Vector3f::ex.x;
            field<f32>(b238, 0x1AC) = x91;
            field<f32>(b238, 0x1B0) = x90;
            makeQuat((sead::Quatf*)((s32)b238 + 0x1D8), (sead::Vector3f*)((s32)b238 + 0x1A8), pitch);
            multiplyQuat((sead::Quatf*)((s32)b238 + 0x148), (sead::Quatf*)((s32)b238 + 0x1C8), (sead::Quatf*)((s32)b238 + 0x1D8));
            al::calcFrontDirByQuat((sead::Vector3f*)((s32)b238 + 0xF0), *(sead::Quatf*)((s32)b238 + 0x148));
            if (!infos->mBaseJointMtx) {
                copy<3>((void*)((s32)b238 + 0x24), (void*)((s32)b238 + 0xF0));
            } else {
                ((sead::Vector3f*)((s32)b238 + 0x1E8))->setMul(infos->mBaseSide, field<f32>(b238, 0xF0));
                s32 v17 = field<s32>(b238, 0x1E8);
                s32 v18 = field<s32>(b238, 0x1EC);
                s32 v19 = field<s32>(b238, 0x1F0);
                field<s32>(b238, 0x60) = v17;
                field<s32>(b238, 0x64) = v18;
                field<s32>(b238, 0x68) = v19;
                field<s32>(b238, 0x24) = v17;
                field<s32>(b238, 0x28) = v18;
                field<s32>(b238, 0x2C) = v19;
                ((sead::Vector3f*)((s32)b238 + 0x1E8))->setMul(infos->mBaseUp, field<f32>(b238, 0xF4));
                copy<3>((void*)((s32)b238 + 0x60), (void*)((s32)b238 + 0x1E8));
                ((sead::Vector3f*)((s32)b238 + 0x24))->setAdd(*(sead::Vector3f*)((s32)b238 + 0x24), *(sead::Vector3f*)((s32)b238 + 0x60));
                ((sead::Vector3f*)((s32)b238 + 0x1E8))->setMul(infos->mBaseFront, field<f32>(b238, 0xF8));
                copy<3>((void*)((s32)b238 + 0x60), (void*)((s32)b238 + 0x1E8));
                ((sead::Vector3f*)((s32)b238 + 0x24))->setAdd(*(sead::Vector3f*)((s32)b238 + 0x24), *(sead::Vector3f*)((s32)b238 + 0x60));
            }
            rotateVector((sead::Vector3f*)((s32)b238 + 0x24), baseMtx5, (sead::Vector3f*)((s32)b238 + 0x24));
            f32 x125 = field<f32>(b238, 0x2C);
            f32 x126 = field<f32>(b238, 0x24);
            f32 x127 = field<f32>(b238, 0x28);
            field<f32>(b238, 0xFC) = field<f32>(b238, 0x84) * x126 + field<f32>(b238, 0x88) * x127 + field<f32>(b238, 0x8C) * x125;
            field<f32>(b238, 0x100) = field<f32>(b238, 0x78) * x126 + field<f32>(b238, 0x7C) * x127 + field<f32>(b238, 0x80) * x125;
            field<f32>(b238, 0x104) = field<f32>(b238, 0x6C) * x126 + field<f32>(b238, 0x70) * x127 + field<f32>(b238, 0x74) * x125;
            al::normalizeOrZero((sead::Vector3f*)((s32)b238 + 0xFC));
            field<f32>(b238, 0x1B8) = 0.0f;
            field<f32>(b238, 0x1BC) = 1.0f;
            field<f32>(b238, 0x1C0) = 0.0f;
            al::makeQuatFrontUp((sead::Quatf*)b238, *(sead::Vector3f*)((s32)b238 + 0xFC), *(sead::Vector3f*)((s32)b238 + 0x1B8));
        }
        sead::Quatf* quatf = &infos->mQuat;
        copy<4>(&infos->mTargetQuat, b238);
        f32 interpoleRate = infos->mInterpoleRate;
        f32 quatDot = infos->mQuat.x * field<f32>(b238, 0x0) + infos->mQuat.y * field<f32>(b238, 0x4) + infos->mQuat.z * field<f32>(b238, 0x8) + infos->mQuat.w * field<f32>(b238, 0xC);
        if (quatDot > 1.0f) {
            quatDot = 1.0f;
        } else if (quatDot < -1.0f) {
            quatDot = -1.0f;
        }
        if (quatDot < 0.0f) {
            quatDot = -quatDot;
            isNegative = 1;
        } else {
            isNegative = 0;
        }
        f32 theta = acosF(quatDot);
        f32 sinTheta = sinF(theta);
        f32 x145 = sinTheta;
        if (!(sinTheta > 0.0f)) x145 = -x145;
        if (x145 < 1.1920929e-7f) {
            oldQuatRate = 1.0f - interpoleRate;
        } else {
            f32 x147 = 1.0f / sinTheta;
            oldQuatRate = sinF(theta - interpoleRate * theta) * x147;
            interpoleRate = sinF(interpoleRate * theta) * x147;
        }
        f32 x154 = field<f32>(b238, 0x0);
        f32 x155 = quatf->x * oldQuatRate;
        if (isNegative != 0) interpoleRate = -interpoleRate;
        quatf->x = x155 + interpoleRate * x154;
        quatf->y = quatf->y * oldQuatRate + interpoleRate * field<f32>(b238, 0x4);
        quatf->z = quatf->z * oldQuatRate + interpoleRate * field<f32>(b238, 0x8);
        quatf->w = quatf->w * oldQuatRate + interpoleRate * field<f32>(b238, 0xC);
        makeIdentity((sead::Matrix34f*)((s32)b238 + 0x108));
        field<s32>(b238, 0x108) = bits(infos->mJointSide.x);
        field<s32>(b238, 0x118) = bits(infos->mJointSide.y);
        field<s32>(b238, 0x128) = bits(infos->mJointSide.z);
        field<s32>(b238, 0x10C) = bits(infos->mJointUp.x);
        field<s32>(b238, 0x11C) = bits(infos->mJointUp.y);
        field<s32>(b238, 0x12C) = bits(infos->mJointUp.z);
        field<s32>(b238, 0x110) = bits(infos->mJointFront.x);
        field<s32>(b238, 0x120) = bits(infos->mJointFront.y);
        field<s32>(b238, 0x130) = bits(infos->mJointFront.z);
        makeQuat((sead::Quatf*)((s32)b238 + 0xE0), (sead::Matrix34f*)((s32)b238 + 0x108));
        f32 x160 = field<f32>(b238, 0xEC);
        f32 x161 = field<f32>(b238, 0xE0);
        f32 x162 = field<f32>(b238, 0xE4);
        f32 x163 = field<f32>(b238, 0xE8);
        f32 lengthSq = x160 * x160 + x161 * x161 + x162 * x162 + x163 * x163;
        if (lengthSq <= 1.1920929e-7f) {
            field<f32>(b238, 0x144) = x160;
            field<f32>(b238, 0x140) = -x163;
            field<f32>(b238, 0x138) = -x161;
            field<f32>(b238, 0x13C) = -x162;
        } else {
            f32 x165 = 1.0f / lengthSq;
            field<f32>(b238, 0x138) = -(x161 * x165);
            field<f32>(b238, 0x13C) = -(x162 * x165);
            field<f32>(b238, 0x140) = -(x163 * x165);
            field<f32>(b238, 0x144) = x160 * x165;
        }
        copy<4>((void*)((s32)b238 + 0x30), (void*)((s32)b238 + 0xE0));
        multiplyQuat((sead::Quatf*)((s32)b238 + 0x30), (sead::Quatf*)((s32)b238 + 0x30), &infos->mQuat);
        multiplyQuat((sead::Quatf*)((s32)b238 + 0x30), (sead::Quatf*)((s32)b238 + 0x30), (sead::Quatf*)((s32)b238 + 0x138));
        makeRotation((sead::Matrix34f*)((s32)b238 + 0xB0), (sead::Quatf*)((s32)b238 + 0x30));
        al::multMtx(mtx, *mtx, *(sead::Matrix34f*)((s32)b238 + 0xB0));
        return true;
    }
    return false;
}

al::JointLookAtController::JointLookAtController(s32 num, sead::Matrix34f* baseMtx)
{
    mTargetPos.x = 0.0f;
    mTargetPos.y = 0.0f;
    mTargetPos.z = 0.0f;
    mBaseMtx = baseMtx;
    mInfos = NULL;
    mMaxInfoNum = 0;
    mFirstIndex = 0;
    mInfoNum = 0;
    mIsValid = false;
    mIsKeepQuatOutOfView = false;
    if (num > 0) {
        void* infos = allocFromHeap(num * 0x88, NULL, 4);
        if (infos) constructArray(infos, (void*)&construct<al::JointLookAtInfo>, 0x88, num);
        if (infos) {
            mInfoNum = 0;
            mInfos = (al::JointLookAtInfo*)infos;
            mMaxInfoNum = num;
            mFirstIndex = 0;
        }
    }
}

bool al::JointLocalAxisRotator::calcJoint(sead::Matrix34f* mtx, s32 jointIndex)
{
    sead::Matrix34f matrix;
    sead::Vector3f rotate;
    s32 isCalc;
    if (mJointIndex != jointIndex) {
        isCalc = 0;
    } else {
        rotate.x = 0.0f;
        rotate.y = 0.0f;
        rotate.z = 0.0f;
        u8 axis = mAxis;
        f32 radian = *mDegree * 0.017453292f;
        if (axis == 0) {
            rotate.x = radian;
        } else if (axis == 1) {
            rotate.y = radian;
        } else if (axis == 2) {
            rotate.z = radian;
        }
        al::makeMtxRotateRadian(&matrix, rotate);
        al::multMtx(mtx, *mtx, matrix);
        isCalc = 1;
    }
    return isCalc;
}

void al::invalidateHitSensor(al::LiveActor* actor, const char* name)
{
    actor->mHitSensorKeeper->getSensor(name)->invalidate();
}

void al::HitSensor::invalidate()
{
    al::SensorHitGroup* isValid = (al::SensorHitGroup*)mIsValid;
    if (isValid) {
        isValid = (al::SensorHitGroup*)mMaxSensorNum;
        mIsValid = false;
        if (isValid) {
            isValid = (al::SensorHitGroup*)mIsValidBySystem;
            if (isValid) {
                isValid = mHitGroup;
                isValid->remove(this);
            }
        }
    }
    mSensorNum = 0;
}

void al::setHitSensorPosPtr(al::LiveActor* actor, const char* name, sead::Vector3f* pos)
{
    actor->mHitSensorKeeper->getSensor(name)->setFollowPosPtr(pos);
}

al::SubActorKeeper* al::initSubActorKeeperNoFile(al::LiveActor* actor, const al::ActorInitInfo& info, s32 maxNum)
{
    actor->initSubActorKeeper(al::SubActorKeeper::create(actor, info, NULL, maxNum));
    return (al::SubActorKeeper*)actor;
}

void al::LiveActor::initSubActorKeeper(al::SubActorKeeper* subActorKeeper)
{
    mSubActorKeeper = subActorKeeper;
}

void al::RailRider::moveToRailStart()
{
    mCoord = 0.0f;
    f32 x = mRail->normalizeLength(0.0f);
    mCoord = x;
    mRail->calcPosDir(&mPosition, &mDirection, x);
}

f32 al::getScaleY(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    s32 v = vcall<s32>(poseKeeper, 0x4);
    return field<f32>(v, 0x4);
}

// The model is the parent's own with Break behind its name.
al::BreakModel* al::createBreakModel(al::LiveActor* parent, const al::ActorInitInfo& info, sead::Matrix34f* parentMtx, const char* actionName)
{
    void* breakModel;
    void* p = operator new(0x70);
    if (!p) {
        breakModel = p;
    } else {
        sead::FormatFixedSafeString<64> archiveNameBuffer("%s%s", al::getModelName(parent), "Break");
        const char* archiveName = archiveNameBuffer.cstr();
        sead::FormatFixedSafeString<64>* actorName = new sead::FormatFixedSafeString<64>("%s(%s)", parent->mActorName, "\211\363\202\352" /* 壊れ */);
        new (p) al::BreakModel(parent, ((sead::SafeString*)actorName)->cstr(), archiveName, parentMtx, actionName);
        breakModel = p;
    }
    vcall<void>(breakModel, 0x4, (s32)&info);
    return (al::BreakModel*)breakModel;
}

// On a closed rail it is the whole length.
f32 al::calcRailCoordToEdge(al::LiveActor* actor)
{
    f32 coord;
    al::Rail* rail = actor->mRailKeeper->mRail;
    f32 x = rail->getTotalLength();
    if (rail->mIsClosed) {
        coord = x;
    } else {
        al::RailRider* railRider = actor->mRailKeeper->mRailRider;
        coord = railRider->mCoord;
        if (railRider->mIsGoingToEnd) coord = x - coord;
    }
    return coord;
}

void rp::moveTransLocalUp70(al::LiveActor* actor)
{
    al::moveTransLocalAxis(actor, 1, 70.0f);
}

void rp::initItemBoomerangFlower(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* actorName = actor->mActorName;
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerBoomerangFlower(actor, actorName, info);
}

void ItemDirector::registerBoomerangFlower(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    BoomerangFlower* p2;
    BoomerangFlowerPool* boomerangFlowerPool = mBoomerangFlowerPool;
    s32 createNum = mCreateNum;
    if (boomerangFlowerPool->mItemNum == 0) {
        if (createNum == -1) createNum = boomerangFlowerPool->mMaxItemNum;
        for (s32 i = 0; i < createNum; i++) {
            p2 = new BoomerangFlower(boomerangFlowerPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)p2, info);
            al::invalidateFarClipping((al::LiveActor*)p2);
            vcall<void>(p2, 0x18);
            s32 itemNum = boomerangFlowerPool->mItemNum;
            if (itemNum < boomerangFlowerPool->mMaxItemNum) {
                boomerangFlowerPool->mItems[itemNum] = p2;
                boomerangFlowerPool->mItemNum++;
            }
        }
    }
    if (boomerangFlowerPool->mMaxEntryNum > boomerangFlowerPool->mEntryNum) {
        ItemPoolEntry* freeEntry = boomerangFlowerPool->mFreeEntry;
        if (freeEntry) {
            boomerangFlowerPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = 1;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = boomerangFlowerPool->mEntryNum;
        if (entryNum < boomerangFlowerPool->mMaxEntryNum) {
            boomerangFlowerPool->mEntries[entryNum] = freeEntry;
            boomerangFlowerPool->mEntryNum++;
        }
    }
}

void rp::initItemKinokoSuper(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* actorName = actor->mActorName;
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerKinokoSuper(actor, actorName, info);
}

void ItemDirector::registerKinokoSuper(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    KinokoSuper* p2;
    KinokoSuperPool* kinokoSuperPool = mKinokoSuperPool;
    s32 createNum = mCreateNum;
    if (kinokoSuperPool->mItemNum == 0) {
        if (createNum == -1) createNum = kinokoSuperPool->mMaxItemNum;
        for (s32 i = 0; i < createNum; i++) {
            p2 = new KinokoSuper(kinokoSuperPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)p2, info);
            al::invalidateFarClipping((al::LiveActor*)p2);
            vcall<void>(p2, 0x18);
            s32 itemNum = kinokoSuperPool->mItemNum;
            if (itemNum < kinokoSuperPool->mMaxItemNum) {
                kinokoSuperPool->mItems[itemNum] = p2;
                kinokoSuperPool->mItemNum++;
            }
        }
    }
    if (kinokoSuperPool->mMaxEntryNum > kinokoSuperPool->mEntryNum) {
        ItemPoolEntry* freeEntry = kinokoSuperPool->mFreeEntry;
        if (freeEntry) {
            kinokoSuperPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = 1;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = kinokoSuperPool->mEntryNum;
        if (entryNum < kinokoSuperPool->mMaxEntryNum) {
            kinokoSuperPool->mEntries[entryNum] = freeEntry;
            kinokoSuperPool->mEntryNum++;
        }
    }
}

void ItemDirector::registerOneUp(al::LiveActor* actor, const char* actorName, s32 num, const al::ActorInitInfo& info)
{
    KinokoOneUp* p2;
    OneUpPool* oneUpPool = mOneUpPool;
    s32 oneUpCreateNum = mOneUpCreateNum;
    if (oneUpPool->mItemNum == 0) {
        if (oneUpCreateNum == -1) oneUpCreateNum = oneUpPool->mMaxItemNum;
        for (s32 i = 0; i < oneUpCreateNum; i++) {
            p2 = new KinokoOneUp(oneUpPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)p2, info);
            al::invalidateFarClipping((al::LiveActor*)p2);
            vcall<void>(p2, 0x18);
            s32 itemNum = oneUpPool->mItemNum;
            if (itemNum < oneUpPool->mMaxItemNum) {
                oneUpPool->mItems[itemNum] = p2;
                oneUpPool->mItemNum++;
            }
        }
    }
    if (oneUpPool->mMaxEntryNum > oneUpPool->mEntryNum) {
        ItemPoolEntry* freeEntry = oneUpPool->mFreeEntry;
        if (freeEntry) {
            oneUpPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mRemainingNum = num;
            field<s32>(freeEntry, 0xC) = 0;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
        }
        s32 entryNum = oneUpPool->mEntryNum;
        if (entryNum < oneUpPool->mMaxEntryNum) {
            oneUpPool->mEntries[entryNum] = freeEntry;
            oneUpPool->mEntryNum++;
        }
    }
}

void ItemDirector::registerCountUpCoin(al::LiveActor* actor, const char* actorName, s32 num, const al::ActorInitInfo& info)
{
    CountUpCoin* p2;
    CountUpCoinPool* countUpCoinPool = mCountUpCoinPool;
    if (countUpCoinPool->mItemNum == 0) {
        s32 maxItemNum = countUpCoinPool->mMaxItemNum;
        for (s32 i = 0; i < maxItemNum; i++) {
            p2 = new CountUpCoin(countUpCoinPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)p2, info);
            al::invalidateFarClipping((al::LiveActor*)p2);
            vcall<void>(p2, 0x18);
            s32 itemNum = countUpCoinPool->mItemNum;
            if (itemNum < countUpCoinPool->mMaxItemNum) {
                countUpCoinPool->mItems[itemNum] = p2;
                countUpCoinPool->mItemNum++;
            }
        }
    }
    if (countUpCoinPool->mMaxEntryNum > countUpCoinPool->mEntryNum) {
        ItemPoolEntry* freeEntry = countUpCoinPool->mFreeEntry;
        if (freeEntry) {
            countUpCoinPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = num;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = countUpCoinPool->mEntryNum;
        if (entryNum < countUpCoinPool->mMaxEntryNum) {
            countUpCoinPool->mEntries[entryNum] = freeEntry;
            countUpCoinPool->mEntryNum++;
        }
    }
}

void rp::appearCountUpCoinThreeThunk(al::LiveActor* actor, const sead::Vector3f& trans)
{
    rp::appearCountUpCoinThree(actor, trans);
}

void rp::appearCountUpCoinThree(al::LiveActor* actor, const sead::Vector3f& trans)
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    for (s32 i = 0; i < 3; i++) {
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj, 0x50) != 0 && ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainCountUpCoin(actor)) {
            CountUpCoin* countUpCoin2 = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
            if (i == 0) {
                vector.setAdd(trans, sCountUpCoinThreeOffsets[0]);
                vector2 = vector;
                al::setTrans(countUpCoin2, vector2);
            } else if (i == 1) {
                vector3.setAdd(trans, sCountUpCoinThreeOffsets[1]);
                vector4 = vector3;
                al::setTrans(countUpCoin2, vector4);
            } else if (i == 2) {
                vector5.setAdd(trans, sCountUpCoinThreeOffsets[2]);
                vector6 = vector5;
                al::setTrans(countUpCoin2, vector6);
            }
            al::resetPosition(countUpCoin2);
            countUpCoin2->appearCountUp(i << 2);
        }
    }
}

bool ItemDirector::isRemainCountUpCoin(al::LiveActor* actor)
{
    s32 v;
    CountUpCoinPool* countUpCoinPool = mCountUpCoinPool;
    s32 i = 0;
    s32 entryNum = countUpCoinPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? countUpCoinPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L1A;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = countUpCoinPool->mEntries[i];
            if (entries && entries->mRemainingNum > 0) {
                v = 1;
                return v;
            }
        }
    }
L1A:;
    v = 0;
    return v;
}

void rp::appearCoinByMsg(al::LiveActor* actor, u32 msg)
{
    rp::appearCoinByMsg(actor, al::getTrans(actor), msg);
}

void rp::appearCoinByMsg(al::LiveActor* actor, const sead::Vector3f& trans, u32 msg)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsg61(msg)) {
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
        sead::Vector3f* vector3f = &al::getGravity(actor);
        rp::appearPopCoins(actor, al::getTrans(actor), *vector3f, trans, 1.0f, 1, NULL);
        return;
    }
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x50) != 0 && ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainCountUpCoin(actor)) {
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor);
        vector.setAdd(trans, sCountUpCoinAppearOffset);
        vector2 = vector;
        al::ISceneObj* iSceneObj2 = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj2, 0x50) != 0) {
            CountUpCoin* countUpCoin3 = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
            al::setTrans(countUpCoin3, vector2);
            al::resetPosition(countUpCoin3);
            countUpCoin3->appearCountUp(0);
        }
    }
}

void rp::initItemFireFlower(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* actorName = actor->mActorName;
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerFireFlower(actor, actorName, info);
}

void ItemDirector::registerFireFlower(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    FireFlower* p2;
    FireFlowerPool* fireFlowerPool = mFireFlowerPool;
    s32 createNum = mCreateNum;
    if (fireFlowerPool->mItemNum == 0) {
        if (createNum == -1) createNum = fireFlowerPool->mMaxItemNum;
        for (s32 i = 0; i < createNum; i++) {
            p2 = new FireFlower(fireFlowerPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)p2, info);
            al::invalidateFarClipping((al::LiveActor*)p2);
            vcall<void>(p2, 0x18);
            s32 itemNum = fireFlowerPool->mItemNum;
            if (itemNum < fireFlowerPool->mMaxItemNum) {
                fireFlowerPool->mItems[itemNum] = p2;
                fireFlowerPool->mItemNum++;
            }
        }
    }
    if (fireFlowerPool->mMaxEntryNum > fireFlowerPool->mEntryNum) {
        ItemPoolEntry* freeEntry = fireFlowerPool->mFreeEntry;
        if (freeEntry) {
            fireFlowerPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = 1;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = fireFlowerPool->mEntryNum;
        if (entryNum < fireFlowerPool->mMaxEntryNum) {
            fireFlowerPool->mEntries[entryNum] = freeEntry;
            fireFlowerPool->mEntryNum++;
        }
    }
}

KinokoSuper* ItemDirector::getKinokoSuper(al::LiveActor* actor)
{
    KinokoSuper* items;
    KinokoSuperPool* kinokoSuperPool = mKinokoSuperPool;
    s32 i = 0;
    s32 entryNum = kinokoSuperPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? kinokoSuperPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3C;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = kinokoSuperPool->mEntries[i];
            if (entries) {
                kinokoSuperPool->mNextItemIndex = (kinokoSuperPool->mNextItemIndex + 1) % kinokoSuperPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = kinokoSuperPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        KinokoSuper* kinokoSuper = (u32)itemNum > (u32)j ? kinokoSuperPool->mItems[j] : NULL;
                        itemNum = kinokoSuperPool->mItemNum;
                        if (kinokoSuper->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L36;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3C;
                    items = kinokoSuperPool->mItems[j];
                    return items;
                }
            L36:;
                s32 nextItemIndex = kinokoSuperPool->mNextItemIndex;
                if ((u32)kinokoSuperPool->mItemNum > (u32)nextItemIndex) {
                    items = kinokoSuperPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3C:;
    items = NULL;
    return items;
}

KinokoOneUp* ItemDirector::getOneUp(al::LiveActor* actor)
{
    KinokoOneUp* items;
    OneUpPool* oneUpPool = mOneUpPool;
    s32 i = 0;
    s32 entryNum = oneUpPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? oneUpPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3B;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = oneUpPool->mEntries[i];
            if (entries) {
                oneUpPool->mNextItemIndex = (oneUpPool->mNextItemIndex + 1) % oneUpPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = oneUpPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        KinokoOneUp* kinokoOneUp = (u32)itemNum > (u32)j ? oneUpPool->mItems[j] : NULL;
                        itemNum = oneUpPool->mItemNum;
                        if (kinokoOneUp->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L35;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3B;
                    items = oneUpPool->mItems[j];
                    return items;
                }
            L35:;
                s32 nextItemIndex = oneUpPool->mNextItemIndex;
                if ((u32)oneUpPool->mItemNum > (u32)nextItemIndex) {
                    items = oneUpPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3B:;
    items = NULL;
    return items;
}

void CountUpCoin::appearCountUp(s32 delay)
{
    al::LiveActor::appear();
    mAppearDelay = delay;
    field<u8>(this, 0x5D) = 1;
    if (delay == 0) {
        rp::addCoin();
        al::setNerve(this, &sCountUpCoinNrvCountUp);
        return;
    }
    al::hideModel(this);
    al::setNerve(this, &sCountUpCoinNrvDelay);
}

CountUpCoin* ItemDirector::getCountUpCoin(al::LiveActor* actor)
{
    CountUpCoin* items;
    CountUpCoinPool* countUpCoinPool = mCountUpCoinPool;
    s32 i = 0;
    s32 entryNum = countUpCoinPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? countUpCoinPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3C;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = countUpCoinPool->mEntries[i];
            if (entries) {
                countUpCoinPool->mNextItemIndex = (countUpCoinPool->mNextItemIndex + 1) % countUpCoinPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = countUpCoinPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        CountUpCoin* countUpCoin = (u32)itemNum > (u32)j ? countUpCoinPool->mItems[j] : NULL;
                        itemNum = countUpCoinPool->mItemNum;
                        if (countUpCoin->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L36;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3C;
                    items = countUpCoinPool->mItems[j];
                    return items;
                }
            L36:;
                s32 nextItemIndex = countUpCoinPool->mNextItemIndex;
                if ((u32)countUpCoinPool->mItemNum > (u32)nextItemIndex) {
                    items = countUpCoinPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3C:;
    items = NULL;
    return items;
}

al::CameraTicket* al::initObjectCameraNoPlacementId(al::LiveActor* actor, const char* cameraName)
{
    return al::initObjectCamera(actor, 0, cameraName);
}

al::CameraTicket* al::initObjectCamera(al::LiveActor* actor, s32 placementCameraId, const char* cameraName)
{
    sead::FormatFixedSafeString<64>* p2;
    if (al::isEqualString(cameraName, (const char*)data_003AE8A4)) return al::initCameraTicket(actor->mActorName, placementCameraId, 3, &al::getTrans(actor));
    p2 = new sead::FormatFixedSafeString<64>("%s_%s", actor->mActorName, cameraName);
    sead::Vector3f* vector3f = &al::getTrans(actor);
    return al::initCameraTicket(((sead::SafeString*)p2)->cstr(), placementCameraId, 3, vector3f);
}

void rp::initItemSuperLeaf(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* actorName = actor->mActorName;
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperLeafSpecial(actor, actorName, info);
    const char* actorName2 = actor->mActorName;
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperLeaf(actor, actorName2, info);
}

void ItemDirector::registerSuperLeaf(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    SuperLeaf* p2;
    SuperLeafPool* superLeafPool = mSuperLeafPool;
    s32 createNum = mCreateNum;
    if (superLeafPool->mItemNum == 0) {
        if (createNum == -1) createNum = superLeafPool->mMaxItemNum;
        for (s32 i = 0; i < createNum; i++) {
            p2 = new SuperLeaf(superLeafPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)p2, info);
            al::invalidateFarClipping((al::LiveActor*)p2);
            vcall<void>(p2, 0x18);
            s32 itemNum = superLeafPool->mItemNum;
            if (itemNum < superLeafPool->mMaxItemNum) {
                superLeafPool->mItems[itemNum] = p2;
                superLeafPool->mItemNum++;
            }
        }
    }
    if (superLeafPool->mMaxEntryNum > superLeafPool->mEntryNum) {
        ItemPoolEntry* freeEntry = superLeafPool->mFreeEntry;
        if (freeEntry) {
            superLeafPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = 1;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = superLeafPool->mEntryNum;
        if (entryNum < superLeafPool->mMaxEntryNum) {
            superLeafPool->mEntries[entryNum] = freeEntry;
            superLeafPool->mEntryNum++;
        }
    }
}

void ItemDirector::registerSuperLeafSpecial(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info)
{
    SuperLeafSpecial* p2;
    SuperLeafSpecialPool* superLeafSpecialPool = mSuperLeafSpecialPool;
    s32 createNum = mCreateNum;
    if (superLeafSpecialPool->mItemNum == 0) {
        if (createNum == -1) createNum = superLeafSpecialPool->mMaxItemNum;
        for (s32 i = 0; i < createNum; i++) {
            p2 = new SuperLeafSpecial(superLeafSpecialPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)p2, info);
            al::invalidateFarClipping((al::LiveActor*)p2);
            vcall<void>(p2, 0x18);
            s32 itemNum = superLeafSpecialPool->mItemNum;
            if (itemNum < superLeafSpecialPool->mMaxItemNum) {
                superLeafSpecialPool->mItems[itemNum] = p2;
                superLeafSpecialPool->mItemNum++;
            }
        }
    }
    if (superLeafSpecialPool->mMaxEntryNum > superLeafSpecialPool->mEntryNum) {
        ItemPoolEntry* freeEntry = superLeafSpecialPool->mFreeEntry;
        if (freeEntry) {
            superLeafSpecialPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = 1;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = superLeafSpecialPool->mEntryNum;
        if (entryNum < superLeafSpecialPool->mMaxEntryNum) {
            superLeafSpecialPool->mEntries[entryNum] = freeEntry;
            superLeafSpecialPool->mEntryNum++;
        }
    }
}

void ItemDirector::registerPopCoin(al::LiveActor* actor, const char* actorName, s32 num, const al::ActorInitInfo& info)
{
    CoinPopUp* p2;
    CoinPopUpPool* popCoinPool = mPopCoinPool;
    if (popCoinPool->mItemNum == 0) {
        s32 maxItemNum = popCoinPool->mMaxItemNum;
        for (s32 i = 0; i < maxItemNum; i++) {
            p2 = new CoinPopUp(popCoinPool->mItemName);
            al::initActorNoPlacementInfo((al::LiveActor*)p2, info);
            al::invalidateFarClipping((al::LiveActor*)p2);
            vcall<void>(p2, 0x18);
            s32 itemNum = popCoinPool->mItemNum;
            if (itemNum < popCoinPool->mMaxItemNum) {
                popCoinPool->mItems[itemNum] = p2;
                popCoinPool->mItemNum++;
            }
        }
    }
    if (popCoinPool->mMaxEntryNum > popCoinPool->mEntryNum) {
        ItemPoolEntry* freeEntry = popCoinPool->mFreeEntry;
        if (freeEntry) {
            popCoinPool->mFreeEntry = (ItemPoolEntry*)freeEntry->mActor;
            freeEntry->mActor = actor;
            freeEntry->mActorName = actorName;
            freeEntry->mRemainingNum = num;
            field<s32>(freeEntry, 0xC) = 0;
        }
        s32 entryNum = popCoinPool->mEntryNum;
        if (entryNum < popCoinPool->mMaxEntryNum) {
            popCoinPool->mEntries[entryNum] = freeEntry;
            popCoinPool->mEntryNum++;
        }
    }
}

const char* al::getModelName(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelName;
}

void rp::appearPopCoins(al::LiveActor* actor, const sead::Vector3f& pos, const sead::Vector3f& gravity, const sead::Vector3f& trans, f32 speedUp, s32 num, sead::Quatf* quat)
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f dir;
    sead::Vector3f velocity;
    sead::Vector3f vector;
    f32 speedH;
    s32 i;
    f32 upSpeed = speedUp;
    dir = *&sead::Vector3f::ez;
    if (quat) al::calcFrontDirByQuat(&dir, *quat);
    if (al::isInWater(pos)) {
        speedH = 0.67499995f;
    } else {
        speedH = 0.15f;
    }
    if (num == 1) {
        speedH = 0.0f;
        i = 0;
    } else {
        i = 0;
        if (num <= 0) return;
    }
    do {
        al::rotateVectorDegreeY(&dir, 360.0f / (f32)num);
        bool v4 = al::isInWater(pos);
        f32 x19 = gravity.x;
        if (v4) upSpeed *= 1.5f;
        f32 x20 = -gravity.y;
        f32 x21 = -gravity.z;
        vector2.x = -x19;
        vector2.y = x20;
        vector2.z = x21;
        vector.setMul(vector2, upSpeed);
        vector3 = vector;
        vector6.setMul(dir, speedH);
        vector5 = vector6;
        vector4.setAdd(vector3, vector5);
        velocity = vector4;
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj, 0x50) == 0 || !((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainPopCoin(actor)) break;
        (((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor))->appearPopUp(trans, velocity, false);
        i++;
    } while (i < num);
}

void rp::boundFireBall(al::HitSensor* sensor, const sead::Vector3f& position, const sead::Vector3f& normal)
{
    rp::boundFireBall(sensor->mParentActor, position, normal);
}

// Up from a floor, down from a ceiling and mirrored from a wall.
void rp::boundFireBall(al::LiveActor* fireBall, const sead::Vector3f& position, const sead::Vector3f& normal)
{
    f32 velocityY;
    sead::Vector3f* velocity;
    field<u8>(fireBall, 0x70) = 1;
    f32 normalUp = normal.x * sFireBallBoundUpDir.x + normal.y * sFireBallBoundUpDir.y + normal.z * sFireBallBoundUpDir.z;
    if (normalUp <= 0.70710677f) {
        if (normalUp >= -0.70710677f) {
            rp::reflectFireBall(fireBall, normal, position);
            return;
        }
        velocity = al::getVelocityPtr(fireBall);
        velocityY = 0.0f;
    } else {
        al::startSeByName(&((al::IUseAudioKeeper&)*fireBall), "SePmFireBound");
        velocity = al::getVelocityPtr(fireBall);
        velocityY = 30.0f;
    }
    velocity->y = velocityY;
}

void CoinPopUp::appearPopUp(const sead::Vector3f& trans, const sead::Vector3f& dir, bool isCountUp)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x9;
    al::LiveActor::appear();
    al::setTrans(this, trans);
    if (al::isInWater(al::getTrans(this))) {
        x9 = 20.0f;
    } else {
        x9 = 50.0f;
    }
    vector2.setMul(dir, x9);
    vector = vector2;
    al::setVelocity(this, vector);
    al::resetPosition(this);
    mLifeTimer->start(0x12C);
    al::startHitReaction(this, "\203\122\203\103\203\223\203\174\203\142\203\166\203\101\203\142\203\166" /* コインポップアップ */);
    al::invalidateHitSensors(this);
    al::onCollide(this);
    mIsCountUp = isCountUp;
    al::setNerve(this, &sCoinPopUpNrvPopUp);
}

CoinPopUp* ItemDirector::getPopCoin(al::LiveActor* actor)
{
    CoinPopUp* items;
    CoinPopUpPool* popCoinPool = mPopCoinPool;
    s32 i = 0;
    s32 entryNum = popCoinPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? popCoinPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L3C;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = popCoinPool->mEntries[i];
            if (entries) {
                popCoinPool->mNextItemIndex = (popCoinPool->mNextItemIndex + 1) % popCoinPool->mItemNum;
                s32 remainingNum = entries->mRemainingNum;
                if (remainingNum > 0) entries->mRemainingNum = remainingNum - 1;
                s32 itemNum = popCoinPool->mItemNum;
                s32 j = 0;
                if (itemNum > 0) {
                    for (;;) {
                        CoinPopUp* coinPopUp = (u32)itemNum > (u32)j ? popCoinPool->mItems[j] : NULL;
                        itemNum = popCoinPool->mItemNum;
                        if (coinPopUp->mFlags.mIsDead) break;
                        j++;
                        if (itemNum <= j) goto L36;
                    }
                    if ((u32)itemNum <= (u32)j) goto L3C;
                    items = popCoinPool->mItems[j];
                    return items;
                }
            L36:;
                s32 nextItemIndex = popCoinPool->mNextItemIndex;
                if ((u32)popCoinPool->mItemNum > (u32)nextItemIndex) {
                    items = popCoinPool->mItems[nextItemIndex];
                    return items;
                }
            }
        }
    }
L3C:;
    items = NULL;
    return items;
}

bool ItemDirector::isRemainPopCoin(al::LiveActor* actor)
{
    s32 v;
    CoinPopUpPool* popCoinPool = mPopCoinPool;
    s32 i = 0;
    s32 entryNum = popCoinPool->mEntryNum;
    if (entryNum > 0) {
        for (;;) {
            ItemPoolEntry* itemPoolEntry = (u32)entryNum > (u32)i ? popCoinPool->mEntries[i] : NULL;
            if (itemPoolEntry->mActor == actor) break;
            i++;
            if (entryNum <= i) goto L1A;
        }
        if ((u32)entryNum > (u32)i) {
            ItemPoolEntry* entries = popCoinPool->mEntries[i];
            if (entries && entries->mRemainingNum > 0) {
                v = 1;
                return v;
            }
        }
    }
L1A:;
    v = 0;
    return v;
}

void al::initJointLocalYRotator(al::LiveActor* actor, f32* degree, const char* jointName)
{
    al::initJointLocalAxisRotator(actor, degree, actor->mModelKeeper->findJointIndex(jointName), 1);
}

void al::initJointLocalAxisRotator(al::LiveActor* actor, f32* degree, s32 jointIndex, s32 axis)
{
    s32 b28[3];
    new (b28) al::LayoutAllocator(sead::Heap::getCurrent());
    al::JointControllerCallback* callback = new al::JointControllerCallback((nw::os::IAllocator*)b28, al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel));
    void* rotator = operator new(16);
    if (rotator) {
        field<s32>(rotator, 0x0) = (s32)callback;
        field<s32>(rotator, 0x4) = (s32)degree;
        field<u8>(rotator, 0x8) = axis;
        field<s32>(rotator, 0xC) = jointIndex;
    }
    s32 v5 = data_003A9838;
    s32 v6 = data_003A983C;
    void* functor = operator new(16);
    if (functor) {
        field<s32>(functor, 0x0) = (s32)data_003D93C4;
        field<s32>(functor, 0x4) = (s32)rotator;
        field<s32>(functor, 0x8) = v5;
        field<s32>(functor, 0xC) = v6;
    }
    field<s32>(callback, 0xC) = (s32)functor;
    nw::gfx::Skeleton* skeleton = al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel);
    skeleton->mPostCalculateCallbacks->pushBack(callback);
}

bool al::turnQuatToDirection(al::LiveActor* actor, const sead::Vector3f& dir, f32 degree)
{
    return al::turnQuatToDirectionH(al::getQuatPtr(actor), dir, degree);
}

void al::rotateQuatLocalAxisDegree(sead::Quatf* outQuat, const sead::Quatf& quat, s32 axis, f32 degree)
{
    sead::Vector3f vector;
    sead::Quatf quatf;
    if (axis == 0) {
        al::rotateVecByQuat(&vector, quat, sead::Vector3f::ex);
    } else if (axis == 1) {
        al::rotateVecByQuat(&vector, quat, sead::Vector3f::ey);
    } else {
        if (axis != 2) return;
        al::rotateVecByQuat(&vector, quat, sead::Vector3f::ez);
    }
    makeQuat(&quatf, &vector, degree * 0.017453292f);
    multiplyQuat(outQuat, &quatf, (sead::Quatf*)&quat);
    sead::normalizeQuat(outQuat);
}

// Doubles its memory when it is full, unless its size is fixed.
void nw::ut::MoveArray::pushBack(void* element)
{
    void* begin2;
    u32 capacityBits = mCapacity;
    if ((s32)(capacityBits & 0x3FFFFFFF) <= (s32)((u8*)mEnd + -(s32)mBegin) >> 2) {
        s32 newCapacity = (s32)(capacityBits & 0x3FFFFFFF) != 0 ? (s32)((capacityBits & 0x3FFFFFFF) << 1) : 1;
        if ((s32)(capacityBits & 0x3FFFFFFF) < newCapacity) {
            nw::os::IAllocator* allocator = mAllocator;
            if (!allocator || (s32)(capacityBits & (s32)0xC0000000) != 0x40000000) return;
            s32 newBuffer = vcall<s32>(allocator, 0x8, newCapacity << 2, 32);
            void** begin = mBegin;
            void** end = mEnd;
            s32 num = 0;
            if (begin != end) {
                s32 v5 = newBuffer;
                do {
                    s32 v6 = v5;
                    if (v6 != 0) begin2 = *begin;
                    begin = &begin[1];
                    if (v6 != 0) field<s32>(v5, 0x0) = (s32)begin2;
                    v5 += 4;
                } while (begin != end);
                num = (s32)((u8*)mEnd + -(s32)mBegin) >> 2;
            }
            void** begin3 = mBegin;
            if (begin3) {
                nw::os::IAllocator* allocator2 = mAllocator;
                vcall<void>(allocator2, 0xC, (s32)begin3);
            }
            mEnd = (void**)(newBuffer + (num << 2));
            mBegin = (void**)newBuffer;
            mCapacity = mCapacity & (s32)0xC0000000 | newCapacity;
        }
    }
    void** end2 = mEnd;
    if (end2) *end2 = element;
    mEnd = &mEnd[1];
}

void sead::SoundPlayerHandle::stopAllSound(s32 fadeFrames)
{
    mSoundPlayer->stopAllSound(fadeFrames);
}

void nw::snd::SoundPlayer::stopAllSound(s32 fadeFrames)
{
    s32 v4;
    nw::ut::internal::LinkListNode* next = mSoundList.mNext;
    s32 v = next != &mSoundList ? 0 : 1;
    if ((v ^ 1) != 0) {
        do {
            nw::ut::internal::LinkListNode* linkListNode = next;
            next = next->mNext;
            ((nw::snd::internal::BasicSound*)((u8*)linkListNode + -0xDC))->stop(fadeFrames);
            v4 = next != &mSoundList ? 0 : 1;
        } while ((v4 ^ 1) != 0);
    }
}

void al::setRailPosToNearestPos(al::LiveActor* actor, const sead::Vector3f& pos)
{
    actor->mRailKeeper->mRailRider->moveToNearestRail(pos);
}

f32 al::getClippingRadius(al::LiveActor* actor)
{
    return al::getLiveActorKit()->mClippingDirector->mActorHolder->getClippingRadius(actor);
}

f32 al::ClippingActorHolder::getClippingRadius(al::LiveActor* actor)
{
    al::ClippingActorInfo* clippingActorInfo = mTargetList->tryFind(actor);
    if (!clippingActorInfo) {
        clippingActorInfo = mDeadList->tryFind(actor);
        if (!clippingActorInfo) {
            clippingActorInfo = mGroupTargetList->tryFind(actor);
            if (!clippingActorInfo) clippingActorInfo = mInvalidList->find(actor, NULL);
        }
    }
    return clippingActorInfo->mRadius;
}

bool al::getByamlKeyBool(const al::ByamlIter& iter, const char* key)
{
    s32 value[1];
    field<u8>(value, 0x0) = 0;
    s32 v = ((al::ByamlIter&)iter).tryGetBoolByKey((bool*)value, key);
    if (v != 0) v = field<s8>(value, 0x0);
    return v;
}

const char* al::getByamlKeyStringOrNULL(const al::ByamlIter& iter, const char* key)
{
    const char* b8;
    b8 = NULL;
    s32 v = ((al::ByamlIter&)iter).tryGetStringByKey(&b8, key);
    if (v != 0) v = (s32)b8;
    return (const char*)v;
}

const char* al::getByamlKeyString(const al::ByamlIter& iter, const char* key)
{
    const char* b8;
    b8 = NULL;
    s32 v = ((al::ByamlIter&)iter).tryGetStringByKey(&b8, key);
    if (v != 0) v = (s32)b8;
    return (const char*)v;
}

void al::startSklAnimForAction(al::LiveActor* actor, const char* animName, const char* actionName, s32 index)
{
    al::ModelCtr* modelCtr = actor->mModelKeeper->mModelCtr;
    modelCtr->mSklAnim->clearBlendAnims();
    modelCtr->mSklAnim->startAnim(animName, index, actionName);
}

void al::AnimPlayerSkl::startAnim(const char* animName, s32 index, const char* actionName)
{
    s32 i;
    al::AnimResource* animResource = mResourceTable->find(animName);
    if (index == 0) mInterpTable->startInterp(mGfxModel->mSkeleton, animName, actionName);
    nw::gfx::TransformAnimEvaluator* animObj = mAnimObj;
    if (!animObj) {
        void* p = (u32)mBlendAnimObjs.mPtrNum > (u32)index ? mBlendAnimObjs.mPtrs[index] : NULL;
        vcall<void>(p, 0x24, (s32)animResource->mResource);
        nw::gfx::TransformAnimEvaluator* animObj2 = mAnimObj;
        if (!animObj2) {
            nw::gfx::AnimInterpolator* blender = mBlender;
            if (!blender) goto L4D;
            animObj2 = (nw::gfx::TransformAnimEvaluator*)blender->mAnimObjectsBegin[index];
            if (!animObj2) goto L4D;
            i = (s32)animObj2->getRuntimeTypeInfo();
            while ((u32)i != (u32)(s32)&sTransformAnimEvaluatorTypeInfo) {
                i = field<s32>(i, 0x0);
                if (i == 0) goto L4D;
            }
        }
        if (animObj2) goto L55;
    L4D:;
        i = (s32)((u32)mBlendAnimObjs.mPtrNum > (u32)index ? mBlendAnimObjs.mPtrs[index] : NULL);
        mBlender->mAnimObjectsBegin[index] = (void*)i;
    L55:;
        if (index == 0) {
            nw::gfx::AnimInterpolator* blender2 = mBlender;
            *blender2->mWeightsBegin = 1.0f;
            *blender2->mNormalizedWeightsBegin = 1.0f;
            blender2->mIsWeightDirty = true;
            i = 1;
            if (mBlendAnimObjs.mPtrNum > 1) {
                do {
                    nw::gfx::AnimInterpolator* blender3 = mBlender;
                    blender3->mWeightsBegin[i] = 0.0f;
                    f32* p2 = &blender3->mNormalizedWeightsBegin[i];
                    i++;
                    *p2 = 0.0f;
                    blender3->mIsWeightDirty = true;
                } while (mBlendAnimObjs.mPtrNum > i);
            }
        }
    } else {
        animObj->changeAnim((nw::anim::ResAnim*)animResource->mResource);
        nw::gfx::SkeletalModel* gfxModel = mGfxModel;
        nw::gfx::AnimBinding* animBinding = gfxModel->mAnimBinding;
        s32 skeletalAnimGroupIndex = gfxModel->mSkeletalAnimGroupIndex;
        s32 maxAnimObjectNumPerGroup = animBinding->mMaxAnimObjectNumPerGroup;
        void** animObjectsBegin = animBinding->mAnimObjectsBegin;
        i = skeletalAnimGroupIndex * maxAnimObjectNumPerGroup;
        if (!animObjectsBegin[i]) {
            nw::gfx::TransformAnimEvaluator* animObj3 = mAnimObj;
            if (skeletalAnimGroupIndex >= 0 && skeletalAnimGroupIndex < (s32)((u8*)animBinding->mAnimGroupsEnd + -(s32)animBinding->mAnimGroupsBegin) >> 2 && maxAnimObjectNumPerGroup > 0) animObjectsBegin[i] = animObj3;
        }
    }
    mIsUpdated = true;
    mIsPlaying = true;
}

void al::AnimPlayerSkl::clearBlendAnims()
{
    if (!mBlender) return;
    s32 ptrNum = mBlendAnimObjs.mPtrNum;
    s32 i = 1;
    if (ptrNum <= 1) return;
    do {
        s32 v = i;
        i++;
        mBlender->mAnimObjectsBegin[v] = NULL;
    } while (i < ptrNum);
}

void al::startMtsAnim(al::LiveActor* actor, const char* animName)
{
    actor->mModelKeeper->mModelCtr->mMtsAnim->startAnim(animName);
}

bool al::AnimPlayerSimple::startAnim(const char* animName)
{
    al::AnimResource* animResource = mResourceTable->find(animName);
    mCurrentResource = animResource;
    nw::gfx::AnimEvaluator* animObj = mAnimObj;
    animObj->changeAnim((nw::anim::ResAnim*)animResource->mResource);
    bindAnim(mAnimObj);
    mIsUpdated = true;
    mIsPlaying = true;
    return true;
}

al::HitSensor* al::getHitSensor(al::LiveActor* actor, const char* name)
{
    return actor->mHitSensorKeeper->getSensor(name);
}

al::HitSensor* al::HitSensorKeeper::getSensor(const char* name)
{
    al::HitSensor* sensors;
    s32 sensorNum = mSensorNum;
    if (sensorNum != 1) {
        s32 i = 0;
        if (sensorNum > 0) {
            while (!al::isEqualString(mSensors[i]->mName, name)) {
                i++;
                if (mSensorNum <= i) return NULL;
            }
            sensors = mSensors[i];
            return sensors;
        }
        return NULL;
    }
    sensors = *mSensors;
    return sensors;
}

bool al::tryStartVisAnimIfExist(al::LiveActor* actor, const char* animName)
{
    al::AnimPlayerSimple* visAnim = actor->mModelKeeper->mModelCtr->mVisAnim;
    if (!visAnim || !visAnim->isAnimExist(animName)) return false;
    actor->mModelKeeper->mModelCtr->mVisAnim->startAnim(animName);
    return true;
}

bool al::tryStartMtsAnimIfExist(al::LiveActor* actor, const char* animName)
{
    al::AnimPlayerSimple* mtsAnim = actor->mModelKeeper->mModelCtr->mMtsAnim;
    if (!mtsAnim || !mtsAnim->isAnimExist(animName)) return false;
    actor->mModelKeeper->mModelCtr->mMtsAnim->startAnim(animName);
    return true;
}

bool al::tryStartMatAnimIfExist(al::LiveActor* actor, const char* animName, s32 index)
{
    al::ModelCtr* modelCtr = actor->mModelKeeper->mModelCtr;
    s32 matAnim = (s32)modelCtr->mMatAnim;
    if (matAnim != 0) {
        matAnim = ((al::AnimPlayerMat*)matAnim)->isAnimExist(animName);
        if (matAnim != 0) {
            modelCtr->mMatAnim->startAnim(animName, index);
            matAnim = 1;
        }
    }
    return matAnim;
}

bool al::tryStartSklAnimIfExist(al::LiveActor* actor, const char* animName, s32 index)
{
    al::AnimPlayerSkl* sklAnim = actor->mModelKeeper->mModelCtr->mSklAnim;
    if (!sklAnim || !sklAnim->isAnimExist(animName)) return false;
    al::ModelCtr* modelCtr = actor->mModelKeeper->mModelCtr;
    if (index == 0) modelCtr->mSklAnim->clearBlendAnims();
    modelCtr->mSklAnim->startAnim(animName, index, NULL);
    return true;
}

bool al::ActorActionKeeper::startActionWithAnim(const char* actionName)
{
    if (!mNerveActionCtrl) {
        al::ActionFlagCtrl* flagCtrl = mFlagCtrl;
        if (flagCtrl) flagCtrl->startAction(actionName);
        al::ActionEffectCtrl* effectCtrl = mEffectCtrl;
        if (effectCtrl) effectCtrl->startAction(actionName);
        if (mSeCtrl) mSeCtrl->startAction(actionName);
        al::ActionBgmCtrl* bgmCtrl = mBgmCtrl;
        if (bgmCtrl) bgmCtrl->startAction(actionName);
        al::ActionPadAndCameraCtrl* padAndCameraCtrl = mPadAndCameraCtrl;
        if (padAndCameraCtrl) padAndCameraCtrl->startAction(actionName);
    }
    al::ActionAnimCtrl* animCtrl = mAnimCtrl;
    if (!animCtrl) return (s32)animCtrl;
    return animCtrl->start(actionName);
}

sead::Matrix34f* al::getJointMtxPtr(al::LiveActor* actor, const char* jointName)
{
    return actor->mModelKeeper->getJointMtxPtr(jointName);
}

void al::startHitReaction(al::LiveActor* actor, const char* reactionName, al::HitSensor* sensor, al::HitSensor* otherSensor)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActorHitReactionCtrl* hitReactionCtrl = actorActionKeeper->mHitReactionCtrl;
        if (hitReactionCtrl) hitReactionCtrl->startReaction(reactionName, NULL, sensor, otherSensor);
    }
}

// Without a matrix the parts follow the parent's base matrix.
al::PartsModel* al::createPartsModel(al::LiveActor* parent, const al::ActorInitInfo& info, const char* name, const char* archiveName, sead::Matrix34f* parentMtx)
{
    al::PartsModel* p2;
    sead::Matrix34f* matrix34f = parentMtx;
    p2 = new al::PartsModel(name);
    if (!matrix34f) matrix34f = parent->getBaseMtx();
    (p2)->initPartsModel(parent, info, archiveName, matrix34f);
    return p2;
}

void al::setShadowLengthAll(al::LiveActor* actor, f32 length)
{
    al::ShadowMask** shadows;
    al::ShadowKeeper* shadowKeeper = actor->mShadowKeeper;
    s32 i = 0;
    s32 shadowNum = shadowKeeper->mShadowNum;
    if (shadowNum > 0) {
        do {
            if ((u32)shadowKeeper->mShadowNum <= (u32)i) {
                shadows = shadowKeeper->mShadows;
            } else {
                s32 maxShadowNum = shadowKeeper->mMaxShadowNum;
                s32 v = shadowKeeper->mFirstIndex + i;
                if (maxShadowNum <= v) v -= maxShadowNum;
                shadows = &shadowKeeper->mShadows[v];
            }
            i++;
            (*shadows)->mSize.y = length;
        } while (i < shadowNum);
    }
}

void alSensorFunction::updateHitSensorsAll(al::LiveActor* actor)
{
    actor->mHitSensorKeeper->update();
}

al::ArrowHitInfo* al::CollisionDirector::getStrikeArrowInfo(s32 index)
{
    return mArrowHitInfoPool->mHitInfos[index];
}

al::HitSensor* al::addHitSensorEnemy(al::LiveActor* actor, const char* name, s32 maxSensorNum, const sead::Vector3f& offset, f32 radius)
{
    al::HitSensorKeeper* hitSensorKeeper = actor->mHitSensorKeeper;
    al::HitSensor* hitSensor = hitSensorKeeper->addSensor(actor, name, cHitSensorType_Enemy, radius, maxSensorNum, al::getTransPtr(actor), NULL, offset);
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mHitSensorDirector->setHitGroup(hitSensor);
    return hitSensor;
}

bool al::RailRider::isReachedEdge()
{
    al::Rail* rail = mRail;
    bool isClosed = rail->mIsClosed;
    if (!mIsGoingToEnd) {
        if (!isClosed) return al::isNearZero(mCoord, 0.001f);
    } else if (!isClosed) {
        return al::isNearZero(mCoord - rail->getTotalLength(), 0.001f);
    }
    return false;
}

void al::RailRider::setCoord(f32 coord)
{
    mCoord = coord;
    f32 x = mRail->normalizeLength(coord);
    mCoord = x;
    mRail->calcPosDir(&mPosition, &mDirection, x);
}

void al::calcRailPosAtCoord(sead::Vector3f* pos, al::LiveActor* actor, f32 coord)
{
    actor->mRailKeeper->mRail->calcPos(pos, coord);
}

void al::Rail::calcPos(sead::Vector3f* pos, f32 coord)
{
    al::RailSection* railPart;
    f32 partCoord;
    railPart = NULL;
    partCoord = 0.0f;
    getIncludedSection(&railPart, &partCoord, coord);
    f32 x = railPart->calcRate(partCoord);
    railPart->calcPos(pos, x);
}

f32 al::getRailTotalLength(al::LiveActor* actor)
{
    return actor->mRailKeeper->mRail->getTotalLength();
}

f32 al::Rail::getTotalLength()
{
    s32 sectionNum = mSectionNum;
    return field<f32>(mSections, sectionNum * 12 - 0x4);
}

void al::RailRider::move()
{
    f32 speed = mSpeed;
    f32 coord = mCoord;
    if (!mIsGoingToEnd) speed = -speed;
    mCoord = coord + speed;
    f32 x = mRail->normalizeLength(coord + speed);
    mCoord = x;
    mRail->calcPosDir(&mPosition, &mDirection, x);
}

const char* al::AnimPlayerSimple::getPlayingAnimName()
{
    al::AnimResource* currentResource = mCurrentResource;
    return currentResource ? currentResource->mName : "";
}

const char* al::getPlayingSklAnimName(al::LiveActor* actor, s32 index)
{
    return actor->mModelKeeper->mModelCtr->mSklAnim->getPlayingAnimName(index);
}

bool al::tryStartMtpAnimIfExist(al::LiveActor* actor, const char* animName)
{
    al::AnimPlayerSimple* mtpAnim = actor->mModelKeeper->mModelCtr->mMtpAnim;
    if (!mtpAnim || !mtpAnim->isAnimExist(animName)) return false;
    actor->mModelKeeper->mModelCtr->mMtpAnim->startAnim(animName);
    return true;
}

// The name of the item follows the prefix in the object's name.
ItemType rp::initItemByObjectName(al::LiveActor* actor, const al::ActorInitInfo& info, const char* prefix)
{
    s32 objectName[2];
    s32 itemName[2];
    ItemType itemType;
    field<s32>(objectName, 0x0) = 0;
    al::tryGetObjectName((const char**)objectName, info);
    if (field<s32>(objectName, 0x0) != 0) {
        u32 prefixLength = strlen(prefix);
        if (prefixLength <= strlen((const char*)field<s32>(objectName, 0x0))) {
            u32 v6 = strlen(prefix);
            sead::constructSafeString(((sead::SafeString*)itemName), (const char*)(field<s32>(objectName, 0x0) + v6));
            itemType = rp::findItemType(((sead::SafeString*)itemName)->cstr());
            goto L22;
        }
    }
    itemType = cItemType_None;
L22:;
    rp::initItem(actor, info, itemType);
    return itemType;
}

bool al::isClosedRail(al::LiveActor* actor)
{
    return actor->mRailKeeper->mRail->mIsClosed;
}

bool al::tryGetTrans(sead::Vector3f* trans, const al::ActorInitInfo& info)
{
    s32 placedTrans[3];
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (!placementInfo->isValid() || !placementInfo->tryGetFloatByKey((f32*)placedTrans, "pos_x") || !placementInfo->tryGetFloatByKey((f32*)((s32)placedTrans + 4), "pos_y") || !placementInfo->tryGetFloatByKey((f32*)((s32)placedTrans + 8), "pos_z")) return false;
    trans->x = field<f32>(placedTrans, 0x0);
    trans->y = field<f32>(placedTrans, 0x4);
    trans->z = field<f32>(placedTrans, 0x8);
    return true;
}

bool rp::isMsgRollingAttack15(u32 msg)
{
    return (s32)msg == 0xF ? 1 : 0;
}

void al::startHitReactionDisappear(al::LiveActor* actor)
{
    al::startHitReaction(actor, "\217\301\226\305" /* 消滅 */);
}

// A level sound that nothing has to hold: its time is endless.
void al::startLevelSeByName(al::IUseAudioKeeper* user, const sead::SafeString& soundName)
{
    al::AudioKeeper* audioKeeper = user->getAudioKeeper();
    audioKeeper->holdSeByName(soundName, NULL, cSeHoldForever);
}

void al::startHitReactionHit(al::LiveActor* actor)
{
    al::startHitReaction(actor, "\226\275\222\206" /* 命中 */);
}

void al::initJointLocalZRotator(al::LiveActor* actor, f32* degree, const char* jointName)
{
    al::initJointLocalAxisRotator(actor, degree, actor->mModelKeeper->findJointIndex(jointName), 2);
}

void rp::appearPopCoinsRandom(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Vector3f& dir, s32 num, f32 range, bool isCountUp)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    for (s32 i = 0; i < num; i++) {
        al::getRandomVector(&vector, range);
        vector3.setAdd(dir, vector);
        vector2 = vector3;
        if (al::normalizeOrZero(&vector2)) {
            vector2.x = sead::Vector3f::ey.x;
            vector2.y = flt((s32)data_004305D8);
            vector2.z = data_004305DC;
        }
        al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
        if (field<u8>(iSceneObj, 0x50) != 0 && ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainPopCoin(actor)) (((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor))->appearPopUp(trans, vector2, isCountUp);
    }
}

void al::initActorSeKeeper(al::LiveActor* actor, const sead::SafeString& userName, s32 maxSeNum)
{
    al::ActorSeInfo actorSeInfo;
    actorSeInfo.mUserName.mStringTop = userName.mStringTop;
    actorSeInfo.mMaxSeNum = maxSeNum;
    al::initActorAudioKeeper(actor, actorSeInfo);
}

// One step for each object that the placement links as a child.
void rp::createChildSteps(const al::ActorInitInfo& info, al::LiveActor* parent)
{
    s32 name[3];
    s32 childNum = al::calcLinkChildNum(info);
    for (s32 i = 0; i < childNum; i++) {
        void* childStep = operator new(0x70);
        if (childStep) {
            new (((sead::SafeString*)name)) sead::SafeString("\216\161\213\237\221\253\217\352" /* 子供足場 */);
            new (childStep) al::MapObjActor((*(sead::SafeString*)name));
            field<s32>(childStep, 0x60) = (s32)parent;
            field<s32>(childStep, 0x0) = (s32)data_003D47CC;
            field<s32>(childStep, 0x4) = (s32)data_003D4834;
            field<s32>(childStep, 0x8) = (s32)data_003D4840;
            field<s32>(childStep, 0xC) = (s32)data_003D4854;
            s32 x9 = bits(sead::Vector3f::zero.x);
            s32 y = bits(sead::Vector3f::zero.y);
            field<s32>(childStep, 0x6C) = bits(sead::Vector3f::zero.z);
            field<s32>(childStep, 0x64) = x9;
            field<s32>(childStep, 0x68) = y;
        }
        al::initLinksActor((al::LiveActor*)childStep, info, i);
    }
}

void al::rotateVectorDegree(sead::Vector3f* vec, const sead::Vector3f& axis, f32 degree)
{
    sead::Quatf quatf;
    f32 z;
    f32 y;
    f32 w;
    f32 x = flt((s32)data_00430504);
    f32 x2 = data_00430508;
    f32 x3 = flt((s32)data_0043050C);
    quatf.x = sead::Quatf::unit.x;
    quatf.y = x;
    quatf.z = x2;
    quatf.w = x3;
    makeQuat(&quatf, (sead::Vector3f*)&axis, degree * 0.017453292f);
    z = vec->z;
    y = quatf.y;
    f32 y2 = vec->y;
    f32 x8 = vec->x;
    f32 z2 = quatf.z;
    f32 x9 = quatf.x;
    w = quatf.w;
    f32 x10 = y * z - z2 * y2 + w * x8;
    f32 x11 = z2 * x8 - x9 * z + w * y2;
    f32 x12 = x9 * y2 - y * x8 + w * z;
    f32 x13 = -(x9 * x8) - y * y2 - z2 * z;
    vec->x = x10 * w - x11 * z2 + x12 * y - x13 * x9;
    vec->y = x11 * quatf.w + x10 * quatf.z - x12 * quatf.x - x13 * quatf.y;
    vec->z = x11 * quatf.x - x10 * quatf.y + x12 * quatf.w - x13 * quatf.z;
}

void rp::appearCountUpCoin(al::LiveActor* actor, const sead::Vector3f& trans)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x50) == 0) return;
    CountUpCoin* countUpCoin = ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getCountUpCoin(actor);
    al::setTrans(countUpCoin, trans);
    al::resetPosition(countUpCoin);
    countUpCoin->appearCountUp(0);
}

bool al::tryGetArg4(s32* arg, const al::ActorInitInfo& info)
{
    s32 b18;
    s32 v3;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    if (placementInfo->isValid() && placementInfo->tryGetIntByKey(&b18, "Arg4")) {
        s32 v2 = b18;
        if (v2 != -1) {
            v3 = 1;
            *arg = v2;
            return v3;
        }
    }
    v3 = 0;
    return v3;
}

void al::setQuatRotatedLocalAxisDegree(al::LiveActor* actor, const sead::Quatf& quat, s32 axis, f32 degree)
{
    al::rotateQuatLocalAxisDegree(al::getQuatPtr(actor), quat, axis, degree);
}

f32 al::calcNerveSmoothRate(al::IUseNerve* user, s32 stepNum)
{
    return al::calcSmoothRate(al::calcNerveRate(user, stepNum));
}

f32 al::calcSmoothRate(f32 rate)
{
    return (3.0f - rate * 2.0f) * rate * rate;
}

f32 al::getRailCoord(al::LiveActor* actor)
{
    return actor->mRailKeeper->mRailRider->mCoord;
}

// No camera without a CameraId in the placement.
al::CameraTicket* al::initObjectCamera(al::LiveActor* actor, const al::ActorInitInfo& info, const char* cameraName)
{
    s32 v = rp::getCameraIdArg(info);
    if (v < 0) return NULL;
    return al::initObjectCamera(actor, v, cameraName);
}

void rp::appearItemSuperLeaf(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 superLeafSpecial;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x51) == 0) {
        superLeafSpecial = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeaf(actor);
        if (superLeafSpecial == 0) goto L19;
    } else {
        superLeafSpecial = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperLeafSpecial(actor);
        if (superLeafSpecial == 0) goto L19;
    }
    superLeafSpecial += 0x60;
L19:;
    vcall<void>(superLeafSpecial, 0xC, (s32)&trans, (s32)&quat);
}

void rp::appearItemKinokoSuper(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
    if (kinokoSuper != 0) kinokoSuper += 0x60;
    vcall<void>(kinokoSuper, 0xC, (s32)&trans, (s32)&quat);
}

void al::expandClippingRadiusByShadowLength(al::LiveActor* actor, sead::Vector3f* clippingTrans, f32 shadowLength)
{
    sead::Vector3f vector2;
    sead::Vector3f offset;
    sead::Vector3f trans;
    sead::Vector3f vector;
    sead::Vector3f* vector3f = &al::getTrans(actor);
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    trans.z = vector3f->z;
    trans.x = x;
    trans.y = y;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    f32 oldRadius = liveActorKit->mClippingDirector->mActorHolder->getClippingRadius(actor);
    if (!(shadowLength <= oldRadius)) {
        if (!clippingTrans) {
            f32 x2 = oldRadius;
            if (!(x2 > shadowLength)) x2 = shadowLength;
            al::setClippingInfo(actor, NULL, x2);
            return;
        }
        f32 newRadius = (shadowLength + oldRadius) * 0.5f;
        vector.setMul(al::getGravity(actor), newRadius - oldRadius);
        offset = vector;
        vector2.setAdd(trans, offset);
        *clippingTrans = vector2;
        al::setClippingInfo(actor, clippingTrans, newRadius);
    }
}

bool al::tryGetArg(s32* arg, const al::ActorInitInfo& info, s32 index)
{
    s32 value[2];
    s32 v4;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    sead::FormatFixedSafeString<32> keyBuffer("Arg%d", index);
    const char* key = keyBuffer.cstr();
    if (placementInfo->isValid() && placementInfo->tryGetIntByKey((s32*)value, key)) {
        s32 v3 = field<s32>(value, 0x0);
        if (v3 != -1) {
            v4 = 1;
            *arg = v3;
            return v4;
        }
    }
    v4 = 0;
    return v4;
}

f32 rp::getCoinRotateY()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CoinRotater);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x60);
    return field<f32>(iSceneObj, 0x64);
}

void rp::setQuatCoinRotateY(al::LiveActor* actor, const sead::Quatf& quat, f32 offsetDegree)
{
    al::setQuatRotatedYDirDegree(actor, quat, rp::getCoinRotateY() + offsetDegree);
}

void al::setQuatRotatedYDirDegree(al::LiveActor* actor, const sead::Quatf& quat, f32 degree)
{
    al::rotateQuatYDirDegree(al::getQuatPtr(actor), quat, degree);
}

void* al::getActorParam(al::LiveActor* actor, const char* paramName)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActorParamHolder* paramHolder = actorActionKeeper->mParamHolder;
        if (paramHolder) return paramHolder->findParam(paramName);
    }
    return (void*)data_003A9868;
}

al::JointLookAtController* al::initJointLookAtController(al::LiveActor* actor, s32 num)
{
    s32 b28[3];
    al::JointLookAtController* controller;
    new (b28) al::LayoutAllocator(sead::Heap::getCurrent());
    al::JointControllerCallback* callback = new al::JointControllerCallback((nw::os::IAllocator*)b28, al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel));
    controller = new al::JointLookAtController(num, actor->getBaseMtx());
    f32 x17 = data_003A9850;
    f32 x18 = data_003A9854;
    void* functor = operator new(16);
    if (functor) {
        field<s32>(functor, 0x4) = (s32)controller;
        field<f32>(functor, 0x8) = x17;
        field<f32>(functor, 0xC) = x18;
        field<s32>(functor, 0x0) = (s32)data_003D93AC;
    }
    field<s32>(callback, 0xC) = (s32)functor;
    nw::gfx::Skeleton* skeleton = al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel);
    skeleton->mPostCalculateCallbacks->pushBack(callback);
    return controller;
}

al::SwitchOnAreaGroup* al::createSwitchOnAreaGroup(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    al::AreaObjGroup* areaObjGroup = al::createLinkAreaGroup(actor, info, "SwitchOnArea", "\216\161\213\237\203\130\203\103\203\142\203\140On\203\107\203\212\203\101\203\117\203\213\201\133\203\166" /* 子供スイッチOnエリアグループ */, "\216\161\213\237\203\130\203\103\203\142\203\140On\203\107\203\212\203\101" /* 子供スイッチOnエリア */);
    al::AreaObjGroup* areaObjGroup2 = areaObjGroup;
    if (areaObjGroup2) {
        areaObjGroup = (al::AreaObjGroup*)operator new(4);
        if (areaObjGroup) areaObjGroup->mName = (const char*)areaObjGroup2;
    }
    return (al::SwitchOnAreaGroup*)areaObjGroup;
}

al::SwitchKeepOnAreaGroup* al::createSwitchKeepOnAreaGroup(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    al::AreaObjGroup* areaObjGroup = al::createLinkAreaGroup(actor, info, "SwitchKeepOnArea", "\216\161\213\237\203\130\203\103\203\142\203\140\203\114\201\133\203\166\203\107\203\212\203\101\203\117\203\213\201\133\203\166" /* 子供スイッチキープエリアグループ */, "\216\161\213\237\203\130\203\103\203\142\203\140\203\114\201\133\203\166\203\107\203\212\203\101" /* 子供スイッチキープエリア */);
    al::AreaObjGroup* areaObjGroup2 = areaObjGroup;
    if (areaObjGroup2) {
        areaObjGroup = (al::AreaObjGroup*)operator new(16);
        if (areaObjGroup) {
            areaObjGroup->mAreaObjs = NULL;
            areaObjGroup->mName = (const char*)areaObjGroup2;
            areaObjGroup->mAreaObjNum = 0;
            al::AreaObjGroup* areaObjGroup3 = areaObjGroup;
            areaObjGroup->mMaxAreaObjNum = 0;
            s32 areaObjNum = areaObjGroup2->mAreaObjNum;
            areaObjGroup3->mAreaObjNum = areaObjNum;
            if (areaObjNum > 0) areaObjGroup3->mAreaObjs = (al::AreaObj**)operator new[](areaObjNum << 2);
            areaObjGroup = areaObjGroup3;
        }
    }
    return (al::SwitchKeepOnAreaGroup*)areaObjGroup;
}

void al::initJointLocalXRotator(al::LiveActor* actor, f32* degree, const char* jointName)
{
    al::initJointLocalAxisRotator(actor, degree, actor->mModelKeeper->findJointIndex(jointName), 0);
}

void al::initHitSensor(al::LiveActor* actor, s32 num)
{
    actor->mHitSensorKeeper = new al::HitSensorKeeper(num);
}

sead::Vector3f* al::getRotatePtr(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    return (sead::Vector3f*)vcall<s32>(poseKeeper, 0x18);
}

void al::rotateQuatYDirRandomDegree(al::LiveActor* actor)
{
    sead::Quatf* quatf = al::getQuatPtr(actor);
    al::rotateQuatYDirDegree(quatf, *quatf, al::getRandomDegree());
}

void rp::appearPopCoin(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Vector3f& dir, bool isCountUp)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x50) == 0 || !((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainPopCoin(actor)) return;
    (((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor))->appearPopUp(trans, dir, isCountUp);
}

f32 al::getSensorRadius(al::LiveActor* actor)
{
    al::HitSensor* sensor = actor->mHitSensorKeeper->getSensor(NULL);
    return sensor->mRadius;
}

void al::makeMtxUpSidePos(sead::Matrix34f* mtx, const sead::Vector3f& up, const sead::Vector3f& side, const sead::Vector3f& pos)
{
    al::makeMtxRotateUpFront(mtx, up, side);
    mtx->m[0][3] = pos.x;
    mtx->m[1][3] = pos.y;
    mtx->m[2][3] = pos.z;
}

// The second functor is taken when the object's Arg0 is set.
void rp::initItemAppearByStageSwitch(al::LiveActor* actor, const al::ActorInitInfo& info, const al::FunctorBase& onAppear, const al::FunctorBase& onAppearByArg)
{
    s32 b18[1];
    al::IUseStageSwitch* iUseStageSwitch;
    al::FunctorBase* functorBase;
    field<s32>(b18, 0x0) = (s32)&onAppearByArg;
    bool v = al::isPlaced(info);
    if (v) {
        field<u8>(b18, 0x0) = 0;
        al::tryGetArg0((bool*)b18, info);
        if (field<u8>(b18, 0x0) == 0) {
            iUseStageSwitch = actor ? &((al::IUseStageSwitch&)*actor) : NULL;
            functorBase = (al::FunctorBase*)&onAppear;
        } else {
            iUseStageSwitch = actor ? &((al::IUseStageSwitch&)*actor) : NULL;
            functorBase = (al::FunctorBase*)&onAppearByArg;
        }
        bool v4 = al::listenStageSwitchOnAppear(iUseStageSwitch, *functorBase);
        if (!v4) {
            actor->makeActorAppeared();
            return;
        }
    }
    actor->makeActorDead();
}

bool al::tryStartActionIfExist(al::LiveActor* actor, const char* actionName)
{
    s32 isStarted;
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActionAnimCtrl* animCtrl = actorActionKeeper->mAnimCtrl;
        if (animCtrl && animCtrl->isExistAction(actionName)) {
            actor->mActorActionKeeper->startActionWithAnim(actionName);
            isStarted = 1;
            return isStarted;
        }
    }
    s32 isSklStarted = al::tryStartSklAnimIfExist(actor, actionName, 0);
    s32 isMatStarted = al::tryStartMatAnimIfExist(actor, actionName, 0);
    s32 isMclStarted = al::tryStartMclAnimIfExist(actor, actionName);
    s32 isMtpStarted = al::tryStartMtpAnimIfExist(actor, actionName);
    s32 isMtsStarted = al::tryStartMtsAnimIfExist(actor, actionName);
    isStarted = al::tryStartVisAnimIfExist(actor, actionName) | (isSklStarted | isMatStarted | isMclStarted | isMtpStarted | isMtsStarted);
    if (isStarted != 0) {
        al::ActorActionKeeper* actorActionKeeper2 = actor->mActorActionKeeper;
        if (actorActionKeeper2) actorActionKeeper2->startActionWithAnim(actionName);
        return true;
    }
    return isStarted;
}

void makeRotation(sead::Matrix34f* out, sead::Quatf* quat)
{
    f32 y = quat->y;
    f32 x = quat->x;
    f32 z = quat->z;
    f32 w = quat->w;
    f32 x2 = x * y * 2.0f;
    f32 x3 = x * z * 2.0f;
    f32 x4 = 1.0f - 2.0f * (x * x);
    f32 x5 = y * z * 2.0f;
    out->m[0][0] = 1.0f - 2.0f * (y * y) - 2.0f * (z * z);
    out->m[0][1] = x2 - 2.0f * (w * z);
    out->m[0][2] = x3 + 2.0f * (w * y);
    out->m[0][3] = 0.0f;
    out->m[1][0] = x2 + 2.0f * (w * z);
    out->m[1][1] = x4 - 2.0f * (z * z);
    out->m[1][2] = x5 - 2.0f * (w * x);
    out->m[1][3] = 0.0f;
    out->m[2][0] = x3 - 2.0f * (w * y);
    out->m[2][1] = x5 + 2.0f * (w * x);
    out->m[2][2] = x4 - 2.0f * (y * y);
    out->m[2][3] = 0.0f;
}

void makeQuat(sead::Quatf* out, sead::Vector3f* axis, f32 angle)
{
    f32 halfAngle = angle * 0.5f;
    f32 cosHalf = cosF(halfAngle);
    f32 sinHalf = sinF(halfAngle);
    f32 x10 = axis->x;
    f32 y = axis->y;
    f32 z = axis->z;
    out->w = cosHalf;
    out->z = z * sinHalf;
    out->x = x10 * sinHalf;
    out->y = y * sinHalf;
}

bool al::tryGetArg1(f32* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgF32(arg, *info.mPlacementInfo, "Arg1");
}

void DemoSceneObjHolder::setPlayerFigure(s32 figure)
{
    DemoPlayer* player = mPlayer;
    if (!player) return;
    player->setFigure(figure, 0, 0);
}

s32 rp::getPlayerFigure()
{
    al::LiveActor* playerActor = getPlayerActor();
    return field<s32>(field<s32>(field<s32>(playerActor, 0x74), 0x40), 0x0);
}

// A negative figure takes the player's own; the objects are those of DemoSceneObjInfo in the stage's archive.
DemoSceneObjHolder* rp::createDemoSceneObjHolder(const char* stageName, const al::ActorInitInfo& info, s32 playerFigure, al::LiveActor* playerModel, bool isUseModelHolder)
{
    s32 stagePath[35];
    DemoSceneObjHolder* p2;
    p2 = new DemoSceneObjHolder();
    s32 figure = rp::getStartPlayerFigure();
    field<s32>(stagePath, 0x4) = (s32)stagePath + 0xC;
    field<s32>(stagePath, 0x8) = 128;
    s32 v4 = field<s32>(stagePath, 0x4) - 1;
    if (playerFigure >= 0) figure = playerFigure;
    field<u8>(v4, 0x80) = 0;
    field<u8>(stagePath, 0xC) = 0;
    field<s32>(stagePath, 0x0) = (s32)data_003D7ABC;
    al::makeStageDataArchivePath((sead::BufferedSafeString*)stagePath, stageName, 1, "Map");
    if (al::isExistArchive(*(sead::SafeString*)stagePath)) {
        al::Resource* resource = al::findOrCreateResource(*(sead::SafeString*)stagePath);
        al::ByamlIter byamlIter;
        if (al::tryGetPlacementInfo(&byamlIter, resource, "DemoSceneObjInfo")) (p2)->init(byamlIter, info, figure, playerModel, isUseModelHolder);
    }
    return p2;
}

bool al::listenStageSwitchOnAppear(al::IUseStageSwitch* user, const al::FunctorBase& onAppear)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchListener* p2;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_Appear);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return false;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    if (stageSwitchAccesser && stageSwitchAccesser->FUN_0024e734()) {
        p2 = new al::StageSwitchListener();
        (p2)->setOnFunctor(onAppear);
        al::LiveActorKit* liveActorKit = al::getLiveActorKit();
        liveActorKit->mStageSwitchDirector->registerListener(p2, stageSwitchAccesser);
        return true;
    }
    return false;
}

void LifeTimer::start(s32 time)
{
    mIsEnd = false;
    mBlinkStartTime = 0x5A;
    mIsSteadyBlink = false;
    mTime = time;
}

void al::moveTransLocalAxis(al::LiveActor* actor, s32 axis, f32 distance)
{
    sead::Vector3f vector;
    sead::Quatf* quatf = &al::getQuat(actor);
    sead::Vector3f* vector3f = &al::getTrans(actor);
    al::calcQuatLocalAxis(&vector, *quatf, axis);
    al::getTransPtr(actor)->setMulAdd(distance, vector, *vector3f);
}

void al::updatePoseQuat(al::LiveActor* actor, const sead::Quatf& quat)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x34, (s32)&quat);
}

al::AudioKeeper* al::createAudioKeeper(const sead::SafeString& userName, s32 maxSeNum)
{
    al::AudioKeeper* p3;
    al::ActorSeInfo actorSeInfo;
    actorSeInfo.mUserName.mStringTop = userName.mStringTop;
    actorSeInfo.mMaxSeNum = maxSeNum;
    p3 = new al::AudioKeeper(userName, maxSeNum);
    (p3)->initSource2D(actorSeInfo);
    return p3;
}

al::Se* al::startSeByName(al::IUseAudioKeeper* user, const sead::SafeString& soundName)
{
    return user->getAudioKeeper()->startSeByName(soundName, 0);
}

al::Se* al::AudioKeeper::startSeByName(const sead::SafeString& soundName, s32 param)
{
    s32 v2 = al::getSoundId(soundName);
    return startSeCore(v2, mActionHolder->tryFindSeProperty(v2), -1, (const char*)param, 0);
}

// Every hundredth coin adds a life.
void rp::addCoin()
{
    sead::Vector3f vector;
    sead::Vector3f effectPos;
    f32 y;
    f32 z;
    if (rp::addCoin_00138B60()) {
        sead::Vector3f* vector3f = &rp::getPlayerTrans();
        vector.x = 0.0f;
        vector.y = 100.0f;
        vector.z = 0.0f;
        effectPos.setAdd(*vector3f, vector);
        f32 x5 = effectPos.x;
        y = effectPos.y;
        z = effectPos.z;
        rp::addPlayerLeft(1);
        rp::startOneUpLayout(x5, y, z);
        rp::startCounterPlayerLeftFlash();
    }
    rp::flashCounterCoin();
}

// It dies on floors whose code is 2 or 3 as well.
bool rp::killByDeathAreaOrFloorCode(al::LiveActor* actor)
{
    if (!al::killIfInDeathArea(actor)) {
        if (!al::isCollided(actor) || (!rp::isCollidedFloorCode2(actor) && !rp::isCollidedFloorCode3(actor))) return false;
        actor->kill();
    }
    al::startHitReactionDeath(actor);
    return true;
}

void al::rotateVectorDegreeY(sead::Vector3f* vec, f32 degree)
{
    sead::Vector3f vector;
    vector.x = 0.0f;
    vector.y = 1.0f;
    vector.z = 0.0f;
    al::rotateVectorDegree(vec, vector, degree);
}

void al::startMclAnim(al::LiveActor* actor, const char* animName)
{
    actor->mModelKeeper->mModelCtr->mMclAnim->startAnim(animName);
}

void al::setMclAnimFrameRate(al::LiveActor* actor, f32 frameRate)
{
    actor->mModelKeeper->mModelCtr->mMclAnim->setFrameRate(frameRate);
}

void al::setMclAnimFrame(al::LiveActor* actor, f32 frame)
{
    actor->mModelKeeper->mModelCtr->mMclAnim->setFrame(frame);
}

void al::calcDirBetweenSensorsH(sead::Vector3f* dir, al::HitSensor* from, al::HitSensor* to)
{
    dir->setSub(to->mPosition, from->mPosition);
    dir->y = 0.0f;
    al::normalizeOrZero(dir);
}

bool al::isRailReachedEdge(al::LiveActor* actor)
{
    return actor->mRailKeeper->mRailRider->isReachedEdge();
}

bool al::moveSyncRail(al::LiveActor* actor, f32 speed)
{
    al::RailRider* railRider = actor->mRailKeeper->mRailRider;
    railRider->mSpeed = speed;
    railRider->move();
    s32 v4 = actor->mRailKeeper->mRailRider->isReachedEdge();
    al::setTrans(actor, actor->mRailKeeper->mRailRider->mPosition);
    return v4;
}

void al::validateShadow(al::LiveActor* actor, const char* shadowName)
{
    al::ShadowMask* shadowMask = actor->mShadowKeeper->findShadow(shadowName);
    if (shadowMask) {
        shadowMask->setInvalid(false);
        if (!actor->mFlags.mIsDead && shadowMask->mFlags.mIsDead) shadowMask->appear();
    }
}

void al::invalidateShadow(al::LiveActor* actor, const char* shadowName)
{
    al::ShadowMask* shadowMask = actor->mShadowKeeper->findShadow(shadowName);
    if (!shadowMask) return;
    shadowMask->setInvalid(true);
}

void WooGanSand::walkToTarget(s32 speedType)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 z;
    f32 moveAccel = 0.0f;
    f32 moveFriction = moveAccel;
    f32 turnDegree = moveAccel;
    if (speedType == 0) {
        moveFriction = 0.9f;
        moveAccel = 2.0f;
        turnDegree = 5.5f;
    } else if (speedType == 1) {
        moveFriction = 0.9f;
        moveAccel = 1.8f;
        turnDegree = 4.8f;
    } else if (speedType == 2) {
        moveFriction = 0.85f;
    }
    al::walkAndTurnToTarget(this, mTargetPos, false, moveAccel, 1.0f, moveFriction, turnDegree);
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x8 = vector3f->x;
    f32 y = vector3f->y;
    vector2.z = vector3f->z;
    vector2.x = x8;
    vector2.y = y;
    vector.setSub(mTargetPos, vector2);
    f32 x13 = vector.x;
    z = vector.z;
    mTargetDistance = __builtin_sqrtf(x13 * x13 + z * z);
}

void al::getRandomVector(sead::Vector3f* vec, f32 range)
{
    f32 x = -range + sGlobalRandom->getF32() * (range + range);
    f32 x2 = -range + sGlobalRandom->getF32() * (range + range);
    f32 x3 = sGlobalRandom->getF32();
    vec->x = x;
    vec->y = x2;
    vec->z = -range + x3 * (range + range);
}

bool rp::trySetShadowLengthByArg(al::LiveActor* actor, const al::ActorInitInfo& info, s32 argIndex, sead::Vector3f* clippingTrans, bool isKeepShown)
{
    sead::Vector3f size;
    f32 shadowLength;
    if (al::isExistShadow(actor)) {
        sead::Vector3f* vector3f = al::getShadowSize(actor, 0);
        f32 x = vector3f->x;
        f32 y = vector3f->y;
        size.z = vector3f->z;
        size.x = x;
        size.y = y;
        shadowLength = -1.0f;
        al::tryGetArg(&shadowLength, info, argIndex);
        if (!(shadowLength <= 0.0f)) {
            al::showShadow(actor);
            size.y = shadowLength;
            al::setShadowSize(actor, size, 0);
            sead::Vector3f* vector3f2 = al::getShadowSize(actor, 0);
            f32 y2 = vector3f2->y;
            al::expandClippingRadiusByShadowLength(actor, clippingTrans, al::getScaleY(actor) * y2);
            return true;
        }
        if (!isKeepShown) al::hideShadow(actor);
    }
    return false;
}

bool rp::trySetShadowLengthByArg(al::LiveActor* actor, const al::ActorInitInfo& info, s32 argIndex, bool isKeepShown)
{
    sead::Vector3f size;
    s32 shadowLength[2];
    bool v = al::isExistShadow(actor);
    if (v) {
        sead::Vector3f* vector3f = al::getShadowSize(actor, 0);
        f32 x = vector3f->x;
        f32 y = vector3f->y;
        size.z = vector3f->z;
        size.x = x;
        size.y = y;
        field<f32>(shadowLength, 0x0) = -1.0f;
        al::tryGetArg((f32*)shadowLength, info, argIndex);
        if (!(field<f32>(shadowLength, 0x0) <= 0.0f)) {
            al::showShadow(actor);
            size.y = field<f32>(shadowLength, 0x0);
            al::setShadowSize(actor, size, 0);
            return true;
        }
        if (!isKeepShown) al::hideShadow(actor);
        v = false;
    }
    return v;
}

void al::setShadowSize(al::LiveActor* actor, const sead::Vector3f& size, s32 index)
{
    al::ShadowKeeper* shadowKeeper = actor->mShadowKeeper;
    al::ShadowMask** shadows = shadowKeeper->mShadows;
    if ((u32)shadowKeeper->mShadowNum > (u32)index) {
        s32 maxShadowNum = shadowKeeper->mMaxShadowNum;
        s32 shadowIndex = shadowKeeper->mFirstIndex + index;
        if (maxShadowNum <= shadowIndex) shadowIndex -= maxShadowNum;
        shadows = &shadows[shadowIndex];
    }
    al::ShadowMask* shadows2 = *shadows;
    if (shadows2) {
        f32 x = size.x;
        f32 y = size.y;
        shadows2->mSize.z = size.z;
        shadows2->mSize.x = x;
        shadows2->mSize.y = y;
    }
}

bool al::expandClippingRadiusToGround(al::LiveActor* actor, sead::Vector3f* clippingTrans, f32 checkLength)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f trans;
    sead::Vector3f groundPos;
    sead::Vector3f offset;
    sead::Vector3f vector2;
    sead::Vector3f checkDir;
    sead::Vector3f vector;
    f32 z;
    f32 clippingRadius_ = al::getLiveActorKit()->mClippingDirector->mActorHolder->getClippingRadius(actor);
    groundPos = *&sead::Vector3f::zero;
    sead::Vector3f* vector3f = &al::getTrans(actor);
    f32 x2 = vector3f->x;
    f32 y = vector3f->y;
    trans.z = vector3f->z;
    trans.x = x2;
    trans.y = y;
    vector3.setMul(al::getGravity(actor), checkLength);
    f32 y2 = vector3.y;
    z = vector3.z;
    checkDir.x = vector3.x;
    checkDir.y = y2;
    checkDir.z = z;
    bool isHit = al::getFirstPolyOnArrow(&groundPos, NULL, trans, checkDir, NULL, NULL);
    if (isHit) {
        f32 x14 = groundPos.x - trans.x;
        f32 x15 = groundPos.y - trans.y;
        f32 x16 = groundPos.z - trans.z;
        f32 distance = __builtin_sqrtf(x14 * x14 + x15 * x15 + x16 * x16);
        if (!(distance < clippingRadius_)) {
            f32 newRadius = (distance + clippingRadius_) * 0.5f;
            if (!(checkLength < distance)) {
                vector.setSub(groundPos, trans);
                vector2 = vector;
                vector4.setMul(vector2, (distance - newRadius) / distance);
                offset = vector4;
                vector5.setAdd(trans, offset);
                *clippingTrans = vector5;
                al::setClippingInfo(actor, clippingTrans, newRadius);
                return true;
            }
        }
        isHit = false;
    }
    return isHit;
}

sead::Vector3f* al::getShadowSize(al::LiveActor* actor, s32 index)
{
    al::ShadowKeeper* shadowKeeper = actor->mShadowKeeper;
    al::ShadowMask** shadows = shadowKeeper->mShadows;
    if ((u32)shadowKeeper->mShadowNum > (u32)index) {
        s32 maxShadowNum = shadowKeeper->mMaxShadowNum;
        s32 v = shadowKeeper->mFirstIndex + index;
        if (maxShadowNum <= v) v -= maxShadowNum;
        shadows = &shadows[v];
    }
    return &(*shadows)->mSize;
}

al::SubActorKeeper* al::initSubActorKeeper(al::LiveActor* actor, const al::ActorInitInfo& info, const char* suffix, s32 maxNum)
{
    al::SubActorKeeper* subActorKeeper = al::SubActorKeeper::create(actor, info, suffix, maxNum);
    if (!subActorKeeper) return subActorKeeper;
    actor->initSubActorKeeper(subActorKeeper);
    return (al::SubActorKeeper*)actor;
}

bool al::tryGetArg3(f32* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgF32(arg, *info.mPlacementInfo, "Arg3");
}

void al::setQuat(al::LiveActor* actor, const sead::Quatf& quat)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    copy<4>((void*)vcall<s32>(poseKeeper, 0x28), &quat);
}

void al::setQuatRotatedXDirDegree(al::LiveActor* actor, const sead::Quatf& quat, f32 degree)
{
    al::rotateQuatXDirDegree(al::getQuatPtr(actor), quat, degree);
}

void al::setShadowSize(al::LiveActor* actor, const char* shadowName, const sead::Vector3f& size)
{
    al::ShadowMask* shadowMask = actor->mShadowKeeper->findShadow(shadowName);
    if (shadowMask) shadowMask->mSize = size;
}

sead::Vector3f* al::getShadowSize(al::LiveActor* actor, const char* shadowName)
{
    return &actor->mShadowKeeper->findShadow(shadowName)->mSize;
}

bool al::tryGetArg8(f32* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgF32(arg, *info.mPlacementInfo, "Arg8");
}

void al::setShadowBaseMtx(al::LiveActor* actor, sead::Matrix34f* mtx, const char* shadowName)
{
    al::ShadowMask* shadowMask = actor->mShadowKeeper->findShadow(shadowName);
    shadowMask->mBaseMtx = mtx;
    shadowMask->mTransPtr = NULL;
}

void al::invalidateHitSensors(al::LiveActor* actor)
{
    al::HitSensorKeeper* hitSensorKeeper = actor->mHitSensorKeeper;
    if (!hitSensorKeeper) return;
    hitSensorKeeper->invalidate();
}

void al::setSensorFollowPosOffset(al::LiveActor* actor, const char* name, const sead::Vector3f& offset)
{
    actor->mHitSensorKeeper->getSensor(name)->mFollowPosOffset = offset;
}

sead::Vector3f& al::getSensorFollowPosOffset(al::LiveActor* actor, const char* name)
{
    return actor->mHitSensorKeeper->getSensor(name)->mFollowPosOffset;
}

void al::setSensorRadius(al::LiveActor* actor, const char* name, f32 radius)
{
    actor->mHitSensorKeeper->getSensor(name)->mRadius = radius;
}

bool al::isMsgKickKouraAttack(u32 msg)
{
    return (s32)msg == 0x21 ? 1 : 0;
}

s32 al::getRailPointNum(al::LiveActor* actor)
{
    return actor->mRailKeeper->mRail->mPointNum;
}

void al::initExecutorMapObjMovement(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    al::registerExecutorActor(actor, info.mExecuteDirector, "\222\156\214\140\203\111\203\165\203\127\203\106[Movement]" /* 地形オブジェ[Movement] */, "\222\156\214\140\203\111\203\165\203\127\203\106[Movement]" /* 地形オブジェ[Movement] */);
}

void al::startMclAnimAndSetFrameAndStop(al::LiveActor* actor, const char* animName, f32 frame)
{
    actor->mModelKeeper->mModelCtr->mMclAnim->startAnim(animName);
    actor->mModelKeeper->mModelCtr->mMclAnim->setFrame(frame);
    actor->mModelKeeper->mModelCtr->mMclAnim->setFrameRate(0.0f);
}

void rp::initItemOneUp(al::LiveActor* actor, const al::ActorInitInfo& info, s32 num)
{
    const char* actorName = actor->mActorName;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x52) == 0) {
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerOneUp(actor, actorName, num, info);
        return;
    }
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerOneUp(actor, actorName, num << 1, info);
}

ItemType rp::findItemType(const char* typeName)
{
    s32 v2;
    if (al::isEqualString(typeName, "")) {
        v2 = 0;
    } else if (al::isEqualString(typeName, "Coin")) {
        v2 = 1;
    } else if (al::isEqualString(typeName, "Coin10")) {
        v2 = 2;
    } else if (al::isEqualString(typeName, "CoinRandom10")) {
        v2 = 3;
    } else if (al::isEqualString(typeName, "CoinInfinity")) {
        v2 = 4;
    } else if (al::isEqualString(typeName, "PopCoin")) {
        v2 = 5;
    } else if (al::isEqualString(typeName, "PopCoin3")) {
        v2 = 6;
    } else if (al::isEqualString(typeName, "PopCoin5")) {
        v2 = 7;
    } else if (al::isEqualString(typeName, "PopCoin5High")) {
        v2 = 8;
    } else if (al::isEqualString(typeName, "PopCoin10")) {
        v2 = 9;
    } else if (al::isEqualString(typeName, "PopCoinRandom5")) {
        v2 = 0xA;
    } else if (al::isEqualString(typeName, "OneUp")) {
        v2 = 0xB;
    } else if (al::isEqualString(typeName, "OneUpFast")) {
        v2 = 0xC;
    } else if (al::isEqualString(typeName, "KinokoSuper")) {
        v2 = 0xD;
    } else if (al::isEqualString(typeName, "KinokoSuperFast")) {
        v2 = 0xE;
    } else if (al::isEqualString(typeName, "FireFlower")) {
        v2 = 0xF;
    } else if (al::isEqualString(typeName, "FireFlowerForce")) {
        v2 = 16;
    } else if (al::isEqualString(typeName, "SuperLeaf")) {
        v2 = 0x11;
    } else if (al::isEqualString(typeName, "SuperLeafForce")) {
        v2 = 0x12;
    } else if (al::isEqualString(typeName, "SuperLeafNormal")) {
        v2 = 0x13;
    } else if (al::isEqualString(typeName, "SuperLeafSpecial")) {
        v2 = 0x14;
    } else if (al::isEqualString(typeName, "BoomerangFlower")) {
        v2 = 0x15;
    } else if (al::isEqualString(typeName, "BoomerangFlowerForce")) {
        v2 = 0x16;
    } else if (al::isEqualString(typeName, "SuperStar")) {
        v2 = 0x17;
    } else if (al::isEqualString(typeName, "Poison")) {
        v2 = 0x18;
    } else if (al::isEqualString(typeName, "PoisonFast")) {
        v2 = 0x19;
    } else if (al::isEqualString(typeName, "PatapataWing")) {
        v2 = 0x1A;
    } else if (al::isEqualString(typeName, "AssistItem")) {
        v2 = 0x1B;
    } else if (al::isEqualString(typeName, "Propeller")) {
        v2 = 0x1C;
    } else {
        v2 = al::isEqualString(typeName, "KickKoura");
        if (v2 != 0) v2 = 0x1D;
    }
    return (ItemType)v2;
}

void al::rotateQuatYDirDegree(sead::Quatf* outQuat, const sead::Quatf& quat, f32 degree)
{
    sead::Quatf rotateQuat;
    f32 halfAngle = degree * 0.5f * 0.017453292f;
    f32 cosHalf = cosF(halfAngle);
    f32 sinHalf = sinF(halfAngle);
    rotateQuat.w = cosHalf;
    rotateQuat.x = 0.0f;
    rotateQuat.y = sinHalf;
    rotateQuat.z = 0.0f;
    multiplyQuat(outQuat, (sead::Quatf*)&quat, &rotateQuat);
    sead::normalizeQuat(outQuat);
}

f32 al::getScaleX(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    s32 v = vcall<s32>(poseKeeper, 0x4);
    return field<f32>(v, 0x0);
}

void al::startHitReactionBlowHit(al::LiveActor* actor)
{
    al::startHitReaction(actor, "\220\201\202\253\224\362\202\321\203\161\203\142\203\147" /* 吹き飛びヒット */);
}

bool al::isCollided(al::LiveActor* actor)
{
    al::Collider* collider = actor->mCollider;
    return !(collider->mFloorDepth >= 0.0f) && !(collider->mWallDepth >= 0.0f) && !(collider->mCeilingDepth >= 0.0f) ? 0 : 1;
}

void rp::startHitReactionBlowHitByMsg(u32 msg, al::LiveActor* actor)
{
    if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgPlayerInvincibleTouch(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsg21(msg) && !al::isMsgPlayerBoomerangReflect(msg) && !al::isMsgPlayerBoomerangBreak(msg)) {
        al::startHitReaction(actor, "\220\201\202\253\224\362\202\321\203\161\203\142\203\147" /* 吹き飛びヒット */);
        return;
    }
    al::startHitReaction(actor, "\220\201\202\253\224\362\202\321\203\161\203\142\203\147[\222\274\220\332\203\161\203\142\203\147]" /* 吹き飛びヒット[直接ヒット] */);
}

bool al::isExistJoint(al::LiveActor* actor, const char* jointName)
{
    s32 v2;
    if (actor->mModelKeeper->findJointIndex(jointName) > 0) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool al::isSensorNpc(al::HitSensor* sensor)
{
    return sensor->mType == cHitSensorType_Npc ? 1 : 0;
}

void al::connectPoseQT(al::LiveActor* actor, al::MtxConnector* connector)
{
    sead::Vector3f* vector3f = al::getTransPtr(actor);
    connector->multQT(al::getQuatPtr(actor), vector3f);
}

void al::initJointLocalTransController(al::LiveActor* actor, sead::Vector3f* trans, const char* jointName)
{
    al::LayoutAllocator allocator(sead::Heap::getCurrent());
    al::JointControllerCallback* callback = new al::JointControllerCallback((nw::os::IAllocator*)&allocator, al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel));
    al::JointLocalTransController* controller = new al::JointLocalTransController(trans, actor->mModelKeeper->findJointIndex(jointName));
    callback->mController = new al::JointLocalTransControllerDelegate(controller, &al::JointLocalTransController::calcJoint);
    al::getModelSkeleton(actor->mModelKeeper->mModelCtr->mGfxModel)->mPostCalculateCallbacks->pushBack(callback);
}

void al::addVelocity(al::LiveActor* actor, const sead::Vector3f& velocity)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    sead::Vector3f* vector3f = (sead::Vector3f*)vcall<s32>(poseKeeper, 0x20);
    vector3f->setAdd(*vector3f, velocity);
}

EnemyStatePressDownParam::EnemyStatePressDownParam()
{
    unk0 = 3.5f;
    mVelocityScale = 0.98f;
    mGravityAccel = 0.87f;
    mGroundStep = 3;
    mDownStep = 0xD;
    mPlayerOffsetY = 0.0f;
}

EnemyStateBlowDownParam::EnemyStateBlowDownParam()
{
    mGravity = 3.5f;
    mAirFriction = 0.98f;
    mGroundFriction = 0.87f;
    mVelocityH = 10.0f;
    mVelocityUp = 43.0f;
    mDownStep = 0x11;
    mWallDownStep = 0xA;
}

bool al::isValidStageSwitchA(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_A);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return false;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    al::StageSwitchAccesser* stageSwitchAccesser3 = stageSwitchAccesser;
    if (stageSwitchAccesser3) return stageSwitchAccesser3->FUN_0024e734();
    return false;
}

bool al::tryGetObjectName(const char**name, const al::ActorInitInfo& info)
{
    return info.mPlacementInfo->tryGetStringByKey(name, "name");
}

void al::startHitReactionDeath(al::LiveActor* actor)
{
    al::startHitReaction(actor, "\216\200\226\123" /* 死亡 */);
}

// Without a collider the ground is at height 0.
bool al::isOnGround(al::LiveActor* actor, u32 interval)
{
    al::Collider* collider = actor->mCollider;
    if (!collider) {
        sead::Vector3f* vector3f = &al::getTrans(actor);
        if (!(vector3f->y <= 0.0f)) return false;
        sead::Vector3f* vector3f2 = &al::getVelocity(actor);
        if (!(vector3f2->y < 0.0f)) return false;
    } else {
        if (!(0.0f <= collider->mFloorDepth) && collider->mTimeInAir > interval) return false;
        sead::Vector3f* vector3f3 = &al::getVelocity(actor);
        sead::Vector3f* recentOnGroundNormal = &collider->getRecentOnGroundNormal(interval);
        if (vector3f3->x * recentOnGroundNormal->x + vector3f3->y * recentOnGroundNormal->y + vector3f3->z * recentOnGroundNormal->z > 0.0f) return false;
    }
    return true;
}

bool al::getFirstPolyOnArrow(sead::Vector3f* hitPosition, al::Triangle* triangle, const sead::Vector3f& start, const sead::Vector3f& dir, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::CollisionDirector* collisionDirector = liveActorKit->mCollisionDirector;
    collisionDirector->mPartsFilter = partsFilter;
    collisionDirector->mTriangleFilter = triangleFilter;
    s32 v = collisionDirector->checkStrikeArrow(start, dir);
    s32 hitNum = v;
    s32 v3 = v;
    if (v3 != 0) {
        s32 nearestIndex = -1;
        f32 nearestDistance = 1000000.0f;
        s32 i = 0;
        if (v3 != 0) {
            do {
                al::ArrowHitInfo* arrowHitInfo = al::getLiveActorKit()->mCollisionDirector->getStrikeArrowInfo(i);
                if (!triangleFilter || vcall<s32>(triangleFilter, 0x0, (s32)arrowHitInfo) == 0) {
                    f32 distance = arrowHitInfo->mDistance;
                    if (distance < nearestDistance) {
                        nearestDistance = distance;
                        nearestIndex = i;
                    }
                }
                i++;
            } while ((u32)hitNum > (u32)i);
            if (nearestIndex != -1) {
                al::ArrowHitInfo* arrowHitInfo2 = al::getLiveActorKit()->mCollisionDirector->getStrikeArrowInfo(nearestIndex);
                if (hitPosition) {
                    hitPosition->x = arrowHitInfo2->mHitPosition.x;
                    hitPosition->y = arrowHitInfo2->mHitPosition.y;
                    hitPosition->z = arrowHitInfo2->mHitPosition.z;
                }
                if (triangle) triangle->copy(arrowHitInfo2->mTriangle);
                v = 1;
                return v;
            }
        }
        return false;
    }
    return v;
}

void al::onDrawClipping(al::LiveActor* actor)
{
    bool v = actor->mFlags.mIsClipped;
    actor->mFlags.mIsDrawClipping = true;
    if (v) {
        alActorSystemFunction::addToExecutorMovement(actor);
        al::HitSensorKeeper* hitSensorKeeper = actor->mHitSensorKeeper;
        if (hitSensorKeeper) {
            hitSensorKeeper->validateBySystem();
            alSensorFunction::updateHitSensorsAll(actor);
        }
    }
}

bool al::isSensorEnemyAttack(al::HitSensor* sensor)
{
    return sensor->mType == cHitSensorType_EnemyAttack ? 1 : 0;
}

bool al::sendMsg53(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x35, sender, receiver);
}

bool al::isSensorEnemy(al::HitSensor* sensor)
{
    HitSensorType type = sensor->mType;
    return type != cHitSensorType_Enemy && type != cHitSensorType_EnemyBody && type != cHitSensorType_EnemyAttack && type != cHitSensorType_Dossun && type != cHitSensorType_KillerMagnum ? 0 : 1;
}

bool rp::receiveMsgTrampleAndSetNerve(u32 msg, al::HitSensor* other, al::HitSensor* self, al::LiveActor* actor, al::Nerve* nerve)
{
    bool v2;
    if (!rp::isMsgPlayerTrample(msg, other, self)) {
        v2 = rp::isMsgPlayerHipDropAll(msg);
        if (!v2) return v2;
    }
    rp::startHitReactionAttackerByMsg(msg, self, other);
    al::setNerve(actor, nerve);
    v2 = true;
    return v2;
}

void al::startHitReaction(al::LiveActor* actor, const char* reactionName)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActorHitReactionCtrl* hitReactionCtrl = actorActionKeeper->mHitReactionCtrl;
        if (hitReactionCtrl) hitReactionCtrl->startReaction(reactionName, NULL, NULL, NULL);
    }
}

sead::Vector3f& al::getActorTrans(al::HitSensor* sensor)
{
    return al::getTrans(sensor->mParentActor);
}

sead::Vector3f& rp::getPlayerTrans()
{
    return rp::getPlayerPos();
}

sead::Vector3f& rp::getPlayerPos()
{
    return al::getTrans(getPlayerActor());
}

void al::calcFrontDirByQuat(sead::Vector3f* frontDir, al::LiveActor* actor)
{
    al::calcFrontDirByQuat(frontDir, al::getQuat(actor));
}

bool al::isLessEqualStep(al::IUseNerve* user, s32 step)
{
    al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
    return nerveKeeper->mStep <= step ? 1 : 0;
}

void al::startHitReactionBlowHitDirect(al::LiveActor* actor, al::HitSensor* sensor, al::HitSensor* otherSensor)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActorHitReactionCtrl* hitReactionCtrl = actorActionKeeper->mHitReactionCtrl;
        if (hitReactionCtrl) hitReactionCtrl->startReaction("\220\201\202\253\224\362\202\321\203\161\203\142\203\147[\222\274\220\332\203\161\203\142\203\147]" /* 吹き飛びヒット[直接ヒット] */, NULL, sensor, otherSensor);
    }
}

// The coins that came out at the actor, no more than the host still has.
s32 rp::appearCoinLimited(KillerGenerator* coinHost, al::LiveActor* actor, s32 coinNum)
{
    s32 maxCoinNum = coinHost->mMaxCoinNum;
    s32 appearedCoinNum = coinHost->mAppearedCoinNum;
    s32 appearNum = 0;
    if (appearedCoinNum < maxCoinNum) {
        s32 remainNum = maxCoinNum - appearedCoinNum;
        if (remainNum >= coinNum) remainNum = coinNum;
        appearNum = remainNum;
        rp::appearPopCoins(coinHost, al::getTrans(actor), appearNum, NULL, 1.0f);
        coinHost->mAppearedCoinNum += appearNum;
    }
    return appearNum;
}

bool al::isMsgPlayerBoomerangAttack(u32 msg)
{
    return (s32)msg == 0x14 ? 1 : 0;
}

// The same code as al::initCreateActorNoPlacementInfo.
void al::initActorNoPlacementInfo(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    al::ByamlIter byamlIter;
    al::ActorInitInfo actorInitInfo;
    actorInitInfo.initViewIdHost(&byamlIter, info);
    actor->init(actorInitInfo);
}

void rp::initItemPopCoin(al::LiveActor* actor, const al::ActorInitInfo& info, s32 num)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    ((ItemDirector*)iSceneObj)->registerPopCoin(actor, actor->mActorName, num, info);
}

void al::setSyncRailToStart(al::LiveActor* actor)
{
    actor->mRailKeeper->mRailRider->moveToRailStart();
    al::setTrans(actor, actor->mRailKeeper->mRailRider->mPosition);
}

void al::faceToDirection(al::LiveActor* actor, const sead::Vector3f& dir)
{
    sead::Vector3f up;
    sead::Quatf quat;
    if (!al::isParallelDirection(dir, al::getGravity(actor), 0.01f)) {
        sead::Vector3f* vector3f = &al::getGravity(actor);
        f32 x12 = -vector3f->x;
        f32 x13 = -vector3f->y;
        up.z = -vector3f->z;
        up.x = x12;
        up.y = x13;
        al::makeQuatUpFront(&quat, up, dir);
        al::updatePoseQuat(actor, quat);
    }
}

sead::Vector3f& al::getRailDir(al::LiveActor* actor)
{
    return actor->mRailKeeper->mRailRider->mDirection;
}

void al::setCollisionSyncMtx(al::LiveActor* actor, sead::Matrix34f* mtx)
{
    actor->mCollisionParts->mSyncMtx = mtx;
}

void nn::math::MTX33Copy(nn::math::MTX33* out, nn::math::MTX33* mtx)
{
    f32 m = mtx->m[1];
    f32 m2 = mtx->m[2];
    f32 m3 = mtx->m[3];
    f32 m4 = mtx->m[4];
    f32 m5 = mtx->m[5];
    f32 m6 = mtx->m[6];
    f32 m7 = mtx->m[7];
    f32 m8 = mtx->m[8];
    out->m[0] = mtx->m[0];
    out->m[1] = m;
    out->m[2] = m2;
    out->m[3] = m3;
    out->m[4] = m4;
    out->m[5] = m5;
    out->m[6] = m6;
    out->m[7] = m7;
    out->m[8] = m8;
}

void nn::math::MTX34ToMTX33(nn::math::MTX33* out, sead::Matrix34f* mtx)
{
    f32 m = mtx->m[0][1];
    f32 m3 = mtx->m[0][2];
    f32 m4 = mtx->m[1][0];
    f32 m5 = mtx->m[1][1];
    f32 m6 = mtx->m[1][2];
    f32 m7 = mtx->m[2][0];
    f32 m8 = mtx->m[2][1];
    f32 m2 = mtx->m[2][2];
    out->m[0] = mtx->m[0][0];
    out->m[1] = m;
    out->m[2] = m3;
    out->m[3] = m4;
    out->m[4] = m5;
    out->m[5] = m6;
    out->m[6] = m7;
    out->m[7] = m8;
    out->m[8] = m2;
}

void copyMatrix(sead::Matrix34f* out, sead::Matrix34f* in)
{
    f32 m = in->m[0][1];
    f32 m4 = in->m[0][2];
    f32 m5 = in->m[0][3];
    f32 m6 = in->m[1][0];
    f32 m7 = in->m[1][1];
    f32 m8 = in->m[1][2];
    f32 m9 = in->m[1][3];
    f32 m10 = in->m[2][0];
    f32 m11 = in->m[2][1];
    f32 m2 = in->m[2][2];
    f32 m3 = in->m[2][3];
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m4;
    out->m[0][3] = m5;
    out->m[1][0] = m6;
    out->m[1][1] = m7;
    out->m[1][2] = m8;
    out->m[1][3] = m9;
    out->m[2][0] = m10;
    out->m[2][1] = m11;
    out->m[2][2] = m2;
    out->m[2][3] = m3;
}

s32 al::getRailSectionIndex(al::LiveActor* actor)
{
    al::RailKeeper* railKeeper = actor->mRailKeeper;
    return railKeeper->mRail->getIncludedSectionIndex(railKeeper->mRailRider->mCoord);
}

void al::calcUpDir(sead::Vector3f* upDir, al::LiveActor* actor)
{
    s32 mtx[12];
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x40, (s32)mtx);
    upDir->x = field<f32>(mtx, 0x4);
    upDir->y = field<f32>(mtx, 0x14);
    upDir->z = field<f32>(mtx, 0x24);
}

void al::calcSideDir(sead::Vector3f* sideDir, al::LiveActor* actor)
{
    s32 mtx[12];
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x40, (s32)mtx);
    sideDir->x = field<f32>(mtx, 0x0);
    sideDir->y = field<f32>(mtx, 0x10);
    sideDir->z = field<f32>(mtx, 0x20);
}

al::LiveActor* al::getSubActor(al::LiveActor* actor, const char* name)
{
    al::SubActorInfo* subActors;
    s32 i = 0;
    al::SubActorKeeper* subActorKeeper = actor->mSubActorKeeper;
    if (subActorKeeper->mSubActorNum > 0) {
        for (;;) {
            subActors = subActorKeeper->mSubActors[i];
            if (al::isEqualString(subActors->mActor->mActorName, name)) break;
            i++;
            if (subActorKeeper->mSubActorNum <= i) return NULL;
        }
        return subActors->mActor;
    }
    return NULL;
}

void rp::appearCountUpCoinThreeAbove(al::LiveActor* actor, const sead::Vector3f& trans)
{
    sead::Vector3f offset;
    sead::Vector3f vector3;
    sead::Vector3f appearPos;
    sead::Vector3f coinPos;
    sead::Vector3f playerPos;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    bool isMini = rp::isPlayerFigureMini();
    f32 z = trans.z;
    f32 x = trans.y + 50.0f;
    s32 v2 = isMini;
    coinPos.x = trans.x;
    f32 popHeight = v2 != 0 ? 325.0f : 350.0f;
    coinPos.y = x;
    coinPos.z = z;
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    y = coinPos.y;
    f32 z2 = vector3f->z;
    f32 heightDiff = vector3f->y - y;
    playerPos.x = vector3f->x;
    playerPos.y = y;
    playerPos.z = z2;
    vector.setSub(playerPos, coinPos);
    vector2 = vector;
    bool isNear = al::isNearZero(vector2, 60.0f);
    if (!isNear || !(200.0f > heightDiff) || !(heightDiff > 0.0f)) popHeight = 200.0f;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    if (field<u8>(iSceneObj, 0x50) != 0 && ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->isRemainCountUpCoin(actor)) {
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor);
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor);
        ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getPopCoin(actor);
        offset.x = 0.0f;
        offset.y = popHeight;
        offset.z = 0.0f;
        vector3.setAdd(trans, offset);
        appearPos = vector3;
        rp::appearCountUpCoinThree(actor, appearPos);
    }
}

void al::makeQuatFrontUp(sead::Quatf* quat, const sead::Vector3f& front, const sead::Vector3f& up)
{
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    nn::math::MTX34Copy(&matrix, &sIdentityMatrix34);
    al::makeMtxFrontUp(&matrix2, front, up);
    makeQuat(quat, &matrix2);
}

sead::Vector3f& al::getFront(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    return *(sead::Vector3f*)vcall<s32>(poseKeeper, 0xC);
}

sead::Vector3f& al::getRailPos(al::LiveActor* actor)
{
    return actor->mRailKeeper->mRailRider->mPosition;
}

bool al::sendMsgEnemyAttack(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x2D, sender, receiver);
}

sead::Vector3f& al::getGravity(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    return *(sead::Vector3f*)vcall<s32>(poseKeeper, 0x14);
}

// True if the vector was too short and is zero now.
bool al::normalizeOrZero(sead::Vector3f* vec)
{
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;
    if (!(x * x + y * y + z * z < 1.0000001e-6f)) {
        vec->normalize();
        return false;
    }
    vec->x = 0.0f;
    vec->y = 0.0f;
    vec->z = 0.0f;
    return true;
}

bool al::isLessStep(al::IUseNerve* user, s32 step)
{
    al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
    return nerveKeeper->mStep < step ? 1 : 0;
}

bool al::sendMsg42(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x2A, sender, receiver);
}

void al::startHitReactionPressDown(al::LiveActor* actor)
{
    al::startHitReaction(actor, "\223\245\202\335\222\327\202\263\202\352" /* 踏み潰され */);
}

bool rp::isMsgTrample7Or10(u32 msg)
{
    return (s32)msg == 7 || (s32)msg == 0xA ? 1 : 0;
}

void rp::startHitReactionBlowHitByMsg(u32 msg, al::LiveActor* actor, al::HitSensor* sensor, al::HitSensor* otherSensor)
{
    const char* p;
    al::ActorHitReactionCtrl* hitReactionCtrl;
    if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgPlayerInvincibleTouch(msg) && !al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg) && !al::isMsg21(msg) && !al::isMsgPlayerBoomerangReflect(msg) && !al::isMsgPlayerBoomerangBreak(msg)) {
        al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
        p = "\220\201\202\253\224\362\202\321\203\161\203\142\203\147" /* 吹き飛びヒット */;
        if (!actorActionKeeper) return;
        hitReactionCtrl = actorActionKeeper->mHitReactionCtrl;
        if (!hitReactionCtrl) return;
    } else {
        al::ActorActionKeeper* actorActionKeeper2 = actor->mActorActionKeeper;
        p = "\220\201\202\253\224\362\202\321\203\161\203\142\203\147[\222\274\220\332\203\161\203\142\203\147]" /* 吹き飛びヒット[直接ヒット] */;
        if (!actorActionKeeper2) return;
        hitReactionCtrl = actorActionKeeper2->mHitReactionCtrl;
        if (!hitReactionCtrl) return;
    }
    hitReactionCtrl->startReaction(p, NULL, sensor, otherSensor);
}

// The attacker's own actor plays it, by the kind of attack.
void rp::startHitReactionAttackerByMsg(u32 msg, al::HitSensor* self, al::HitSensor* attacker)
{
    const char* p;
    al::LiveActor* liveActor = attacker->mParentActor;
    if (!al::isMsgPlayerTrample(msg) && !rp::isMsgTrample7Or10(msg) && !al::isMsgTrample11(msg)) {
        if (!rp::isMsgHipDrop5Or8(msg) && !rp::isMsgPlayerHipDropAll(msg) && !al::isMsg8(msg) && !al::isMsg9(msg)) {
            if (al::isMsgPlayerStatueTouch(msg)) {
                p = "HitStatueTouch";
                goto L86;
            }
            if (al::isMsgPlayerRollingAttack(msg) || rp::isMsgRollingAttack15(msg)) {
                p = "HitRollingAttack";
                goto L86;
            }
            if (al::isMsgPlayerInvincibleAttack(msg)) {
                p = "HitInvincibleAttack";
                goto L86;
            }
            if (al::isMsgPlayerInvincibleTouch(msg)) {
                p = "HitInvincibleTouch";
                goto L86;
            }
            if (al::isMsgPlayerFireBallAttack(msg) || al::isMsg50(msg)) {
                p = "HitFireBallAttack";
                goto L86;
            }
            if (al::isMsgPlayerTailAttack(msg)) {
                p = "HitTailAttack";
                goto L86;
            }
            if (al::isMsgUpperPunch(msg) || al::isMsg3(msg)) {
                p = "HitUpperPunch";
                goto L86;
            }
            if (al::isMsgPlayerKick(msg)) {
                p = "HitKick";
                goto L86;
            }
            if (al::isMsgKickKouraAttack(msg)) {
                p = "HitKickKoura";
                goto L86;
            }
            if (al::isMsgKickKouraReflect(msg)) {
                p = "ReflectKickKoura";
                goto L86;
            }
            if (al::isMsgKickKouraBreak(msg)) {
                p = "HitKickKouraBreak";
                goto L86;
            }
            if (al::isMsgKickStoneAttack(msg)) {
                p = "HitKickStone";
                goto L86;
            }
            if (al::isMsgPlayerBoomerangAttack(msg) || al::isMsg21(msg)) {
                p = "HitBoomerangAttack";
                goto L86;
            }
            if (al::isMsgPlayerBoomerangReflect(msg)) {
                p = "HitBoomerangReflect";
                goto L86;
            }
            if (al::isMsgPlayerBoomerangBreak(msg)) {
                p = "HitBoomerangBreak";
                goto L86;
            }
            if (al::isMsgGororiAttack(msg)) {
                p = "HitGororiAttack";
                goto L86;
            }
            if (al::isMsgGororiBigAttack(msg)) {
                p = "HitGororiBigAttack";
                goto L86;
            }
            al::isMsgKillerAttack(msg);
            return;
        }
        if (!al::isSensorNpc(self)) {
            p = "HitHipDrop";
            goto L86;
        }
    }
    p = "HitTrample";
L86:;
    if (p) {
        al::ActorActionKeeper* actorActionKeeper = liveActor->mActorActionKeeper;
        if (actorActionKeeper) {
            al::ActorHitReactionCtrl* hitReactionCtrl = actorActionKeeper->mHitReactionCtrl;
            if (hitReactionCtrl) hitReactionCtrl->startReaction(p, NULL, self, attacker);
        }
    }
}

sead::Vector3f& al::getScale(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    return *(sead::Vector3f*)vcall<s32>(poseKeeper, 0x4);
}

void al::setScaleAll(al::LiveActor* actor, f32 scale)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    s32 v = vcall<s32>(poseKeeper, 0x1C);
    field<f32>(v, 0x0) = scale;
    field<f32>(v, 0x4) = scale;
    field<f32>(v, 0x8) = scale;
}

void al::startHitReactionBreak(al::LiveActor* actor)
{
    al::startHitReaction(actor, "\224\152\211\363" /* 破壊 */);
}

// Listens only for the switch going on; 0027FAB0 listens for on and off.
bool al::trySyncStageSwitchAppearOnly(al::LiveActor* actor)
{
    al::FunctorBase functorBase;
    s32 v = data_003A9824;
    functorBase.mFunction = data_003A9820;
    functorBase.mFunctionAdjustment = v;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5EAC;
    functorBase.mObject = actor;
    bool v2 = al::listenStageSwitchOnAppear(actor ? &((al::IUseStageSwitch&)*actor) : NULL, functorBase);
    if (!v2) {
        actor->makeActorAppeared();
        return false;
    }
    actor->makeActorDead();
    return true;
}

void al::registerSubActorSyncClipping(al::LiveActor* actor, al::LiveActor* subActor)
{
    actor->mSubActorKeeper->registerSubActor(subActor, 2);
}

void al::PartsModel::initPartsModel(al::LiveActor* parent, const al::ActorInitInfo& info, const char* archiveName, sead::Matrix34f* parentMtx)
{
    mParentActor = parent;
    mParentMtx = parentMtx;
    al::initChildActorWithArchiveNameNoPlacementInfo(this, info, archiveName, NULL);
    sead::FormatFixedSafeString<128> string("[PartsModel] %s", mActorName);
    string.assureTermination();
    al::invalidateClipping(this);
    makeActorAppeared();
}

sead::Quatf& al::getQuat(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    return *(sead::Quatf*)vcall<s32>(poseKeeper, 0x10);
}

void rp::initItemCountUpCoin(al::LiveActor* actor, const al::ActorInitInfo& info, s32 num)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    ((ItemDirector*)iSceneObj)->registerCountUpCoin(actor, actor->mActorName, num, info);
}

void rp::initShadowByArg4AndArg5(al::LiveActor* actor, const al::ActorInitInfo& info, sead::Vector3f* clippingTrans)
{
    f32 widthPercent;
    sead::Vector3f size;
    f32 shadowLength;
    if (al::isExistShadow(actor)) {
        shadowLength = 1100.0f;
        s32 v2 = al::tryGetArg4(&shadowLength, info);
        f32 shadowLength2 = shadowLength;
        widthPercent = 100.0f;
        if ((al::tryGetArg5(&widthPercent, info) | v2) != 0) {
            f32 widthRate = widthPercent * 0.01f;
            if (!(widthRate > 0.0f)) {
                al::hideShadow(actor);
            } else {
                sead::Vector3f* vector3f = al::getShadowSize(actor, 0);
                f32 x8 = vector3f->y * (shadowLength2 * 0.0009090909f);
                f32 x9 = vector3f->z * widthRate;
                size.x = vector3f->x * widthRate;
                size.y = x8;
                size.z = x9;
                al::setShadowSize(actor, size, 0);
            }
        }
        if (v2 != 0) al::expandClippingRadiusByShadowLength(actor, clippingTrans, shadowLength);
    }
}

bool rp::isPlayerFigureMini()
{
    s32 v = rp::getPlayerFigure();
    if (v != 1) v = 0;
    return v;
}

bool rp::tryBreakSnow(al::LiveActor* actor)
{
    bool v;
    if (actor->mFlags.mIsDead) {
        v = false;
    } else {
        v = al::isNerve(actor, &sSnowCoverNrvWait);
        if (v) {
            al::startHitReaction(actor, "\220\341\211\363\202\352" /* 雪壊れ */);
            al::setNerve(actor, &sSnowCoverNrvBreak);
            v = true;
        }
    }
    return v;
}

bool al::isMsgUpperPunch(u32 msg)
{
    return (s32)msg == 2 ? 1 : 0;
}

void al::setTrans(al::LiveActor* actor, const sead::Vector3f& trans)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    poseKeeper->mTrans.x = trans.x;
    poseKeeper->mTrans.y = trans.y;
    poseKeeper->mTrans.z = trans.z;
}

sead::Quatf* al::getQuatPtr(al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    return (sead::Quatf*)vcall<s32>(poseKeeper, 0x28);
}

sead::Vector3f* al::getTransPtr(al::LiveActor* actor)
{
    return &actor->mPoseKeeper->mTrans;
}

f32 al::calcNerveRate(al::IUseNerve* user, s32 stepNum)
{
    f32 x;
    if (stepNum <= 0) {
        x = 1.0f;
    } else {
        al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
        f32 rate = (f32)nerveKeeper->mStep / (f32)stepNum;
        if (rate < 0.0f) {
            rate = 0.0f;
        } else if (rate > 1.0f) {
            rate = 1.0f;
        }
        x = rate;
    }
    return x;
}

void al::initNerveAction(al::LiveActor* actor, const char* actionName, alNerveFunction::NerveActionCollector* collector, s32 maxStateNum)
{
    al::NerveActionCtrl* p2;
    p2 = new al::NerveActionCtrl(collector);
    al::Nerve* nerve = (p2)->findNerve(actionName);
    actor->mNerveKeeper = new al::NerveKeeper(actor, nerve, maxStateNum);
    actor->getNerveKeeper()->mActionCtrl = p2;
    al::startNerveAction(actor, actionName);
}

void rp::updateItemScaleState(al::LiveActor* actor, al::NerveStateBase* scaleState)
{
    if (!scaleState) return;
    ((ItemStateScale*)scaleState)->update();
    al::setScale(actor, *(sead::Vector3f*)((u8*)scaleState + 0xC));
}

void al::startHitReactionGet(al::LiveActor* actor)
{
    al::startHitReaction(actor, "\216\346\223\276" /* 取得 */);
}

sead::Vector3f& al::getTrans(al::LiveActor* actor)
{
    return actor->mPoseKeeper->mTrans;
}

// A fire ball or a kicked shell makes the item swell, message 0x3D turns it into 10 coins.
bool rp::receiveMsgItemCommon(u32 msg, al::HitSensor* other, al::HitSensor* self, al::LiveActor* actor, al::NerveStateBase* scaleState)
{
    sead::Vector3f coinPos;
    bool v3;
    bool v = al::isMsg61(msg);
    if (!v) {
        bool v2 = al::isMsgPlayerBoomerangAttack(msg);
        if (!v2 && !al::isMsgKickKouraAttack(msg) && !al::isMsgKickStoneAttack(msg)) {
            v3 = al::isMsgPlayerFireBallAttack(msg);
            if (v3) {
                ((ItemStateScale*)scaleState)->startReaction();
                rp::startHitReactionAttackerByMsg(msg, self, other);
                return true;
            }
        } else {
            bool v8 = ((ItemStateScale*)scaleState)->isReaction(0x14);
            if (!v8) {
                ((ItemStateScale*)scaleState)->startReaction();
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::startSeByName(actor ? &((al::IUseAudioKeeper&)*actor) : NULL, "SeOjItemHitReaction");
            }
            v3 = false;
        }
        return v3;
    }
    coinPos.setAdd(al::getTrans(actor), sItemCoinOffset);
    rp::startCoinCharger(0xA, false, coinPos.x, coinPos.y, coinPos.z);
    al::startHitReactionDisappear(actor);
    actor->kill();
    return true;
}

bool rp::isPlayerChangingFigure(al::HitSensor* playerSensor)
{
    s32 v = field<u8>(field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40), 0x10);
    if (v != 0) v = 1;
    return v;
}

bool rp::isMsgItemGetOneUp(u32 msg)
{
    return rp::isMsgItemGet(msg);
}

bool rp::isMsgItemGet(u32 msg)
{
    return (s32)msg == 0x1A ? 1 : 0;
}

al::MapObjActor::MapObjActor(const sead::SafeString& a1)
    : al::LiveActor(a1.cstr())
{

}

bool al::initStageSwitchAppear(al::IUseStageSwitch* user, const al::ActorInitInfo& info)
{
    if (!user->getStageSwitchKeeper()) user->initStageSwitchKeeper();
    return user->getStageSwitchKeeper()->initForRead(cStageSwitchKind_Appear, *info.mPlacementInfo);
}

void al::initMapPartsActor(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    al::initMapPartsActorByPlacementName(actor, info);
}

bool al::isMtsAnimPlaying(al::LiveActor* actor, const char* animName)
{
    return al::isEqualString(animName, actor->mModelKeeper->mModelCtr->mMtsAnim->getPlayingAnimName());
}

bool al::isEqualString(const char* a, const char* b)
{
    const char* p = &b[1];
    s32 a2 = (s8)*a;
    const char* p2 = &a[1];
    if (a2 == (s8)*b) {
        while (a2 != 0) {
            a2 = (s8)*p2;
            p2 = &p2[1];
            s32 p3 = (s8)*p;
            p = &p[1];
            if (a2 != p3) return false;
        }
        return true;
    }
    return false;
}

void rp::flashCounterCoin()
{
    al::ISceneObj* iSceneObj = al::tryGetSceneObj(cSceneObjId_CounterHolder);
    if (!iSceneObj) return;
    rp::startCounterCoinFlash((al::IUseNerve*)field<s32>(iSceneObj, 0x8));
}

void rp::flashCounterPlayerLeft()
{
    rp::startCounterPlayerLeftFlash();
}

// False, and the actor dead, for a MysteryBoxNormal or MysteryBoxPresent whose turn it isn't.
bool rp::tryInitMysteryBoxKind(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* objectName;
    objectName = NULL;
    bool v = al::tryGetObjectName(&objectName, info);
    if (v) {
        const char* boxName = rp::findString(objectName, "MysteryBox", 0xA);
        if (boxName) {
            s32 v3 = rp::isMysteryBoxReceived();
            bool isNormal = al::isEqualString(boxName, "MysteryBoxNormal");
            if ((isNormal & v3) != 0 || (al::isEqualString(boxName, "MysteryBoxPresent") & ~v3) != 0) {
                al::initStageSwitchAppear(actor ? &((al::IUseStageSwitch&)*actor) : NULL, info);
                actor->makeActorDead();
                return false;
            }
        }
    }
    return true;
}

bool rp::addItemStockKinokoSuper(const sead::Vector3f& position)
{
    al::ISceneObj* iSceneObj = al::tryGetSceneObj(cSceneObjId_ItemStockDirector);
    if (!iSceneObj || (u32)(s32)iSceneObj == (u32)8) return false;
    return ((ItemStockDirector*)((u8*)iSceneObj + -0x8))->tryStockItem(1, position);
}

void rp::initItemSuperLeafAndKinokoSuper(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* actorName = actor->mActorName;
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperLeaf(actor, actorName, info);
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerSuperLeafSpecial(actor, actorName, info);
    ((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->registerKinokoSuper(actor, actorName, info);
}

// Takes MapPartsData/<name><number> if the placement names a number, ObjectData/<name> otherwise.
void al::initMapPartsActorByPlacementName(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    const char* objectName2;
    s32 b1034;
    const char* objectName;
    s32 b34;
    sead::FormatFixedSafeString<256> actorName;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    objectName = NULL;
    placementInfo->tryGetStringByKey(&objectName, "name");
    ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(objectName))->calcLength();
    b34 = -1;
    if (!al::tryGetShapeModelNo(&b34, *placementInfo)) {
        actorName.format("%s", objectName);
    } else {
        actorName.format("%s%03d", objectName, b34);
    }
    sead::FormatFixedSafeString<256> archiveName;
    al::ByamlIter* placementInfo2 = info.mPlacementInfo;
    objectName2 = NULL;
    if (placementInfo2->tryGetStringByKey(&objectName2, "name")) {
        b1034 = -1;
        al::tryGetShapeModelNo(&b1034, *placementInfo2);
        s32 v11 = b1034;
        s32 objectName22 = (s32)objectName2;
        if (v11 < 0) {
            archiveName.format("ObjectData/%s", objectName22);
        } else {
            archiveName.format("MapPartsData/%s%03d", objectName22, v11);
        }
    }
    al::initActorByInitActorFile(actor, info, actorName, archiveName, NULL);
}

// 0 is no hit, 1 a hit and 3 a segment that lies in the plane.
s32 al::calcSegmentPlaneHit(al::Segment* segment, al::Plane* plane, f32* hitRate)
{
    sead::Vector3f dir;
    dir.setSub(segment->mEnd, segment->mStart);
    f32 x5 = plane->mNormal.x;
    f32 y = plane->mNormal.y;
    f32 z = plane->mNormal.z;
    s32 hitType = 0;
    f32 x6 = -(x5 * segment->mStart.x + y * segment->mStart.y + z * segment->mStart.z - plane->mDistance);
    f32 dirDot = x5 * dir.x + y * dir.y + z * dir.z;
    if (dirDot != 0.0f) {
        f32 rate = x6 / dirDot;
        if (0.0f <= rate && rate <= 1.0f) {
            if (hitRate) *hitRate = rate;
            return 1;
        }
    } else if (x6 == 0.0f) {
        if (hitRate) *hitRate = 0.0f;
        hitType = 3;
    }
    return hitType;
}

void al::MtxConnector::multQT(sead::Quatf* quat, sead::Vector3f* trans)
{
    sead::Matrix34f matrix;
    if (mParentMtx) {
        f32 x = quat->x;
        f32 w = quat->w;
        f32 y = quat->y;
        f32 z = quat->z;
        f32 x2 = w * x * 2.0f;
        f32 x3 = y * y * 2.0f;
        f32 x4 = w * z * 2.0f;
        f32 x5 = x * y * 2.0f;
        f32 x6 = z * z * 2.0f;
        f32 x7 = x * z * 2.0f;
        f32 x8 = y * z * 2.0f;
        f32 x9 = w * y * 2.0f;
        f32 x10 = 1.0f - x * x * 2.0f;
        matrix.m[0][0] = 1.0f - x3 - x6;
        matrix.m[0][1] = x5 - x4;
        matrix.m[0][2] = x7 + x9;
        matrix.m[1][0] = x5 + x4;
        matrix.m[1][1] = x10 - x6;
        matrix.m[1][2] = x8 - x2;
        matrix.m[2][0] = x7 - x9;
        matrix.m[2][1] = x8 + x2;
        matrix.m[2][2] = x10 - x3;
        matrix.m[0][3] = trans->x;
        matrix.m[1][3] = trans->y;
        matrix.m[2][3] = trans->z;
        if (!mParentMtx) {
            copyMatrix(&matrix, &matrix);
        } else {
            al::multMtx(&matrix, mBaseMtx, matrix);
            al::multMtx(&matrix, *mParentMtx, matrix);
        }
        makeQuat(quat, &matrix);
        trans->x = matrix.m[0][3];
        trans->y = matrix.m[1][3];
        trans->z = matrix.m[2][3];
    }
}

void* al::ActorParamHolder::findParam(const char* paramName)
{
    s32 value;
    al::ActorParamInfo* actorParamInfo;
    s32 i = 0;
    if (mParamNum > 0) {
        for (;;) {
            actorParamInfo = &mParams[i];
            if (al::isEqualString(actorParamInfo->mName, paramName)) break;
            i++;
            if (mParamNum <= i) goto L18;
        }
        if (actorParamInfo) {
            value = actorParamInfo->mValue;
            return (void*)value;
        }
    }
L18:;
    value = (s32)data_003AE9F0;
    return (void*)value;
}

sead::Vector3f& al::Collider::getRecentOnGroundNormal(u32 interval)
{
    if (!(mFloorDepth >= 0.0f)) return *(mTimeInAir <= interval ? &mLastFloorNormal : &sDefaultGroundNormal);
    return mFloorHitInfo.mTriangle.getFaceNormal();
}
