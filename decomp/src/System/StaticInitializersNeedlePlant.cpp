#include "System/StaticInitializersNeedlePlant.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Demo/DemoDefault.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/BrosStateMoveParts.hpp"
#include "Enemy/EnemyCounterParts.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/KillerMagnum.hpp"
#include "Enemy/NeedlePlant.hpp"
#include "Enemy/PackunFlower.hpp"
#include "Enemy/PackunFlowerExeTurn.hpp"
#include "Enemy/TeresaGroup.hpp"
#include "Item/CoinGenerator.hpp"
#include "Item/KinokoPoison.hpp"
#include "Item/PatapataWing.hpp"
#include "Item/PatapataWingAppear.hpp"
#include "Layout/CounterMario.hpp"
#include "Layout/CounterWorld.hpp"
#include "Layout/DualWipeTryStartClose.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/GameOverMenuParts.hpp"
#include "Layout/PauseMenuMapParts.hpp"
#include "Layout/PhotoLayoutEnableSkip.hpp"
#include "Layout/PhotoLayoutParts.hpp"
#include "Layout/StaffRollFin.hpp"
#include "Layout/StaffRollJob.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Library/Layout/WipeSimpleOpen.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/BreakModel.hpp"
#include "Library/MapObj/FallMapParts.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ClockMapPartsNrvRotate.hpp"
#include "Library/Nerve/ClockMapPartsNrvRotateSign.hpp"
#include "Library/Nerve/ClockMapPartsNrvWait.hpp"
#include "Library/Nerve/CounterMarioNrvEnd.hpp"
#include "Library/Nerve/CounterMarioNrvFlash.hpp"
#include "Library/Nerve/DemoEndRollFlyControllerNrvReturn.hpp"
#include "Library/Nerve/GyroLauncherNrvAim.hpp"
#include "Library/Nerve/GyroLauncherNrvCancel.hpp"
#include "Library/Nerve/InkOnScreenNrvAppear.hpp"
#include "Library/Nerve/InkOnScreenNrvBlow.hpp"
#include "Library/Nerve/InkOnScreenNrvEnd.hpp"
#include "Library/Nerve/InkOnScreenNrvHidden.hpp"
#include "Library/Nerve/InkOnScreenNrvWait.hpp"
#include "Library/Nerve/LavaConveyerNrvDownMove.hpp"
#include "Library/Nerve/LavaConveyerNrvMove.hpp"
#include "Library/Nerve/LavaConveyerNrvUpMove.hpp"
#include "Library/Nerve/NeedlePlantNrvReaction.hpp"
#include "Library/Nerve/NerveAction.hpp"
#include "Library/Nerve/PhotoLayoutNrvAlbumAppear.hpp"
#include "Library/Nerve/PhotoLayoutNrvUnused.hpp"
#include "Library/Nerve/SlideMapPartsNrvMove.hpp"
#include "Library/Nerve/StaffRollFinNrvUnused.hpp"
#include "Library/Nerve/StaffRollJobNrvUnused.hpp"
#include "Library/Nn/CfgCommands.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nw/AdshrCurve.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/DateTimeUnixTime.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/HeapMgr.hpp"
#include "Library/Sead/SoundHeap.hpp"
#include "Library/Sound/AudioEffect.hpp"
#include "MapObj/BalanceTruck.hpp"
#include "MapObj/BlockRoulette.hpp"
#include "MapObj/CandlestandObserver.hpp"
#include "MapObj/ClockMapParts.hpp"
#include "MapObj/GeneratorBox.hpp"
#include "MapObj/GyroLauncherExeBindStart.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/LavaConveyerParts.hpp"
#include "MapObj/NeedleRoller.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerConstLuigi.hpp"
#include "Player/PlayerHitSensorParams.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScenePause.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Scene/StageSceneStateGameOverParts.hpp"
#include "Sound/LuigiSoundReplacer.hpp"
#include "Sound/PlayerSoundReplacer.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/PhotoFileUtil.hpp"
#include "System/PhotoPath.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern u8 data_003A2008[];
extern u8 data_003AEBE4[];
extern u8 data_003AEBF4[];
extern u8 data_003AEC04[];
extern u8 data_003B2AC4[];
extern u8 data_003B2AD4[];
extern u8 data_003B6F5C[];
extern u8 data_003B6F6C[];
extern u8 data_003B6F7C[];
extern u8 data_003B6F8C[];
extern u8 data_003B6F9C[];
extern u8 data_003B7154[];
extern u8 data_003B7164[];
extern u8 data_003B7174[];
extern u8 data_003B7184[];
extern u8 data_003B7194[];
extern u8 data_003B71A4[];
extern u8 data_003B7B4C[];
extern u8 data_003B7B5C[];
extern u8 data_003B7B6C[];
extern u8 data_003B7B7C[];
extern u8 data_003B7B8C[];
extern u8 data_003B7BAC[];
extern u8 data_003B7BBC[];
extern u8 data_003B8248[];
extern u8 data_003B8258[];
extern u8 data_003B8268[];
extern u8 data_003B8278[];
extern u8 data_003B8308[];
extern u8 data_003B8318[];
extern u8 data_003B8328[];
extern u8 data_003B8338[];
extern u8 data_003B8348[];
extern u8 data_003B8358[];
extern u8 data_003B8E8C[];
extern u8 data_003B8E9C[];
extern u8 data_003B8EAC[];
extern u8 data_003B8EBC[];
extern u8 data_003B8ECC[];
extern u8 data_003B96F8[];
extern u8 data_003B9708[];
extern u8 data_003B9718[];
extern u8 data_003B9728[];
extern u8 data_003B9738[];
extern u8 data_003B9754[];
extern u8 data_003B9764[];
extern u8 data_003B9774[];
extern u8 data_003B9784[];
extern u8 data_003BA54C[];
extern u8 data_003BA55C[];
extern u8 data_003BA56C[];
extern u8 data_003BA57C[];
extern u8 data_003BA8A8[];
extern u8 data_003BA8B8[];
extern u8 data_003BA8C8[];
extern u8 data_003BA8D8[];
extern u8 data_003BA8E8[];
extern u8 data_003BA8F8[];
extern u8 data_003BA908[];
extern u8 data_003BA918[];
extern u8 data_003BA928[];
extern u8 data_003BA938[];
extern u8 data_003BA948[];
extern u8 data_003BAD38[];
extern u8 data_003BAE54[];
extern u8 data_003BAE64[];
extern u8 data_003BAE74[];
extern u8 data_003BAE84[];
extern u8 data_003BAE94[];
extern u8 data_003BAEA4[];
extern u8 data_003BAEB4[];
extern u8 data_003BAEC4[];
extern u8 data_003BAED4[];
extern u8 data_003BAEE4[];
extern u8 data_003BAEF4[];
extern u8 data_003BAF04[];
extern u8 data_003BAF14[];
extern u8 data_003BAF24[];
extern u8 data_003BAF34[];
extern u8 data_003BAF44[];
extern u8 data_003BAF54[];
extern u8 data_003BAF64[];
extern u8 data_003BAF74[];
extern u8 data_003BAF84[];
extern u8 data_003BAF94[];
extern u8 data_003BBA30[];
extern u8 data_003BBA40[];
extern u8 data_003BBA50[];
extern u8 data_003BBA60[];
extern u8 data_003BBA70[];
extern u8 data_003BC010[];
extern u8 data_003BC020[];
extern u8 data_003BC030[];
extern u8 data_003BC040[];
extern u8 data_003BC050[];
extern u8 data_003BC060[];
extern u8 data_003BC070[];
extern u8 data_003BC080[];
extern u8 data_003BC738[];
extern u8 data_003BCE4C[];
extern u8 data_003BCE5C[];
extern u8 data_003BCE6C[];
extern u8 data_003BD0F0[];
extern u8 data_003BD1AC[];
extern u8 data_003BD1BC[];
extern u8 data_003BD420[];
extern u8 data_003BD434[];
extern u8 data_003BD448[];
extern u8 data_003BD45C[];
extern u8 data_003BD578[];
extern u8 data_003BD588[];
extern u8 data_003BDA18[];
extern u8 data_003BDA28[];
extern u8 data_003BDA38[];
extern u8 data_003BDA48[];
extern u8 data_003BDA58[];
extern u8 data_003BDC08[];
extern u8 data_003BDC18[];
extern u8 data_003BDC28[];
extern u8 data_003BDC38[];
extern u8 data_003BE0C4[];
extern u8 data_003BE0D4[];
extern u8 data_003BE0E4[];
extern u8 data_003BE0F4[];
extern u8 data_003BE104[];
extern u8 data_003BE114[];
extern u8 data_003BE124[];
extern u8 data_003BE134[];
extern u8 data_003BE144[];
extern u8 data_003BE5FC[];
extern u8 data_003BE610[];
extern u8 data_003BE624[];
extern u8 data_003BE638[];
extern u8 data_003BE9A0[];
extern u8 data_003BE9B0[];
extern u8 data_003BE9C0[];
extern u8 data_003BE9D0[];
extern u8 data_003BEA08[];
extern u8 data_003BEA18[];
extern u8 data_003BEA28[];
extern u8 data_003BF340[];
extern u8 data_003C025C[];
extern u8 data_003C026C[];
extern u8 data_003C027C[];
extern u8 data_003C028C[];
extern u8 data_003C029C[];
extern u8 data_003C02AC[];
extern u8 data_003C02BC[];
extern u8 data_003C02CC[];
extern u8 data_003C02DC[];
extern u8 data_003C02EC[];
extern u8 data_003C02FC[];
extern u8 data_003C07BC[];
extern u8 data_003C07CC[];
extern u8 data_003C07DC[];
extern u8 data_003C1158[];
extern u8 data_003C1168[];
extern u8 data_003C1178[];
extern u8 data_003C1424[];
extern u8 data_003C166C[];
extern u8 data_003C167C[];
extern u8 data_003C168C[];
extern u8 data_003C169C[];
extern u8 data_003C16AC[];
extern u8 data_003C16BC[];
extern u8 data_003C2304[];
extern u8 data_003C2318[];
extern u8 data_003C232C[];
extern u8 data_003C2340[];
extern u8 data_003C2354[];
extern u8 data_003CAAB4[];
extern u8 data_003CC4B4[];
extern sead::SafeString sMainString;
extern s32 data_003E26B0;
extern s32 data_003EF000;
extern s32 data_003EF004;
extern u8 data_003EF264[];
extern s32 data_003F1350;
extern s32 data_003F1358;
extern s32 data_003F135C;
extern s32 data_003F1360;
extern s32 data_003F1364;
extern s32 data_003F1368;
extern const char* sPhotoPrivateDirectories[2];
extern const char* data_003F1370;
extern s32 data_003F1374;
extern s32 data_003F1378;
extern s32 data_003F137C;
extern s32 data_003F1380;
extern s32 data_003F1384;
extern s32 data_003F1388;
extern CounterMarioNrvEnd sCounterMarioNrvEnd;
extern PhotoLayoutNrvUnused sPhotoLayoutNrvUnused;
extern PhotoLayoutNrvAlbumAppear sPhotoLayoutNrvAlbumAppear;
extern nw::ut::internal::RuntimeTypeInfo sTypeInfo_003F1A90;
extern ClockMapPartsNrvRotateSign sClockMapPartsNrvRotateSign;
extern ClockMapPartsNrvRotate sClockMapPartsNrvRotate;
extern ClockMapPartsNrvWait sClockMapPartsNrvWait;
extern GyroLauncherNrvCancel sGyroLauncherNrvCancel;
extern LavaConveyerNrvUpMove sLavaConveyerNrvUpMove;
extern LavaConveyerNrvMove sLavaConveyerNrvMove;
extern LavaConveyerNrvDownMove sLavaConveyerNrvDownMove;
extern NeedlePlantNrvReaction sNeedlePlantNrvReaction;
extern StaffRollFinNrvUnused sStaffRollFinNrvUnused;
extern f32 data_003F3244;
extern f32 data_003F3248;
extern StaffRollJobNrvUnused sStaffRollJobNrvUnused;
extern f32 data_003F3258;
extern f32 data_003F325C;
extern InkOnScreenNrvAppear sInkOnScreenNrvAppear;
extern InkOnScreenNrvWait sInkOnScreenNrvWait;
extern InkOnScreenNrvHidden sInkOnScreenNrvHidden;
extern InkOnScreenNrvBlow sInkOnScreenNrvBlow;
extern InkOnScreenNrvEnd sInkOnScreenNrvEnd;
extern s32 data_003F73A8;
extern s32 data_003F73AC;
extern s32 data_003F73B0;
extern s32 data_003F73B4;
extern u8 data_003F73DC[];
extern u8 data_00424958[];
extern f32 data_0042FD04;
extern f32 data_0042FD08;
extern f32 data_0042FD0C;
extern f32 data_0042FD10;
extern f32 data_0042FD14;
extern f32 data_0042FD18;

