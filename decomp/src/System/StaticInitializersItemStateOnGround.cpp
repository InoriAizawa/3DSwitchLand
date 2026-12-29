#include "System/StaticInitializersItemStateOnGround.hpp"

#include "Boss/KoopaStateDash.hpp"
#include "Boss/KoopaStateFall.hpp"
#include "Boss/KoopaStateFire.hpp"
#include "Boss/KoopaStateJumpParts.hpp"
#include "Boss/KoopaStateTurnJump.hpp"
#include "Demo/StartEventBattleShip.hpp"
#include "Input/HidDevices.hpp"
#include "Item/CoinRedStarter.hpp"
#include "Item/CoinRedStarterGetCoin.hpp"
#include "Item/ItemStateFallLeaf.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Layout/CourseSelectBGParts.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/FileSelectMenuParts.hpp"
#include "Layout/PhotoAlbumMenuParts.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Layout/WindowIntervalParts.hpp"
#include "Layout/WindowMessageParts.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Fog/FogParam.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BlockStateNoteNrvDepress.hpp"
#include "Library/Nerve/CourseSelectBGNrvEmpty.hpp"
#include "Library/Nerve/KinopioHousePresentMessageNrvMessage.hpp"
#include "Library/Nerve/LiftGeyserStepNrvFall.hpp"
#include "Library/Nerve/LiftGeyserStepNrvSign.hpp"
#include "Library/Nerve/LiftGeyserStepNrvSwitchOn.hpp"
#include "Library/Nerve/LiftGeyserStepNrvUp.hpp"
#include "Library/Nerve/LiftGeyserStepNrvWait.hpp"
#include "Library/Nerve/NerveAction.hpp"
#include "Library/Nerve/PhotoAlbumMenuNrvSelect.hpp"
#include "Library/Nerve/PlayerFireBallNrvDead.hpp"
#include "Library/Nerve/PlayerFireBallNrvDeadDeathCode.hpp"
#include "Library/Nerve/PlayerFireBallNrvDeadNoEffect.hpp"
#include "Library/Nerve/RotateMapPartsNrvRotate.hpp"
#include "Library/Nerve/SeesawMapPartsNrvWait.hpp"
#include "Library/Nerve/SlideMapPartsNrvDelay.hpp"
#include "Library/Nerve/SlideMapPartsNrvMove.hpp"
#include "Library/Nerve/SlideMapPartsNrvWait.hpp"
#include "Library/Nerve/StaffRollNameNrvUnused.hpp"
#include "Library/Nerve/TitleSceneNrvFileSelect.hpp"
#include "Library/Nerve/WheelMapPartsNrvWait.hpp"
#include "Library/Nerve/al__LayoutAppearWaitNrvHide.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SoundPlayer.hpp"
#include "Library/Nw/WaveSound.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "MapObj/BlockBrickItem.hpp"
#include "MapObj/BlockNote.hpp"
#include "MapObj/BlockNoteSuper.hpp"
#include "MapObj/BlockStateItem.hpp"
#include "MapObj/BlockStateItemReceiveMsg.hpp"
#include "MapObj/DokanWorldWarp.hpp"
#include "MapObj/GeneratorEnemy.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/JumpFlipBoard.hpp"
#include "MapObj/KoopaDoorLast.hpp"
#include "MapObj/NeedleBarCore.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/SnowCover.hpp"
#include "MapObj/SwingMapParts.hpp"
#include "MapObj/TrampleSwitch.hpp"
#include "MapObj/TrickHintPanel.hpp"
#include "MapObj/WarpAreaPoint.hpp"
#include "Npc/PeachForTitle.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerBindEndParam.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Raw.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "Sound/LuigiSoundReplacer.hpp"
#include "Sound/PlayerSoundReplacer.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern u8 data_003A8D84[];
extern u8 data_003A8D98[];
extern u8 data_003A8DAC[];
extern u8 data_003A8DC0[];
extern u8 data_003AE15C[];
extern u8 data_003AE16C[];
extern u8 data_003AE17C[];
extern u8 data_003B267C[];
extern u8 data_003B268C[];
extern u8 data_003B269C[];
extern u8 data_003B26AC[];
extern u8 data_003B27EC[];
extern u8 data_003B27FC[];
extern u8 data_003B280C[];
extern u8 data_003B281C[];
extern u8 data_003B282C[];
extern u8 data_003B283C[];
extern u8 data_003B6A70[];
extern u8 data_003B6A80[];
extern u8 data_003B6A90[];
extern u8 data_003B6AA0[];
extern u8 data_003B6CB4[];
extern u8 data_003B6CC4[];
extern u8 data_003B6CD4[];
extern u8 data_003B6CE4[];
extern u8 data_003B7CB0[];
extern u8 data_003B7CC0[];
extern u8 data_003B7CD0[];
extern u8 data_003B7CE0[];
extern u8 data_003B7F28[];
extern u8 data_003B7F38[];
extern u8 data_003B7F48[];
extern u8 data_003B7F58[];
extern u8 data_003B7F68[];
extern u8 data_003B7F78[];
extern u8 data_003B7F88[];
extern u8 data_003B7F98[];
extern u8 data_003B7FA8[];
extern u8 data_003B7FB8[];
extern u8 data_003B7FC8[];
extern u8 data_003B7FD8[];
extern u8 data_003B7FE8[];
extern u8 data_003B7FF8[];
extern u8 data_003B8008[];
extern u8 data_003B8018[];
extern u8 data_003B8028[];
extern u8 data_003B8038[];
extern u8 data_003B8048[];
extern u8 data_003B8058[];
extern u8 data_003B8068[];
extern u8 data_003B8078[];
extern u8 data_003B82A0[];
extern u8 data_003B82B0[];
extern u8 data_003B82C0[];
extern u8 data_003B82D0[];
extern u8 data_003B82E0[];
extern u8 data_003B858C[];
extern u8 data_003B859C[];
extern u8 data_003B85AC[];
extern u8 data_003B85BC[];
extern u8 data_003B8B60[];
extern u8 data_003B9080[];
extern u8 data_003B9090[];
extern u8 data_003B90A0[];
extern u8 data_003B90B0[];
extern u8 data_003B92AC[];
extern u8 data_003B92BC[];
extern u8 data_003B92CC[];
extern u8 data_003B92DC[];
extern u8 data_003B92F8[];
extern u8 data_003B9308[];
extern u8 data_003BD044[];
extern u8 data_003BD0B0[];
extern u8 data_003BD0C0[];
extern u8 data_003BD0D0[];
extern u8 data_003BD0E0[];
extern u8 data_003BD6B4[];
extern u8 data_003BD6C4[];
extern u8 data_003BD6D4[];
extern u8 data_003BD6E4[];
extern u8 data_003BD6F4[];
extern u8 data_003BDD2C[];
extern u8 data_003BDD3C[];
extern u8 data_003BDD4C[];
extern u8 data_003BDD5C[];
extern u8 data_003BE174[];
extern u8 data_003BE184[];
extern u8 data_003BE7D4[];
extern u8 data_003BE7E8[];
extern u8 data_003BE7FC[];
extern u8 data_003BE810[];
extern u8 data_003BE824[];
extern u8 data_003BE838[];
extern u8 data_003BE898[];
extern u8 data_003BE8A8[];
extern u8 data_003BEFEC[];
extern u8 data_003BEFFC[];
extern u8 data_003BF00C[];
extern u8 data_003BF01C[];
extern u8 data_003BF02C[];
extern u8 data_003BF274[];
extern u8 data_003BF288[];
extern u8 data_003BF2B4[];
extern u8 data_003BF2E0[];
extern u8 data_003BF2F4[];
extern u8 data_003BF308[];
extern u8 data_003BF31C[];
extern u8 data_003BF48C[];
extern u8 data_003BF49C[];
extern u8 data_003BF7DC[];
extern u8 data_003BF7EC[];
extern u8 data_003BF7FC[];
extern u8 data_003BF908[];
extern u8 data_003BF918[];
extern u8 data_003BF928[];
extern u8 data_003BF938[];
extern u8 data_003BFA34[];
extern u8 data_003BFA44[];
extern u8 data_003BFA54[];
extern u8 data_003BFA64[];
extern u8 data_003BFA74[];
extern u8 data_003BFA84[];
extern u8 data_003BFD84[];
extern u8 data_003BFD94[];
extern u8 data_003BFDA8[];
extern u8 data_003C0068[];
extern u8 data_003C0078[];
extern u8 data_003C0088[];
extern u8 data_003C0098[];
extern u8 data_003C00A8[];
extern u8 data_003C0F34[];
extern u8 data_003C0F44[];
extern u8 data_003C0F54[];
extern u8 data_003C0F64[];
extern u8 data_003C0F74[];
extern u8 data_003C0FF4[];
extern u8 data_003C1004[];
extern u8 data_003C1014[];
extern u8 data_003C1024[];
extern u8 data_003C11E8[];
extern u8 data_003C11F8[];
extern u8 data_003C1208[];
extern u8 data_003C1228[];
extern u8 data_003C1238[];
extern u8 data_003C1248[];
extern u8 data_003C16CC[];
extern u8 data_003C16DC[];
extern u8 data_003C16EC[];
extern u8 data_003C173C[];
extern u8 data_003C1C90[];
extern u8 data_003C1CA0[];
extern u8 data_003C1DD4[];
extern u8 data_003C1DE4[];
extern u8 data_003C1DF4[];
extern u8 data_003C1E10[];
extern u8 data_003C2444[];
extern u8 data_003C2640[];
extern u8 data_003C2650[];
extern u8 data_003D786C[];
extern u8 data_003D78F8[];
extern u8 data_003D7920[];
extern PlayerFireBallNrvDead sPlayerFireBallNrvDead;
extern PlayerFireBallNrvDeadDeathCode sPlayerFireBallNrvDeadDeathCode;
extern PlayerFireBallNrvDeadNoEffect sPlayerFireBallNrvDeadNoEffect;
extern CourseSelectBGNrvEmpty sCourseSelectBGNrvEmpty;
extern al::LayoutAppearWaitNrvHide sLayoutAppearWaitNrvHide;
extern nw::ut::internal::RuntimeTypeInfo sTypeInfo_003F1ABC;
extern LiftGeyserStepNrvSwitchOn sLiftGeyserStepNrvSwitchOn;
extern LiftGeyserStepNrvWait sLiftGeyserStepNrvWait;
extern LiftGeyserStepNrvSign sLiftGeyserStepNrvSign;
extern LiftGeyserStepNrvUp sLiftGeyserStepNrvUp;
extern LiftGeyserStepNrvFall sLiftGeyserStepNrvFall;
extern RotateMapPartsNrvRotate sRotateMapPartsNrvRotate;
extern SeesawMapPartsNrvWait sSeesawMapPartsNrvWait;
extern SlideMapPartsNrvDelay sSlideMapPartsNrvDelay;
extern SlideMapPartsNrvWait sSlideMapPartsNrvWait;
extern SlideMapPartsNrvMove sSlideMapPartsNrvMove;
extern WheelMapPartsNrvWait sWheelMapPartsNrvWait;
extern StaffRollNameNrvUnused sStaffRollNameNrvUnused;
extern f32 data_003F326C;
extern f32 data_003F3270;
extern s32 data_00424F44;
extern s32 data_00424F48;
extern s32 data_00424F4C;
extern s32 data_00424F50;
extern s32 data_00424F54;
extern s32 data_00424F58;
extern s32 data_00424F5C;
extern s32 data_00424F98;
extern s32 data_00424F9C;
extern s32 data_00424FA0;
extern s32 data_00424FA4;
extern s32 data_00424FA8;
extern u8 data_00424FAC;
extern s32 data_00424FB0;
extern u8 data_00424FB4;
extern const char* data_0042FC44;
extern u8 data_0042FC48;
extern s32 data_0042FC4C;
extern u8 data_0042FC50;
extern u8 data_0042FC51;
extern u8 data_0042FC52;
extern f32 data_0042FC54;
extern PlayerBindEndParam sWarpAreaPointBindEndParam;
extern f32 data_0042FFD4;
extern f32 data_0042FFD8;
extern f32 data_0042FFDC;
extern f32 data_0042FFE0;
extern f32 data_0042FFE4;
extern f32 data_0042FFE8;
extern f32 data_0042FFFC;
extern f32 data_00430000;
extern f32 data_00430008;
extern f32 data_0043000C;