void initNeedlePlantStatics()
{
    (s32&)sNeedlePlantNrvWait = (s32)data_003BE9A0;
    (s32&)sNeedlePlantNrvBreak = (s32)data_003BE9B0;
    (s32&)sNeedlePlantNrvReaction = (s32)data_003BE9C0;
    (s32&)sNeedlePlantNrvBlowDown = (s32)data_003BE9D0;
}

void initPhotoLayoutStatics()
{
    (s32&)sPhotoLayoutNrvUnused = (s32)data_003B8308;
    (s32&)sPhotoLayoutNrvAlbumAppear = (s32)data_003B8318;
    (s32&)sPhotoLayoutNrvAppear = (s32)data_003B8328;
    (s32&)sPhotoLayoutNrvWait = (s32)data_003B8338;
    (s32&)sPhotoLayoutNrvSave = (s32)data_003B8348;
    (s32&)sPhotoLayoutNrvEnd = (s32)data_003B8358;
}

void initPlayerActorStatics()
{
    new ((void*)data_003EF264) PlayerSoundReplacer();
    new ((void*)data_00424958) LuigiSoundReplacer();
    sWearBoxTailOffset.x = 8.0f;
    sWearBoxTailOffset.y = 0.0f;
    sWearBoxTailOffset.z = 0.0f;
    sPlayerHitSensorParams[0].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParams[0].mHead.mOffset.y = 110.0f;
    sPlayerHitSensorParams[0].mHead.mOffset.z = 0.0f;
    sPlayerHitSensorParams[0].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParams[0].mBody.mOffset.y = 75.0f;
    sPlayerHitSensorParams[0].mBody.mOffset.z = 0.0f;
    sPlayerHitSensorParams[0].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParams[0].mFoot.mOffset.y = 40.0f;
    sPlayerHitSensorParams[0].mFoot.mOffset.z = 0.0f;
    sPlayerHitSensorParams[1].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParams[1].mHead.mOffset.y = 70.0f;
    sPlayerHitSensorParams[1].mHead.mOffset.z = 0.0f;
    sPlayerHitSensorParams[1].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParams[1].mBody.mOffset.y = 50.0f;
    sPlayerHitSensorParams[1].mBody.mOffset.z = 0.0f;
    sPlayerHitSensorParams[1].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParams[1].mFoot.mOffset.y = 30.0f;
    sPlayerHitSensorParams[1].mFoot.mOffset.z = 0.0f;
    sPlayerHitSensorParams[2].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParams[2].mHead.mOffset.y = 110.0f;
    sPlayerHitSensorParams[2].mHead.mOffset.z = 0.0f;
    sPlayerHitSensorParams[2].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParams[2].mBody.mOffset.y = 75.0f;
    sPlayerHitSensorParams[2].mBody.mOffset.z = 0.0f;
    sPlayerHitSensorParams[2].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParams[2].mFoot.mOffset.y = 40.0f;
    sPlayerHitSensorParams[2].mFoot.mOffset.z = 0.0f;
    sPlayerHitSensorParams[3].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParams[3].mHead.mOffset.y = 110.0f;
    sPlayerHitSensorParams[3].mHead.mOffset.z = 0.0f;
    sPlayerHitSensorParams[3].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParams[3].mBody.mOffset.y = 75.0f;
    sPlayerHitSensorParams[3].mBody.mOffset.z = 0.0f;
    sPlayerHitSensorParams[3].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParams[3].mFoot.mOffset.y = 40.0f;
    sPlayerHitSensorParams[3].mFoot.mOffset.z = 0.0f;
    sPlayerHitSensorParams[4].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParams[4].mHead.mOffset.y = 110.0f;
    sPlayerHitSensorParams[4].mHead.mOffset.z = 0.0f;
    sPlayerHitSensorParams[4].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParams[4].mBody.mOffset.y = 75.0f;
    sPlayerHitSensorParams[4].mBody.mOffset.z = 0.0f;
    sPlayerHitSensorParams[4].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParams[4].mFoot.mOffset.y = 40.0f;
    sPlayerHitSensorParams[4].mFoot.mOffset.z = 0.0f;
    sPlayerHitSensorParams[5].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParams[5].mHead.mOffset.y = 110.0f;
    sPlayerHitSensorParams[5].mHead.mOffset.z = 0.0f;
    sPlayerHitSensorParams[5].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParams[5].mBody.mOffset.y = 75.0f;
    sPlayerHitSensorParams[5].mBody.mOffset.z = 0.0f;
    sPlayerHitSensorParams[5].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParams[5].mFoot.mOffset.y = 40.0f;
    sPlayerHitSensorParams[5].mFoot.mOffset.z = 0.0f;
    sPlayerHitSensorParams[6].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParams[6].mHead.mOffset.y = 110.0f;
    sPlayerHitSensorParams[6].mHead.mOffset.z = 0.0f;
    sPlayerHitSensorParams[6].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParams[6].mBody.mOffset.y = 75.0f;
    sPlayerHitSensorParams[6].mBody.mOffset.z = 0.0f;
    sPlayerHitSensorParams[6].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParams[6].mFoot.mOffset.y = 40.0f;
    sPlayerHitSensorParams[6].mFoot.mOffset.z = 0.0f;
    sPlayerHitSensorParamsPole[0].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[0].mHead.mOffset.y = 50.0f;
    sPlayerHitSensorParamsPole[0].mHead.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[0].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[0].mBody.mOffset.y = 15.0f;
    sPlayerHitSensorParamsPole[0].mBody.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[0].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[0].mFoot.mOffset.y = -20.0f;
    sPlayerHitSensorParamsPole[0].mFoot.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[1].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[1].mHead.mOffset.y = 10.0f;
    sPlayerHitSensorParamsPole[1].mHead.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[1].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[1].mBody.mOffset.y = -10.0f;
    sPlayerHitSensorParamsPole[1].mBody.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[1].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[1].mFoot.mOffset.y = -30.0f;
    sPlayerHitSensorParamsPole[1].mFoot.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[2].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[2].mHead.mOffset.y = 50.0f;
    sPlayerHitSensorParamsPole[2].mHead.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[2].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[2].mBody.mOffset.y = 15.0f;
    sPlayerHitSensorParamsPole[2].mBody.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[2].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[2].mFoot.mOffset.y = -20.0f;
    sPlayerHitSensorParamsPole[2].mFoot.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[3].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[3].mHead.mOffset.y = 50.0f;
    sPlayerHitSensorParamsPole[3].mHead.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[3].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[3].mBody.mOffset.y = 15.0f;
    sPlayerHitSensorParamsPole[3].mBody.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[3].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[3].mFoot.mOffset.y = -20.0f;
    sPlayerHitSensorParamsPole[3].mFoot.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[4].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[4].mHead.mOffset.y = 50.0f;
    sPlayerHitSensorParamsPole[4].mHead.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[4].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[4].mBody.mOffset.y = 15.0f;
    sPlayerHitSensorParamsPole[4].mBody.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[4].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[4].mFoot.mOffset.y = -20.0f;
    sPlayerHitSensorParamsPole[4].mFoot.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[5].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[5].mHead.mOffset.y = 50.0f;
    sPlayerHitSensorParamsPole[5].mHead.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[5].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[5].mBody.mOffset.y = 15.0f;
    sPlayerHitSensorParamsPole[5].mBody.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[5].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[5].mFoot.mOffset.y = -20.0f;
    sPlayerHitSensorParamsPole[5].mFoot.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[6].mHead.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[6].mHead.mOffset.y = 50.0f;
    sPlayerHitSensorParamsPole[6].mHead.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[6].mBody.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[6].mBody.mOffset.y = 15.0f;
    sPlayerHitSensorParamsPole[6].mBody.mOffset.z = -50.0f;
    sPlayerHitSensorParamsPole[6].mFoot.mOffset.x = 0.0f;
    sPlayerHitSensorParamsPole[6].mFoot.mOffset.y = -20.0f;
    sPlayerHitSensorParamsPole[6].mFoot.mOffset.z = -50.0f;
}