void initItemStateOnGroundStatics()
{
    (s32&)sItemStateOnGroundNrvLand = (s32)data_003B92AC;
    (s32&)sItemStateOnGroundNrvWait = (s32)data_003B92BC;
    (s32&)sItemStateOnGroundNrvLandOnParts = (s32)data_003B92CC;
    (s32&)sItemStateOnGroundNrvWaitOnParts = (s32)data_003B92DC;
}

void initItemStateFallLeafStatics()
{
    (s32&)sItemStateFallLeafNrvFall = (s32)data_003B92F8;
    (s32&)sItemStateFallLeafNrvLand = (s32)data_003B9308;
}

void initJumpFlipBoardStatics()
{
    (s32&)sJumpFlipBoardNrvWait = (s32)data_003BE174;
    (s32&)sJumpFlipBoardNrvFlip = (s32)data_003BE184;
}

void initKoopaDoorLastStatics()
{
    (s32&)sKoopaDoorLastNrvWait = (s32)data_003B6A70;
    (s32&)sKoopaDoorLastNrvOpen = (s32)data_003B6A80;
    (s32&)sKoopaDoorLastNrvEnter = (s32)data_003B6A90;
    (s32&)sKoopaDoorLastNrvEnd = (s32)data_003B6AA0;
}

// Named by what uses its vectors: Koopa::shootBeam, Koopa::hitCollisionPartsAround and rp::createKoopaParts.
void initKoopaPartsStatics()
{
    sKoopaBeamOffset.x = 0.0f;
    sKoopaBeamOffset.y = 30.0f;
    sKoopaBeamOffset.z = 0.0f;
    data_0042FFD4 = 0.0f;
    data_0042FFD8 = 150.0f;
    data_0042FFDC = 100.0f;
    data_0042FFE0 = 0.0f;
    data_0042FFE4 = 260.0f;
    data_0042FFE8 = 100.0f;
    sKoopaHitCheckOffset.x = 0.0f;
    sKoopaHitCheckOffset.y = 200.0f;
    sKoopaHitCheckOffset.z = 200.0f;
    data_0042FFF8 = 0.0f;
    data_0042FFFC = -90.0f;
    data_00430000 = 150.0f;
    data_00430004 = 0.0f;
    data_00430008 = -120.0f;
    data_0043000C = 150.0f;
}