void initPlayerConstStatics()
{
    data_003EFF4C = data_003EFAEC + 10.0f;
    data_003EFF50 = (s32)data_003CC4B4;
    data_003EFF54 = (s32)data_003CAAB4;
}

void initTeresaGroupStatics()
{
    (s32&)sTeresaGroupNrvWait = (s32)data_003BC738;
}

void initAreaLightStatics()
{
    s32 b1b8[93];
    field<f32>(b1b8, 0x140) = -1.0f;
    field<f32>(b1b8, 0x100) = 0.2f;
    field<f32>(b1b8, 0x104) = 0.2f;
    field<f32>(b1b8, 0x108) = 0.2f;
    field<f32>(b1b8, 0x10C) = 1.0f;
    field<f32>(b1b8, 0x144) = -1.0f;
    field<f32>(b1b8, 0x148) = -0.7f;
    ((sead::Color4f*)((s32)b1b8 + 0x100))->clamp();
    field<f32>(b1b8, 0xC0) = 0.5f;
    field<f32>(b1b8, 0xC4) = 0.5f;
    field<f32>(b1b8, 0xC8) = 0.5f;
    field<f32>(b1b8, 0xCC) = 1.0f;
    ((sead::Color4f*)((s32)b1b8 + 0xC0))->clamp();
    field<f32>(b1b8, 0x80) = 0.5f;
    field<f32>(b1b8, 0x84) = 0.5f;
    field<f32>(b1b8, 0x88) = 0.5f;
    field<f32>(b1b8, 0x8C) = 1.0f;
    ((sead::Color4f*)((s32)b1b8 + 128))->clamp();
    field<f32>(b1b8, 0x48) = 0.21f;
    field<f32>(b1b8, 0x4C) = 1.0f;
    field<f32>(b1b8, 0x40) = 0.23f;
    field<f32>(b1b8, 0x44) = 0.22f;
    ((sead::Color4f*)((s32)b1b8 + 64))->clamp();
    field<f32>(b1b8, 0x8) = 0.21f;
    field<f32>(b1b8, 0xC) = 1.0f;
    field<f32>(b1b8, 0x0) = 0.23f;
    field<f32>(b1b8, 0x4) = 0.22f;
    ((sead::Color4f*)b1b8)->clamp();
    sDefaultPlayerLightParam.init(*(sead::Color4f*)b1b8, *(sead::Color4f*)((s32)b1b8 + 64), *(sead::Color4f*)((s32)b1b8 + 128), *(sead::Color4f*)((s32)b1b8 + 0xC0), *(sead::Color4f*)((s32)b1b8 + 0x100), *(sead::Vector3f*)((s32)b1b8 + 0x140), true);
    field<f32>(b1b8, 0x14C) = -1.0f;
    field<f32>(b1b8, 0x110) = 0.2f;
    field<f32>(b1b8, 0x114) = 0.2f;
    field<f32>(b1b8, 0x118) = 0.2f;
    field<f32>(b1b8, 0x11C) = 1.0f;
    field<f32>(b1b8, 0x150) = -1.0f;
    field<f32>(b1b8, 0x154) = -0.7f;
    ((sead::Color4f*)((s32)b1b8 + 0x110))->clamp();
    field<f32>(b1b8, 0xD0) = 0.5f;
    field<f32>(b1b8, 0xD4) = 0.5f;
    field<f32>(b1b8, 0xD8) = 0.5f;
    field<f32>(b1b8, 0xDC) = 1.0f;
    ((sead::Color4f*)((s32)b1b8 + 0xD0))->clamp();
    field<f32>(b1b8, 0x90) = 0.5f;
    field<f32>(b1b8, 0x94) = 0.5f;
    field<f32>(b1b8, 0x98) = 0.5f;
    field<f32>(b1b8, 0x9C) = 1.0f;
    ((sead::Color4f*)((s32)b1b8 + 0x90))->clamp();
    field<f32>(b1b8, 0x58) = 0.21f;
    field<f32>(b1b8, 0x5C) = 1.0f;
    field<f32>(b1b8, 0x50) = 0.23f;
    field<f32>(b1b8, 0x54) = 0.22f;
    ((sead::Color4f*)((s32)b1b8 + 0x50))->clamp();
    field<f32>(b1b8, 0x18) = 0.21f;
    field<f32>(b1b8, 0x1C) = 1.0f;
    field<f32>(b1b8, 0x10) = 0.23f;
    field<f32>(b1b8, 0x14) = 0.22f;
    ((sead::Color4f*)((s32)b1b8 + 16))->clamp();
    sDefaultCharaLightParam.init(*(sead::Color4f*)((s32)b1b8 + 16), *(sead::Color4f*)((s32)b1b8 + 0x50), *(sead::Color4f*)((s32)b1b8 + 0x90), *(sead::Color4f*)((s32)b1b8 + 0xD0), *(sead::Color4f*)((s32)b1b8 + 0x110), *(sead::Vector3f*)((s32)b1b8 + 0x14C), true);
    field<f32>(b1b8, 0x158) = -1.0f;
    field<f32>(b1b8, 0x120) = 0.2f;
    field<f32>(b1b8, 0x124) = 0.2f;
    field<f32>(b1b8, 0x128) = 0.2f;
    field<f32>(b1b8, 0x12C) = 1.0f;
    field<f32>(b1b8, 0x15C) = -1.0f;
    field<f32>(b1b8, 0x160) = -0.7f;
    ((sead::Color4f*)((s32)b1b8 + 0x120))->clamp();
    field<f32>(b1b8, 0xE0) = 0.5f;
    field<f32>(b1b8, 0xE4) = 0.5f;
    field<f32>(b1b8, 0xE8) = 0.5f;
    field<f32>(b1b8, 0xEC) = 1.0f;
    ((sead::Color4f*)((s32)b1b8 + 0xE0))->clamp();
    field<f32>(b1b8, 0xA0) = 0.5f;
    field<f32>(b1b8, 0xA4) = 0.5f;
    field<f32>(b1b8, 0xA8) = 0.5f;
    field<f32>(b1b8, 0xAC) = 1.0f;
    ((sead::Color4f*)((s32)b1b8 + 0xA0))->clamp();
    field<f32>(b1b8, 0x68) = 0.21f;
    field<f32>(b1b8, 0x6C) = 1.0f;
    field<f32>(b1b8, 0x60) = 0.23f;
    field<f32>(b1b8, 0x64) = 0.22f;
    ((sead::Color4f*)((s32)b1b8 + 0x60))->clamp();
    field<f32>(b1b8, 0x28) = 0.21f;
    field<f32>(b1b8, 0x2C) = 1.0f;
    field<f32>(b1b8, 0x20) = 0.23f;
    field<f32>(b1b8, 0x24) = 0.22f;
    ((sead::Color4f*)((s32)b1b8 + 32))->clamp();
    sDefaultObjLightParam.init(*(sead::Color4f*)((s32)b1b8 + 32), *(sead::Color4f*)((s32)b1b8 + 0x60), *(sead::Color4f*)((s32)b1b8 + 0xA0), *(sead::Color4f*)((s32)b1b8 + 0xE0), *(sead::Color4f*)((s32)b1b8 + 0x120), *(sead::Vector3f*)((s32)b1b8 + 0x158), true);
    field<f32>(b1b8, 0x164) = 0.0f;
    field<f32>(b1b8, 0x168) = -1.0f;
    field<f32>(b1b8, 0x16C) = 0.0f;
    field<f32>(b1b8, 0x130) = 0.6f;
    field<f32>(b1b8, 0x134) = 0.6f;
    field<f32>(b1b8, 0x138) = 0.6f;
    field<f32>(b1b8, 0x13C) = 1.0f;
    ((sead::Color4f*)((s32)b1b8 + 0x130))->clamp();
    field<f32>(b1b8, 0xF0) = 0.5f;
    field<f32>(b1b8, 0xF4) = 0.5f;
    field<f32>(b1b8, 0xF8) = 0.5f;
    field<f32>(b1b8, 0xFC) = 1.0f;
    ((sead::Color4f*)((s32)b1b8 + 0xF0))->clamp();
    field<f32>(b1b8, 0xB0) = 0.5f;
    field<f32>(b1b8, 0xB4) = 0.5f;
    field<f32>(b1b8, 0xB8) = 0.5f;
    field<f32>(b1b8, 0xBC) = 1.0f;
    ((sead::Color4f*)((s32)b1b8 + 0xB0))->clamp();
    field<f32>(b1b8, 0x70) = 0.5f;
    field<f32>(b1b8, 0x74) = 0.5f;
    field<f32>(b1b8, 0x78) = 0.5f;
    field<f32>(b1b8, 0x7C) = 1.0f;
    ((sead::Color4f*)((s32)b1b8 + 0x70))->clamp();
    field<f32>(b1b8, 0x30) = 0.0f;
    field<f32>(b1b8, 0x34) = 0.0f;
    field<f32>(b1b8, 0x38) = 0.0f;
    field<f32>(b1b8, 0x3C) = 1.0f;
    ((sead::Color4f*)((s32)b1b8 + 0x30))->clamp();
    sDefaultMapLightParam.init(*(sead::Color4f*)((s32)b1b8 + 0x30), *(sead::Color4f*)((s32)b1b8 + 0x70), *(sead::Color4f*)((s32)b1b8 + 0xB0), *(sead::Color4f*)((s32)b1b8 + 0xF0), *(sead::Color4f*)((s32)b1b8 + 0x130), *(sead::Vector3f*)((s32)b1b8 + 0x164), false);
}