void initNeedleBarCoreStatics()
{
    (s32&)sNeedleBarCoreNrvRotate = (s32)data_003BE898;
    (s32&)sNeedleBarCoreNrvBreak = (s32)data_003BE8A8;
}

void initPeachForTitleStatics()
{
    (s32&)sPeachForTitleNrvWaitA = (s32)data_003C0068;
    (s32&)sPeachForTitleNrvWaitB = (s32)data_003C0078;
    (s32&)sPeachForTitleNrvTurn = (s32)data_003C0088;
    (s32&)sPeachForTitleNrvTrampled = (s32)data_003C0098;
    (s32&)sPeachForTitleNrvReaction = (s32)data_003C00A8;
}

void initRailDotDrawerStatics()
{
    (s32&)sRailDotDrawerNrvWait = (s32)data_003BF02C;
}

void initSlideMapPartsStatics()
{
    new ((void*)&sSlideMapPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sSlideMapPartsNrvStandBy) al::NerveAction();
    (s32&)sSlideMapPartsNrvStandBy = (s32)data_003BF2E0;
    new ((void*)&sSlideMapPartsNrvDelay) al::NerveAction();
    (s32&)sSlideMapPartsNrvDelay = (s32)data_003BF2F4;
    new ((void*)&sSlideMapPartsNrvWait) al::NerveAction();
    (s32&)sSlideMapPartsNrvWait = (s32)data_003BF308;
    new ((void*)&sSlideMapPartsNrvMove) al::NerveAction();
    (s32&)sSlideMapPartsNrvMove = (s32)data_003BF31C;
}

void initStaffRollNameStatics()
{
    (s32&)sStaffRollNameNrvAppear = (s32)data_003C16CC;
    (s32&)sStaffRollNameNrvWait = (s32)data_003C16DC;
    (s32&)sStaffRollNameNrvUnused = (s32)data_003C16EC;
    data_003F326C = 0.0f;
    data_003F3270 = 0.0f;
}

void initStreetPassObjStatics()
{
    sStreetPassCoinPositions[0].x = 0.0f;
    sStreetPassCoinPositions[0].y = 200.0f;
    sStreetPassCoinPositions[0].z = -200.0f;
    sStreetPassCoinPositions[1].x = 0.0f;
    sStreetPassCoinPositions[1].y = 200.0f;
    sStreetPassCoinPositions[1].z = 200.0f;
    sStreetPassCoinPositions[2].x = 200.0f;
    sStreetPassCoinPositions[2].y = 200.0f;
    sStreetPassCoinPositions[2].z = 0.0f;
    sStreetPassCoinPositions[3].x = -200.0f;
    sStreetPassCoinPositions[3].y = 200.0f;
    sStreetPassCoinPositions[3].z = 0.0f;
}

void initSwingMapPartsStatics()
{
    (s32&)sSwingMapPartsNrvWaitSwitch = (s32)data_003BF48C;
    (s32&)sSwingMapPartsNrvSwing = (s32)data_003BF49C;
}

void initTrampleSwitchStatics()
{
    (s32&)sTrampleSwitchNrvOffWait = (s32)data_003BF7DC;
    (s32&)sTrampleSwitchNrvReaction = (s32)data_003BF7EC;
    (s32&)sTrampleSwitchNrvOnWait = (s32)data_003BF7FC;
}

void initWarpAreaPointStatics()
{
    (s32&)sWarpAreaPointNrvWait = (s32)data_003BFA34;
    (s32&)sWarpAreaPointNrvCloseWipe = (s32)data_003BFA44;
    (s32&)sWarpAreaPointNrvBindWait = (s32)data_003BFA54;
    (s32&)sWarpAreaPointNrvFallStart = (s32)data_003BFA64;
    (s32&)sWarpAreaPointNrvFall = (s32)data_003BFA74;
    (s32&)sWarpAreaPointNrvLand = (s32)data_003BFA84;
    sWarpAreaPointBindEndParam.mAnimName = "Fall";
    sWarpAreaPointBindEndParam.mFallAnimName = NULL;
    sWarpAreaPointBindEndParam.mSwimAnimName = NULL;
    sWarpAreaPointBindEndParam.mIsUseInput = false;
    sWarpAreaPointBindEndParam.mIgnoreInputFrame = 0;
    sWarpAreaPointBindEndParam.mIsValidSideMove = true;
    sWarpAreaPointBindEndParam.mIsValidTurn = true;
    sWarpAreaPointBindEndParam.mIsValidBackMove = true;
    sWarpAreaPointBindEndParam.mGravityAccel = -1.0f;
}