void initCecDaemonStatics()
{
    s32 isFailed;
    sCecDaemonLock.mLock = 0;
    do {
        s32 oldValue = ldrex((s32)&sCecDaemonLock);
        isFailed = strex(1, (s32)&sCecDaemonLock);
    } while (isFailed != 0);
    sCecDaemonLock.mOwner = 0;
    data_00421290 = NULL;
    __aeabi_atexit();
}

void initCfgSessionStatics()
{
    sCfgSession = 0;
}

// The type information of a class without a parent; 003862E0 and 00389168 set those of two of its children. No function asks for any of them.
void initTypeInfo_00384D14()
{
    sTypeInfo_003F1AC0.mParent = NULL;
}

void initPictureTypeInfo()
{
    sPictureTypeInfo.mParent = &sPaneTypeInfo;
}

void initTextBoxTypeInfo()
{
    sTextBoxTypeInfo.mParent = &sPaneTypeInfo;
}

void initHeapMgrStatics()
{
    new ((void*)&sDefaultArena) sead::Arena();
    sRootHeapNum = 0;
    sMaxRootHeapNum = 0;
    sRootHeaps = NULL;
    ((sead::PtrArrayImpl*)&sRootHeapNum)->setBuffer(4, (void*)data_003F73DC);
}

// Nothing uses the word that it clears.
void func_00384DA4()
{
    data_003E26B0 = 0;
}