void initWaterFlowCubeStatics()
{
    (s32&)sWaterFlowCubeNrvWait = (s32)data_003BFD84;
}

void initWheelMapPartsStatics()
{
    new ((void*)&sWheelMapPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sWheelMapPartsNrvWait) al::NerveAction();
    (s32&)sWheelMapPartsNrvWait = (s32)data_003BFD94;
}

void initWindowConfirmStatics()
{
    (s32&)sWindowConfirmNrvAppear = (s32)data_003B267C;
    (s32&)sWindowConfirmNrvWait = (s32)data_003B268C;
    (s32&)sWindowConfirmNrvCancel = (s32)data_003B269C;
    (s32&)sWindowConfirmNrvDecide = (s32)data_003B26AC;
}

void initWindowMessageStatics()
{
    (s32&)sWindowMessageNrvStartPuppet = (s32)data_003B27EC;
    (s32&)sWindowMessageNrvAppear = (s32)data_003B27FC;
    (s32&)sWindowMessageNrvWait = (s32)data_003B280C;
    (s32&)sWindowMessageNrvEnd = (s32)data_003B281C;
    (s32&)sWindowMessageNrvPageOut = (s32)data_003B282C;
    (s32&)sWindowMessageNrvPageIn = (s32)data_003B283C;
}

void initFogDirectorStatics()
{
    sDefaultFogParam.mColor.r = 1.0f;
    sDefaultFogParam.mColor.g = 1.0f;
    sDefaultFogParam.mColor.b = 1.0f;
    sDefaultFogParam.mColor.a = 1.0f;
    sDefaultFogParam.mColor.clamp();
    sDefaultFogParam.mDensity = 0.0f;
    sDefaultFogParam.mMinDepth = 30000.0f;
    sDefaultFogParam.mMaxDepth = 0.0f;
    sDefaultFogParam.mInterpoleFrame = 0;
}

void initLayoutAppearWaitStatics()
{
    (s32&)sLayoutAppearWaitNrvAppear = (s32)data_003B858C;
    (s32&)sLayoutAppearWaitNrvWait = (s32)data_003B859C;
    (s32&)sLayoutAppearWaitNrvEnd = (s32)data_003B85AC;
    (s32&)sLayoutAppearWaitNrvHide = (s32)data_003B85BC;
}

void initCameraSessionStatics()
{
    sCameraSession = 0;
}

void initSceneNodeTypeInfo()
{
    sSceneNodeTypeInfo.mParent = &sSceneObjectTypeInfo;
}

void initHidSessionStatics()
{
    sHidSession = 0;
}

void initTypeInfo_003862E0()
{
    sTypeInfo_003F1ABC.mParent = &sTypeInfo_003F1AC0;
}

void initMicSessionStatics()
{
    sMicSession = 0;
}

void initNdmSessionStatics()
{
    sNdmSession = 0;
}

void initWaveSoundTypeInfo()
{
    sWaveSoundTypeInfo.mParent = &sBasicSoundTypeInfo;
}

void initBlockBrickItemStatics()
{
    (s32&)sBlockBrickItemNrvBlockItem = (s32)data_003BD044;
}

void initBlockStateItemStatics()
{
    (s32&)sBlockStateItemNrvWait = (s32)data_003C0F34;
    (s32&)sBlockStateItemNrvEnd = (s32)data_003C0F44;
    (s32&)sBlockStateItemNrvCoin10 = (s32)data_003C0F54;
    (s32&)sBlockStateItemNrvCoinRandom10 = (s32)data_003C0F64;
    (s32&)sBlockStateItemNrvKill = (s32)data_003C0F74;
}

void initBlockNoteSuperStatics()
{
    (s32&)sBlockNoteSuperNrvNote = (s32)data_003BD0B0;
    (s32&)sBlockNoteSuperNrvBindWait = (s32)data_003BD0C0;
    (s32&)sBlockNoteSuperNrvJump = (s32)data_003BD0D0;
    (s32&)sBlockNoteSuperNrvLand = (s32)data_003BD0E0;
    sBlockNoteSuperBindEndParam.mAnimName = "Fall";
    sBlockNoteSuperBindEndParam.mFallAnimName = NULL;
    data_0042FC44 = "SwimTrampoline";
    data_0042FC48 = 0;
    data_0042FC4C = 0;
    data_0042FC50 = 1;
    data_0042FC51 = 1;
    data_0042FC52 = 1;
    data_0042FC54 = -1.0f;
}

void initBlockStateNoteStatics()
{
    (s32&)sBlockStateNoteNrvWait = (s32)data_003C0FF4;
    (s32&)sBlockStateNoteNrvDepress = (s32)data_003C1004;
    (s32&)sBlockStateNoteNrvJump = (s32)data_003C1014;
    (s32&)sBlockStateNoteNrvReaction = (s32)data_003C1024;
}

void initCoinRedStarterStatics()
{
    (s32&)sCoinRedStarterNrvWait = (s32)data_003BD6B4;
    (s32&)sCoinRedStarterNrvGet = (s32)data_003BD6C4;
    (s32&)sCoinRedStarterNrvTimer = (s32)data_003BD6D4;
    (s32&)sCoinRedStarterNrvSuccess = (s32)data_003BD6E4;
    (s32&)sCoinRedStarterNrvFail = (s32)data_003BD6F4;
}

void initCourseSelectBGStatics()
{
    (s32&)sCourseSelectBGNrvAppear = (s32)data_003B7CB0;
    (s32&)sCourseSelectBGNrvWait = (s32)data_003B7CC0;
    (s32&)sCourseSelectBGNrvBestTime = (s32)data_003B7CD0;
    (s32&)sCourseSelectBGNrvEmpty = (s32)data_003B7CE0;
}

void initDemoActorStatics()
{
    (s32&)sDemoActorNrvWait = (s32)data_003B8B60;
}

void initDokanWorldWarpStatics()
{
    (s32&)sDokanWorldWarpNrvWait = (s32)data_003B6CB4;
    (s32&)sDokanWorldWarpNrvMoveToCenter = (s32)data_003B6CC4;
    (s32&)sDokanWorldWarpNrvEnter = (s32)data_003B6CD4;
    (s32&)sDokanWorldWarpNrvEnd = (s32)data_003B6CE4;
}

void initFileSelectMenuStatics()
{
    (s32&)sFileSelectMenuNrvAppear = (s32)data_003B7F28;
    (s32&)sFileSelectMenuNrvSelectFile = (s32)data_003B7F38;
    (s32&)sFileSelectMenuNrvSelectCopyDst = (s32)data_003B7F48;
    (s32&)sFileSelectMenuNrvDecideFile = (s32)data_003B7F58;
    (s32&)sFileSelectMenuNrvDecideCreatedFile = (s32)data_003B7F68;
    (s32&)sFileSelectMenuNrvBack = (s32)data_003B7F78;
    (s32&)sFileSelectMenuNrvEnd = (s32)data_003B7F88;
    (s32&)sFileSelectMenuNrvCancelCopy = (s32)data_003B7F98;
    (s32&)sFileSelectMenuNrvOpenFileInfo = (s32)data_003B7FA8;
    (s32&)sFileSelectMenuNrvFileInfo = (s32)data_003B7FB8;
    (s32&)sFileSelectMenuNrvDecideNewFile = (s32)data_003B7FC8;
    (s32&)sFileSelectMenuNrvSelectMii = (s32)data_003B7FD8;
    (s32&)sFileSelectMenuNrvSelectMiiNewFile = (s32)data_003B7FE8;
    (s32&)sFileSelectMenuNrvConfirm = (s32)data_003B7FF8;
    (s32&)sFileSelectMenuNrvMessageWindow = (s32)data_003B8008;
    (s32&)sFileSelectMenuNrvCloseHead = (s32)data_003B8018;
    (s32&)sFileSelectMenuNrvDeleteFile = (s32)data_003B8028;
    (s32&)sFileSelectMenuNrvRenewFile = (s32)data_003B8038;
    (s32&)sFileSelectMenuNrvSaveNewFile = (s32)data_003B8048;
    (s32&)sFileSelectMenuNrvSaveMii = (s32)data_003B8058;
    (s32&)sFileSelectMenuNrvDelay = (s32)data_003B8068;
    (s32&)sFileSelectMenuNrvWaitDecidedButton = (s32)data_003B8078;
}

void initGeneratorEnemyStatics()
{
    (s32&)sGeneratorEnemyNrvWait = (s32)data_003BDD2C;
    (s32&)sGeneratorEnemyNrvReleaseSign = (s32)data_003BDD3C;
    (s32&)sGeneratorEnemyNrvRelease = (s32)data_003BDD4C;
    (s32&)sGeneratorEnemyNrvBreak = (s32)data_003BDD5C;
}