void initSrvSessionStatics()
{
    sSrvSession = 0;
}

// The list of all heaps of nw::ut (HeapBase).
void initHeapBaseStatics()
{
    sHeaps.mCount = 0;
    sHeaps.mNode.mNext = &sHeaps.mNode;
    sHeaps.mNode.mPrev = &sHeaps.mNode;
    __aeabi_atexit();
}

void initBalanceTruckStatics()
{
    (s32&)sBalanceTruckNrvFall = (s32)data_003BCE4C;
    (s32&)sBalanceTruckNrvOnGround = (s32)data_003BCE5C;
    (s32&)sBalanceTruckNrvRail = (s32)data_003BCE6C;
}

void initBunbunStateBattleStatics()
{
    (s32&)sBunbunStateBattleNrvWait = (s32)data_003C025C;
    (s32&)sBunbunStateBattleNrvSpinAttack = (s32)data_003C026C;
    (s32&)sBunbunStateBattleNrvTired = (s32)data_003C027C;
    (s32&)sBunbunStateBattleNrvRecoverSign = (s32)data_003C028C;
    (s32&)sBunbunStateBattleNrvRecover = (s32)data_003C029C;
    (s32&)sBunbunStateBattleNrvPressDown = (s32)data_003C02AC;
    (s32&)sBunbunStateBattleNrvFireBallDown = (s32)data_003C02BC;
    (s32&)sBunbunStateBattleNrvTailDown = (s32)data_003C02CC;
    (s32&)sBunbunStateBattleNrvKouraAttack = (s32)data_003C02DC;
    (s32&)sBunbunStateBattleNrvDie = (s32)data_003C02EC;
    (s32&)sBunbunStateBattleNrvDiePressDown = (s32)data_003C02FC;
}