void initKoopaStateDashStatics()
{
    (s32&)sKoopaStateDashNrvDash = (s32)data_003C2444;
}

void initKoopaStateFallStatics()
{
    (s32&)sKoopaStateFallNrvFall = (s32)data_003C2640;
    (s32&)sKoopaStateFallNrvLand = (s32)data_003C2650;
}

void initKoopaStateFireStatics()
{
    (s32&)sKoopaStateFireNrvStart = (s32)data_003C1C90;
    (s32&)sKoopaStateFireNrvFire = (s32)data_003C1CA0;
}

void initKoopaStateJumpStatics()
{
    (s32&)sKoopaStateJumpNrvStart = (s32)data_003C1DD4;
    (s32&)sKoopaStateJumpNrvJump = (s32)data_003C1DE4;
    (s32&)sKoopaStateJumpNrvLand = (s32)data_003C1DF4;
}

void initKoopaStateTurnJumpStatics()
{
    (s32&)sKoopaStateTurnJumpNrvTurn = (s32)data_003C1E10;
}

void initLiftGeyserStepStatics()
{
    new ((void*)&sLiftGeyserStepNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sLiftGeyserStepNrvStandBy) al::NerveAction();
    (s32&)sLiftGeyserStepNrvStandBy = (s32)data_003BE7D4;
    new ((void*)&sLiftGeyserStepNrvSwitchOn) al::NerveAction();
    (s32&)sLiftGeyserStepNrvSwitchOn = (s32)data_003BE7E8;
    new ((void*)&sLiftGeyserStepNrvWait) al::NerveAction();
    (s32&)sLiftGeyserStepNrvWait = (s32)data_003BE7FC;
    new ((void*)&sLiftGeyserStepNrvSign) al::NerveAction();
    (s32&)sLiftGeyserStepNrvSign = (s32)data_003BE810;
    new ((void*)&sLiftGeyserStepNrvUp) al::NerveAction();
    (s32&)sLiftGeyserStepNrvUp = (s32)data_003BE824;
    new ((void*)&sLiftGeyserStepNrvFall) al::NerveAction();
    (s32&)sLiftGeyserStepNrvFall = (s32)data_003BE838;
}

void initPhotoAlbumMenuStatics()
{
    (s32&)sPhotoAlbumMenuNrvAppear = (s32)data_003B82A0;
    (s32&)sPhotoAlbumMenuNrvSelect = (s32)data_003B82B0;
    (s32&)sPhotoAlbumMenuNrvBack = (s32)data_003B82C0;
    (s32&)sPhotoAlbumMenuNrvBackEnd = (s32)data_003B82D0;
    (s32&)sPhotoAlbumMenuNrvSave = (s32)data_003B82E0;
}

void initPlayerFireBallStatics()
{
    new ((void*)&sPlayerFireBallNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sPlayerFireBallNrvMove) al::NerveAction();
    (s32&)sPlayerFireBallNrvMove = (s32)data_003A8D84;
    new ((void*)&sPlayerFireBallNrvDead) al::NerveAction();
    (s32&)sPlayerFireBallNrvDead = (s32)data_003A8D98;
    new ((void*)&sPlayerFireBallNrvDeadDeathCode) al::NerveAction();
    (s32&)sPlayerFireBallNrvDeadDeathCode = (s32)data_003A8DAC;
    new ((void*)&sPlayerFireBallNrvDeadNoEffect) al::NerveAction();
    (s32&)sPlayerFireBallNrvDeadNoEffect = (s32)data_003A8DC0;
    sFireBallBoundUpDir.x = 0.0f;
    sFireBallBoundUpDir.y = 1.0f;
    sFireBallBoundUpDir.z = 0.0f;
}

void initPlayerModelStatics()
{
    new ((void*)&sPlayerModelSoundReplacer) PlayerSoundReplacer();
    new ((void*)&sPlayerModelSoundReplacerLuigi) LuigiSoundReplacer();
    __aeabi_atexit();
}

void initPropellerBlockStatics()
{
    (s32&)sPropellerBlockNrvAppear = (s32)data_003BEFEC;
    (s32&)sPropellerBlockNrvWait = (s32)data_003BEFFC;
    (s32&)sPropellerBlockNrvAttach = (s32)data_003BF00C;
    (s32&)sPropellerBlockNrvBlow = (s32)data_003BF01C;
    sPropellerBlockShadowRateOnGround.x = 1.7f;
    sPropellerBlockShadowRateOnGround.y = 0.15f;
    sPropellerBlockShadowRateOnGround.z = 1.7f;
    sPropellerBlockShadowRateInAir.x = 1.0f;
    sPropellerBlockShadowRateInAir.y = 4.0f;
    sPropellerBlockShadowRateInAir.z = 1.0f;
}