void initCounterMarioStatics()
{
    (s32&)sCounterMarioNrvAppear = (s32)data_003B7B4C;
    (s32&)sCounterMarioNrvWait = (s32)data_003B7B5C;
    (s32&)sCounterMarioNrvFlash = (s32)data_003B7B6C;
    (s32&)sCounterMarioNrvEnd = (s32)data_003B7B7C;
    (s32&)sCounterMarioNrvHide = (s32)data_003B7B8C;
}

void initCounterWorldStatics()
{
    (s32&)sCounterWorldNrvAppear = (s32)data_003B7BAC;
    (s32&)sCounterWorldNrvWait = (s32)data_003B7BBC;
}

void initEnemyCounterStatics()
{
    (s32&)sEnemyCounterNrvWait = (s32)data_003BAD38;
}

void initFallMapPartsStatics()
{
    (s32&)sFallMapPartsNrvAppear = (s32)data_003BDA18;
    (s32&)sFallMapPartsNrvWait = (s32)data_003BDA28;
    (s32&)sFallMapPartsNrvFallSign = (s32)data_003BDA38;
    (s32&)sFallMapPartsNrvFall = (s32)data_003BDA48;
    (s32&)sFallMapPartsNrvEnd = (s32)data_003BDA58;
}

void initFileInfoStatics()
{
    (s32&)sFileInfoNrvAppear = (s32)data_003B96F8;
    (s32&)sFileInfoNrvWait = (s32)data_003B9708;
    (s32&)sFileInfoNrvEnd = (s32)data_003B9718;
    (s32&)sFileInfoNrvDecideMii = (s32)data_003B9728;
    (s32&)sFileInfoNrvResetButton = (s32)data_003B9738;
}

void initGamaguchiKunStatics()
{
    (s32&)sGamaguchiKunNrvAppear = (s32)data_003BAE54;
    (s32&)sGamaguchiKunNrvFallWander = (s32)data_003BAE64;
    (s32&)sGamaguchiKunNrvFallRun = (s32)data_003BAE74;
    (s32&)sGamaguchiKunNrvLandWander = (s32)data_003BAE84;
    (s32&)sGamaguchiKunNrvLandRun = (s32)data_003BAE94;
    (s32&)sGamaguchiKunNrvLandTail = (s32)data_003BAEA4;
    (s32&)sGamaguchiKunNrvRecoverWander = (s32)data_003BAEB4;
    (s32&)sGamaguchiKunNrvRecoverRun = (s32)data_003BAEC4;
    (s32&)sGamaguchiKunNrvWander = (s32)data_003BAED4;
    (s32&)sGamaguchiKunNrvRun = (s32)data_003BAEE4;
    (s32&)sGamaguchiKunNrvFind = (s32)data_003BAEF4;
    (s32&)sGamaguchiKunNrvRunSide = (s32)data_003BAF04;
    (s32&)sGamaguchiKunNrvTrampled = (s32)data_003BAF14;
    (s32&)sGamaguchiKunNrvReactionTail = (s32)data_003BAF24;
    (s32&)sGamaguchiKunNrvDown = (s32)data_003BAF34;
    (s32&)sGamaguchiKunNrvPressDownPress = (s32)data_003BAF44;
    (s32&)sGamaguchiKunNrvPressDownBlow = (s32)data_003BAF54;
    (s32&)sGamaguchiKunNrvHipDropSpew = (s32)data_003BAF64;
    (s32&)sGamaguchiKunNrvBlowDown = (s32)data_003BAF74;
    (s32&)sGamaguchiKunNrvReactionDamage = (s32)data_003BAF84;
    (s32&)sGamaguchiKunNrvGoalKill = (s32)data_003BAF94;
    sGamaguchiKunCoinOffset.x = 0.0f;
    sGamaguchiKunCoinOffset.y = 150.0f;
    sGamaguchiKunCoinOffset.z = 0.0f;
    sGamaguchiKunItemOffset.x = 0.0f;
    sGamaguchiKunItemOffset.y = 50.0f;
    sGamaguchiKunItemOffset.z = 60.0f;
    sGamaguchiKunItemDir.x = 0.0f;
    sGamaguchiKunItemDir.y = 1.5f;
    sGamaguchiKunItemDir.z = 0.5f;
    new ((void*)&sGamaguchiKunWalkerStateParam) WalkerStateParam();
    new ((void*)&sGamaguchiKunWalkerStateWanderParam) WalkerStateWanderParam();
    new ((void*)&sGamaguchiKunBlowDownParam) EnemyStateBlowDownParam();
    sGamaguchiKunWalkerStateParam.mGravity = 6.0f;
    sGamaguchiKunWalkerStateParam.mAirFriction = 0.87f;
    sGamaguchiKunWalkerStateParam.mGroundFriction = 0.87f;
    sGamaguchiKunWalkerStateWanderParam.mWalkAccel = 1.0f;
    sGamaguchiKunWalkerStateParam.mSightDistance = 600.0f;
    sGamaguchiKunWalkerStateParam.mSightDegreeH = 120.0f;
    sGamaguchiKunWalkerStateParam.mSightDegreeV = 80.0f;
    sGamaguchiKunWalkerStateParam.mFallCheckDistance = 200.0f;
    sGamaguchiKunWalkerStateWanderParam.mWaitTime = 0x3C;
    sGamaguchiKunWalkerStateWanderParam.mWalkTime = 0x3C;
    sGamaguchiKunWalkerStateWanderParam.mTurnSpeedDegree = 10.0f;
    __aeabi_atexit();
}

void initGameOverMenuStatics()
{
    (s32&)sGameOverMenuNrvAppear = (s32)data_003B9754;
    (s32&)sGameOverMenuNrvWait = (s32)data_003B9764;
    (s32&)sGameOverMenuNrvDecideContinue = (s32)data_003B9774;
    (s32&)sGameOverMenuNrvDecideTitle = (s32)data_003B9784;
}

void initGeneratorBoxStatics()
{
    (s32&)sGeneratorBoxNrvWait = (s32)data_003BDC08;
    (s32&)sGeneratorBoxNrvReaction = (s32)data_003BDC18;
    (s32&)sGeneratorBoxNrvEmpty = (s32)data_003BDC28;
    (s32&)sGeneratorBoxNrvRecover = (s32)data_003BDC38;
}

void initGyroLauncherStatics()
{
    (s32&)sGyroLauncherNrvWait = (s32)data_003BE0C4;
    (s32&)sGyroLauncherNrvBindStart = (s32)data_003BE0D4;
    (s32&)sGyroLauncherNrvInside = (s32)data_003BE0E4;
    (s32&)sGyroLauncherNrvReady = (s32)data_003BE0F4;
    (s32&)sGyroLauncherNrvAim = (s32)data_003BE104;
    (s32&)sGyroLauncherNrvCancel = (s32)data_003BE114;
    (s32&)sGyroLauncherNrvDokanOut = (s32)data_003BE124;
    (s32&)sGyroLauncherNrvFly = (s32)data_003BE134;
    (s32&)sGyroLauncherNrvLand = (s32)data_003BE144;
    sGyroLauncherLaunchOffset.x = 0.0f;
    sGyroLauncherLaunchOffset.y = 200.0f;
    sGyroLauncherLaunchOffset.z = 0.0f;
    data_0042FD04 = -3000.0f;
    data_0042FD08 = 500.0f;
    data_0042FD0C = -2000.0f;
    data_0042FD10 = 0.0f;
    data_0042FD14 = 500.0f;
    data_0042FD18 = -2000.0f;
}

// Which folder holds the photos of which archive.
void initPhotoDirectoriesStatics()
{
    sPhotoPrivateDirectories[0] = (const char*)sPhotoPrivateDirectoryInternal;
    data_003F1370 = (const char*)sPhotoPrivateDirectorySdmc;
    data_003F1374 = data_003F1350;
    data_003F1378 = data_003F1358;
    s32 v = data_003F135C;
    data_003F137C = v;
    s32 v2 = data_003F1364;
    data_003F1380 = v2;
    s32 v3 = data_003F1360;
    data_003F1384 = v3;
    s32 v4 = data_003F1368;
    data_003F1388 = v4;
    sPhotoDirectoryPaths[0] = (const char16*)v;
    sPhotoDirectoryPaths[1] = (const char16*)v2;
    sPhotoDirectoryPaths[3] = (const char16*)v4;
    sPhotoDirectoryPaths[2] = (const char16*)v3;
}

void initKillerMagnumStatics()
{
    (s32&)sKillerMagnumNrvPrepare = (s32)data_003BBA30;
    (s32&)sKillerBaseNrvFly = (s32)data_003BBA40;
    (s32&)sKillerMagnumNrvFall = (s32)data_003BBA50;
    (s32&)sKillerBaseNrvExplosion = (s32)data_003BBA60;
    (s32&)sKillerMagnumNrvHipDropDown = (s32)data_003BBA70;
    new ((void*)&sKillerMagnumHipDropDownParam) EnemyStatePressDownParam();
}

void initKinokoPoisonStatics()
{
    (s32&)sKinokoPoisonNrvAppear = (s32)data_003B6F5C;
    (s32&)sKinokoPoisonNrvPopUpAbove = (s32)data_003B6F6C;
    (s32&)sKinokoPoisonNrvPopUpFront = (s32)data_003B6F7C;
    (s32&)sKinokoPoisonNrvMove = (s32)data_003B6F8C;
    (s32&)sKinokoPoisonNrvWait = (s32)data_003B6F9C;
}

void initLavaConveyerStatics()
{
    new ((void*)&sLavaConveyerNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sLavaConveyerNrvStandBy) al::NerveAction();
    (s32&)sLavaConveyerNrvStandBy = (s32)data_003BE5FC;
    new ((void*)&sLavaConveyerNrvUpMove) al::NerveAction();
    (s32&)sLavaConveyerNrvUpMove = (s32)data_003BE610;
    new ((void*)&sLavaConveyerNrvMove) al::NerveAction();
    (s32&)sLavaConveyerNrvMove = (s32)data_003BE624;
    new ((void*)&sLavaConveyerNrvDownMove) al::NerveAction();
    (s32&)sLavaConveyerNrvDownMove = (s32)data_003BE638;
}

void initNeedleRollerStatics()
{
    (s32&)sNeedleRollerNrvWait = (s32)data_003BEA08;
    (s32&)sNeedleRollerNrvMove = (s32)data_003BEA18;
    (s32&)sNeedleRollerNrvFreeMove = (s32)data_003BEA28;
}

void initPackunFlowerStatics()
{
    (s32&)sPackunFlowerNrvSleep = (s32)data_003BC010;
    (s32&)sPackunFlowerNrvFind = (s32)data_003BC020;
    (s32&)sPackunFlowerNrvWait = (s32)data_003BC030;
    (s32&)sPackunFlowerNrvTurn = (s32)data_003BC040;
    (s32&)sPackunFlowerNrvAttack = (s32)data_003BC050;
    (s32&)sPackunFlowerNrvAttackEnd = (s32)data_003BC060;
    (s32&)sPackunFlowerNrvPressDown = (s32)data_003BC070;
    (s32&)sPackunFlowerNrvBlowDown = (s32)data_003BC080;
}

void initPatapataWingStatics()
{
    (s32&)sPatapataWingNrvAppear = (s32)data_003B7154;
    (s32&)sPatapataWingNrvPopUpAbove = (s32)data_003B7164;
    (s32&)sPatapataWingNrvPopUpFront = (s32)data_003B7174;
    (s32&)sPatapataWingNrvWait = (s32)data_003B7184;
    (s32&)sPatapataWingNrvGot = (s32)data_003B7194;
    (s32&)sPatapataWingNrvPlaced = (s32)data_003B71A4;
}

void initPauseMenuMapStatics()
{
    (s32&)sPauseMenuMapNrvAppear = (s32)data_003B8248;
    (s32&)sPauseMenuMapNrvWait = (s32)data_003B8258;
    (s32&)sPauseMenuMapNrvEnd = (s32)data_003B8268;
    (s32&)sPauseMenuMapNrvSaveEnd = (s32)data_003B8278;
}

void initSoundEmitObjStatics()
{
    (s32&)sSoundEmitObjNrvWait = (s32)data_003BF340;
}

void initStaffRollFinStatics()
{
    (s32&)sStaffRollFinNrvAppear = (s32)data_003C166C;
    (s32&)sStaffRollFinNrvWait = (s32)data_003C167C;
    (s32&)sStaffRollFinNrvUnused = (s32)data_003C168C;
    data_003F3244 = 0.0f;
    data_003F3248 = 0.0f;
}

void initStaffRollJobStatics()
{
    (s32&)sStaffRollJobNrvAppear = (s32)data_003C169C;
    (s32&)sStaffRollJobNrvWait = (s32)data_003C16AC;
    (s32&)sStaffRollJobNrvUnused = (s32)data_003C16BC;
    data_003F3258 = 0.0f;
    data_003F325C = 0.0f;
}

void initWoodBoxTraceStatics()
{
    (s32&)sWoodBoxTraceNrvWait = (s32)data_003C1424;
}

void initBreakModelStatics()
{
    (s32&)sBreakModelNrvWait = (s32)data_003B2AC4;
    (s32&)sBreakModelNrvBreak = (s32)data_003B2AD4;
}

void initMainStringStatics()
{
    new ((void*)&sMainString) sead::SafeString("main");
    __aeabi_atexit();
}

void initWipeSimpleStatics()
{
    (s32&)sWipeSimpleNrvClose = (s32)data_003AEBE4;
    (s32&)sWipeSimpleNrvWait = (s32)data_003AEBF4;
    (s32&)sWipeSimpleNrvOpen = (s32)data_003AEC04;
}