void initRotateMapPartsStatics()
{
    new ((void*)&sRotateMapPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sRotateMapPartsNrvStandBy) al::NerveAction();
    (s32&)sRotateMapPartsNrvStandBy = (s32)data_003BF274;
    new ((void*)&sRotateMapPartsNrvRotate) al::NerveAction();
    (s32&)sRotateMapPartsNrvRotate = (s32)data_003BF288;
}

void initSeesawMapPartsStatics()
{
    new ((void*)&sSeesawMapPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sSeesawMapPartsNrvWait) al::NerveAction();
    (s32&)sSeesawMapPartsNrvWait = (s32)data_003BF2B4;
}

void initSnowCoverStatics()
{
    (s32&)sSnowCoverNrvWait = (s32)data_003C11E8;
    (s32&)sSnowCoverNrvThaw = (s32)data_003C11F8;
    (s32&)sSnowCoverNrvBreak = (s32)data_003C1208;
}

void initSnowCoverGrassStatics()
{
    (s32&)sSnowCoverGrassNrvWait = (s32)data_003C1228;
    (s32&)sSnowCoverGrassNrvThaw = (s32)data_003C1238;
    (s32&)sSnowCoverGrassNrvBreak = (s32)data_003C1248;
}

void initStartEventBattleShipStatics()
{
    (s32&)sStartEventBattleShipNrvStandBy = (s32)data_003B9080;
    (s32&)sStartEventBattleShipNrvDemo = (s32)data_003B9090;
    (s32&)sStartEventBattleShipNrvWipeClose = (s32)data_003B90A0;
    (s32&)sStartEventBattleShipNrvEnd = (s32)data_003B90B0;
}

void initTelescopeArrowStatics()
{
    (s32&)sTelescopeArrowNrvWait = (s32)data_003C173C;
}

// A copy of the priorities of the threads that load and save (see initializeStaticThreadPriorities); the fifth is the second loading thread's.
void initTitleSecondLoaderStatics()
{
    s32 mainPriority = sMainThreadPriority;
    sTitleSecondLoaderThreadPriorities[0] = mainPriority;
    sTitleSecondLoaderThreadPriorities[2] = mainPriority + 1;
    sTitleSecondLoaderThreadPriorities[1] = mainPriority - 1;
    sTitleSecondLoaderThreadPriorities[3] = mainPriority + 1;
    sTitleSecondLoaderThreadPriorities[4] = mainPriority + 2;
    sTitleSecondLoaderThreadPriorities[5] = mainPriority + 2;
    sTitleSecondLoaderThreadPriorities[6] = mainPriority + 3;
}

void initTrickHintPanelStatics()
{
    (s32&)sTrickHintPanelNrvWait = (s32)data_003BF908;
    (s32&)sTrickHintPanelNrvOn = (s32)data_003BF918;
    (s32&)sTrickHintPanelNrvnrv3 = (s32)data_003BF928;
    (s32&)sTrickHintPanelNrvOff = (s32)data_003BF938;
}

void initWindowIntervalStatics()
{
    (s32&)sWindowIntervalNrvAppear = (s32)data_003AE15C;
    (s32&)sWindowIntervalNrvWait = (s32)data_003AE16C;
    (s32&)sWindowIntervalNrvEnd = (s32)data_003AE17C;
}

void initWobbleMapPartsStatics()
{
    (s32&)sWobbleMapPartsNrvWait = (s32)data_003BFDA8;
}

void initSeUpdaterStatics()
{
    (s32&)sSeUpdaterOneShot = (s32)data_003D786C;
    (s32&)sSeUpdaterHold = (s32)data_003D7920;
    (s32&)sSeUpdaterHoldNoPause = (s32)data_003D78F8;
    __aeabi_atexit();
}

void initSleepHandlerStatics()
{
    s32 isFailed;
    sSleepHandlerLock.mLock = 0;
    do {
        s32 oldValue = ldrex((s32)&sSleepHandlerLock);
        isFailed = strex(1, (s32)&sSleepHandlerLock);
    } while (isFailed != 0);
    sSleepHandlerLock.mOwner = 0;
    data_003F9428 = NULL;
    __aeabi_atexit();
}

void initUnusedHeapStatics()
{
    data_00424F48 = 0;
    data_00424F4C = 0;
    data_00424F50 = 0;
    data_00424F54 = 0;
    data_00424F58 = 0;
    data_00424F5C = 0;
    data_00424F44 = (s32)data_003D7EE0;
    data_00424F98 = 0;
    data_00424F9C = 0;
    data_00424FA0 = 0;
    data_00424FA4 = 0;
    data_00424FA8 = 0;
    data_00424FAC = 0;
    data_00424FB0 = 0;
    data_00424FB4 = 0;
    __aeabi_atexit();
}