void initSystemTimeOffsetStatics()
{
    data_003EF000 = 0x7898BFF;
    data_003EF004 = 0x574;
    sSystemTimeOffsetLow = 0x43323000;
    sSystemTimeOffsetHigh = -0x2DF;
}

// The type information of a class without a parent, among those of nw::gfx. Nothing asks for it.
void initTypeInfo_003858AC()
{
    sTypeInfo_003F1A90.mParent = NULL;
}

void initMaterialTypeInfo()
{
    sMaterialTypeInfo.mParent = &sSceneObjectTypeInfo;
}

void initSkeletonTypeInfo()
{
    sSkeletonTypeInfo.mParent = &sSceneObjectTypeInfo;
}

// An object whose function ends the process; nothing uses it.
void func_003858F0()
{
    data_003F73AC = 0;
    data_003F73B0 = 0;
    data_003F73B4 = 0;
    data_003F73A8 = (s32)data_003A2008;
    __aeabi_atexit();
}

void initBoundingTypeInfo()
{
    sBoundingTypeInfo.mParent = &sPaneTypeInfo;
}

void initTickFrequencyStatics()
{
    sTickFrequencyLow = 0xFFB0FF0;
    sTickFrequencyHigh = 0;
}

// Named by its place: nw::snd's BankFile stands there among files whose names have 12 letters.
void initBankFileStatics()
{
    sDefaultAdshrCurve.mAttack = 0x7F;
    sDefaultAdshrCurve.mDecay = 0x7F;
    sDefaultAdshrCurve.mSustain = 0x7F;
    sDefaultAdshrCurve.mHold = 0x7F;
    sDefaultAdshrCurve.mRelease = 0x7F;
}

void initReverbFilterSizeStatics()
{
    sDefaultReverbFilterSize.mCombLengths[0] = 0xBE0;
    sDefaultReverbFilterSize.mCombLengths[1] = 0xE60;
    sDefaultReverbFilterSize.mAllPassLength = 0x820;
}

void initBlockQuestionStatics()
{
    (s32&)sBlockQuestionNrvBlockItem = (s32)data_003BD0F0;
}

void initBlockRouletteStatics()
{
    (s32&)sBlockRouletteNrvRoulette = (s32)data_003BD1AC;
    (s32&)sBlockRouletteNrvEnd = (s32)data_003BD1BC;
}

void initBoomerangBrosStatics()
{
    (s32&)sBoomerangBrosNrvSwitchWait = (s32)data_003BA8A8;
    (s32&)sBoomerangBrosNrvStatueWait = (s32)data_003BA8B8;
    (s32&)sBoomerangBrosNrvAppear = (s32)data_003BA8C8;
    (s32&)sBoomerangBrosNrvWait = (s32)data_003BA8D8;
    (s32&)sBoomerangBrosNrvJump = (s32)data_003BA8E8;
    (s32&)sBoomerangBrosNrvAttack = (s32)data_003BA8F8;
    (s32&)sBoomerangBrosNrvPressDown = (s32)data_003BA908;
    (s32&)sBoomerangBrosNrvPressDownBlow = (s32)data_003BA918;
    (s32&)sBoomerangBrosNrvBlowDown = (s32)data_003BA928;
    (s32&)sBoomerangBrosNrvHipDropDown = (s32)data_003BA938;
    (s32&)sBoomerangBrosNrvDead = (s32)data_003BA948;
}

void initBrosStateMoveStatics()
{
    (s32&)sBrosStateMoveNrvStart = (s32)data_003C07BC;
    (s32&)sBrosStateMoveNrvJump = (s32)data_003C07CC;
    (s32&)sBrosStateMoveNrvEnd = (s32)data_003C07DC;
}

void initClockMapPartsStatics()
{
    new ((void*)&sClockMapPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sClockMapPartsNrvStandBy) al::NerveAction();
    (s32&)sClockMapPartsNrvStandBy = (s32)data_003BD420;
    new ((void*)&sClockMapPartsNrvRotateSign) al::NerveAction();
    (s32&)sClockMapPartsNrvRotateSign = (s32)data_003BD434;
    new ((void*)&sClockMapPartsNrvRotate) al::NerveAction();
    (s32&)sClockMapPartsNrvRotate = (s32)data_003BD448;
    new ((void*)&sClockMapPartsNrvWait) al::NerveAction();
    (s32&)sClockMapPartsNrvWait = (s32)data_003BD45C;
}

void initCoinGeneratorStatics()
{
    (s32&)sCoinGeneratorNrvWait = (s32)data_003BD578;
    (s32&)sCoinGeneratorNrvGenerate = (s32)data_003BD588;
}

void initDemoDefaultStatics()
{
    (s32&)sDemoDefaultNrvCut1 = (s32)data_003B8E8C;
    (s32&)sDemoDefaultNrvCut2 = (s32)data_003B8E9C;
    (s32&)sDemoDefaultNrvCut3 = (s32)data_003B8EAC;
    (s32&)sDemoDefaultNrvCut4 = (s32)data_003B8EBC;
    (s32&)sDemoDefaultNrvCut5 = (s32)data_003B8ECC;
}

void initDemoEndRollFlyControllerStatics()
{
    (s32&)sDemoEndRollFlyControllerNrvWait = (s32)data_003BA54C;
    (s32&)sDemoEndRollFlyControllerNrvMove = (s32)data_003BA55C;
    (s32&)sDemoEndRollFlyControllerNrvReturn = (s32)data_003BA56C;
    (s32&)sDemoEndRollFlyControllerNrvEnd = (s32)data_003BA57C;
}

void initInkOnScreenStatics()
{
    new ((void*)&sInkOnScreenNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sInkOnScreenNrvAppear) al::NerveAction();
    (s32&)sInkOnScreenNrvAppear = (s32)data_003C2304;
    new ((void*)&sInkOnScreenNrvWait) al::NerveAction();
    (s32&)sInkOnScreenNrvWait = (s32)data_003C2318;
    new ((void*)&sInkOnScreenNrvHidden) al::NerveAction();
    (s32&)sInkOnScreenNrvHidden = (s32)data_003C232C;
    new ((void*)&sInkOnScreenNrvBlow) al::NerveAction();
    (s32&)sInkOnScreenNrvBlow = (s32)data_003C2340;
    new ((void*)&sInkOnScreenNrvEnd) al::NerveAction();
    (s32&)sInkOnScreenNrvEnd = (s32)data_003C2354;
}

void initItemGatheringStatics()
{
    (s32&)sItemGatheringNrvWait = (s32)data_003C1158;
    (s32&)sItemGatheringNrvComplete = (s32)data_003C1168;
    (s32&)sItemGatheringNrvFail = (s32)data_003C1178;
}
