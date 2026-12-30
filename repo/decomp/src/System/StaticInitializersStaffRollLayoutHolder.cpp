#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Boss/BunbunStateKouraAttackParts.hpp"
#include "Boss/KoopaStateFirePlayerParts.hpp"
#include "Boss/KoopaStateJumpHorizontal.hpp"
#include "Boss/KoopaStateJumpVertical.hpp"
#include "Boss/KoopaStateReappear.hpp"
#include "Demo/DemoWorldInterval.hpp"
#include "Demo/StartEventLuigiPrison.hpp"
#include "Enemy/BlockDragonQuestionBlock.hpp"
#include "Enemy/BoomerangBrosBoomerang.hpp"
#include "Enemy/BoomerangBrosStateAttack.hpp"
#include "Enemy/FugumannenFromGenerator.hpp"
#include "Enemy/WalkerStateFind.hpp"
#include "Item/ItemStateScale.hpp"
#include "Layout/CourseSelectWorldButtonParts.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Eft/EmitterCompactCalc.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/Nerve/CourseSelectSceneNrvChangePlayer.hpp"
#include "Library/Nerve/CourseSelectSceneNrvStart.hpp"
#include "Library/Nerve/CourseSelectWorldButtonNrvEnd.hpp"
#include "Library/Nerve/DemoEndRollNrvFin.hpp"
#include "Library/Nerve/ItemStateScaleNrvAppear.hpp"
#include "Library/Nerve/ItemStateScaleNrvSpring.hpp"
#include "Library/Nerve/KoopaStateReappearNrvTailAttack.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvOpenBackground.hpp"
#include "Library/Nn/NngxTextureCube.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SoundStartable.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sound/StageSeFxSend.hpp"
#include "MapObj/BlockStateCoinRandom10.hpp"
#include "MapObj/CoinPopUpGatheringObserver.hpp"
#include "MapObj/PunpunStageDamageLineParts.hpp"
#include "MapObj/RollingReflectMapParts.hpp"
#include "MapObj/UpperBlock.hpp"
#include "Raw.hpp"
#include "Save/SaveDataAccessSequenceSave.hpp"
#include "Scene/CourseSelectStateExitChangeWorld.hpp"
#include "Scene/CourseSelectStateExitEnter.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Scene/KinopioHousePresentMessage.hpp"
#include "Scene/SceneUtil.hpp"
#include "Scene/TitleSceneStateStreetPassParts.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "Sequence/ProductStateKinopioGameOverParts.hpp"
#include "Sequence/ProductStateKinopioHouseNrvUnused.hpp"
#include "Sequence/ProductStateKinopioHouseParts.hpp"
#include "Sequence/ProductStateMysteryBoxParts.hpp"
#include "Sequence/ProductStateOpeningLoadSound.hpp"
#include "Sound/LuigiSoundReplacer.hpp"
#include "Sound/PlayerSoundReplacer.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003A29EC[];
extern u8 data_003A29FC[];
extern u8 data_003A2A0C[];
extern u8 data_003A2A1C[];
extern u8 data_003A2A2C[];
extern u8 data_003A2A3C[];
extern u8 data_003A2A4C[];
extern u8 data_003A2A5C[];
extern u8 data_003A2D74[];
extern u8 data_003A2D84[];
extern u8 data_003A2D94[];
extern u8 data_003AE1D0[];
extern u8 data_003AE1E0[];
extern u8 data_003AE1F0[];
extern u8 data_003AE200[];
extern u8 data_003AE210[];
extern u8 data_003AE220[];
extern u8 data_003AE230[];
extern u8 data_003AE240[];
extern u8 data_003AE250[];
extern u8 data_003AE260[];
extern u8 data_003AE270[];
extern u8 data_003AE280[];
extern u8 data_003AE290[];
extern u8 data_003AE3B0[];
extern u8 data_003AE3C0[];
extern u8 data_003AE3D0[];
extern u8 data_003AE438[];
extern u8 data_003AE448[];
extern u8 data_003AE458[];
extern u8 data_003AE468[];
extern u8 data_003AE478[];
extern u8 data_003AE488[];
extern u8 data_003AE498[];
extern u8 data_003AE4A8[];
extern u8 data_003AE4B8[];
extern u8 data_003AE51C[];
extern u8 data_003AE52C[];
extern u8 data_003AE53C[];
extern u8 data_003AE54C[];
extern u8 data_003AE55C[];
extern u8 data_003AE56C[];
extern u8 data_003AE57C[];
extern u8 data_003AE58C[];
extern u8 data_003AE59C[];
extern u8 data_003AE5AC[];
extern u8 data_003B1140[];
extern u8 data_003B1150[];
extern u8 data_003B1160[];
extern u8 data_003B1170[];
extern u8 data_003B2AFC[];
extern u8 data_003B2B0C[];
extern u8 data_003B6A28[];
extern u8 data_003B6A38[];
extern u8 data_003B6A48[];
extern u8 data_003B6A58[];
extern u8 data_003B756C[];
extern u8 data_003B757C[];
extern u8 data_003B758C[];
extern u8 data_003B759C[];
extern u8 data_003B75AC[];
extern u8 data_003B75BC[];
extern u8 data_003B75CC[];
extern u8 data_003B770C[];
extern u8 data_003B771C[];
extern u8 data_003B772C[];
extern u8 data_003B773C[];
extern u8 data_003B774C[];
extern u8 data_003B775C[];
extern u8 data_003B776C[];
extern u8 data_003B777C[];
extern u8 data_003B778C[];
extern u8 data_003B779C[];
extern u8 data_003B77AC[];
extern u8 data_003B77BC[];
extern u8 data_003B77CC[];
extern u8 data_003B77DC[];
extern u8 data_003B77EC[];
extern u8 data_003B77FC[];
extern u8 data_003B780C[];
extern u8 data_003B789C[];
extern u8 data_003B78AC[];
extern u8 data_003B78BC[];
extern u8 data_003B78CC[];
extern u8 data_003B78DC[];
extern u8 data_003B78EC[];
extern u8 data_003B7E7C[];
extern u8 data_003B7E8C[];
extern u8 data_003B7E9C[];
extern u8 data_003B8368[];
extern u8 data_003B8378[];
extern u8 data_003B8388[];
extern u8 data_003B8398[];
extern u8 data_003B83A8[];
extern u8 data_003B83B8[];
extern u8 data_003B83C8[];
extern u8 data_003B83D8[];
extern u8 data_003B83E8[];
extern u8 data_003B83F8[];
extern u8 data_003B8408[];
extern u8 data_003B8418[];
extern u8 data_003B8428[];
extern u8 data_003B8438[];
extern u8 data_003B8448[];
extern u8 data_003B8458[];
extern u8 data_003B8468[];
extern u8 data_003B8EDC[];
extern u8 data_003B8EEC[];
extern u8 data_003B8EFC[];
extern u8 data_003B8F0C[];
extern u8 data_003B8F1C[];
extern u8 data_003B9188[];
extern u8 data_003B9198[];
extern u8 data_003B91A8[];
extern u8 data_003B91B8[];
extern u8 data_003B91C8[];
extern u8 data_003B91D8[];
extern u8 data_003B9968[];
extern u8 data_003B9978[];
extern u8 data_003BA118[];
extern u8 data_003BA128[];
extern u8 data_003BA138[];
extern u8 data_003BA148[];
extern u8 data_003BD28C[];
extern u8 data_003BD29C[];
extern u8 data_003BF14C[];
extern u8 data_003BF15C[];
extern u8 data_003BF9E0[];
extern u8 data_003BF9F0[];
extern u8 data_003BFA00[];
extern u8 data_003BFA10[];
extern u8 data_003C00D0[];
extern u8 data_003C00E0[];
extern u8 data_003C00F0[];
extern u8 data_003C0138[];
extern u8 data_003C0148[];
extern u8 data_003C0158[];
extern u8 data_003C0168[];
extern u8 data_003C0178[];
extern u8 data_003C04C8[];
extern u8 data_003C0604[];
extern u8 data_003C0614[];
extern u8 data_003C0624[];
extern u8 data_003C06AC[];
extern u8 data_003C06BC[];
extern u8 data_003C06CC[];
extern u8 data_003C06DC[];
extern u8 data_003C06EC[];
extern u8 data_003C0710[];
extern u8 data_003C0720[];
extern u8 data_003C0730[];
extern u8 data_003C0740[];
extern u8 data_003C0750[];
extern u8 data_003C0760[];
extern u8 data_003C0770[];
extern u8 data_003C0860[];
extern u8 data_003C0870[];
extern u8 data_003C0880[];
extern u8 data_003C0890[];
extern u8 data_003C105C[];
extern u8 data_003C106C[];
extern u8 data_003C107C[];
extern u8 data_003C175C[];
extern u8 data_003C17D0[];
extern u8 data_003C17E0[];
extern u8 data_003C17F0[];
extern u8 data_003C1800[];
extern u8 data_003C1810[];
extern u8 data_003C1820[];
extern u8 data_003C1830[];
extern u8 data_003C2370[];
extern u8 data_003C2380[];
extern u8 data_003C2390[];
extern u8 data_003C25C8[];
extern u8 data_003C25D8[];
extern u8 data_003C25E8[];
extern u8 data_003C25F8[];
extern u8 data_003C2608[];
extern u8 data_003C26B8[];
extern u8 data_003C26C8[];
extern u8 data_003C26D8[];
extern u8 data_003C274C[];
extern u8 data_003C275C[];
extern u8 data_003C276C[];
extern u8 data_003C27FC[];
extern u8 data_003C280C[];
extern u8 data_003C281C[];
extern u8 data_003D1894[];
extern u8 data_003D18AC[];
extern u8 data_003D1A44[];
extern u8 data_003D1B7C[];
extern u8 data_003D591C[];
extern u8 data_003D592C[];
extern u8 data_003D593C[];
extern u8 data_003D594C[];
extern u8 data_003D7470[];
extern PlayerSoundReplacer sPlayerSoundReplacer_003EF204;
extern f32 data_003EF6BC;
extern f32 data_003EF6C0;
extern C_003AE488 data_003F0078;
extern s32 sProductStateKinopioHouseThreadPriorities[7];
extern s32 data_003F00A0;
extern C_003AE5AC data_003F00C8;
extern sead::SafeString sSoundHeapName;
extern s32 data_003F09A0;
extern u16 sLayoutDrawScreenWidth;
extern u16 sLayoutDrawScreenHeight;
extern bool sLayoutDrawUsesDepth24;
extern u16 sLayoutDrawBottomScreenWidth;
extern u16 sLayoutDrawBottomScreenHeight;
extern bool sLayoutDrawBottomUsesDepth24;
extern nw::ut::internal::RuntimeTypeInfo sAimTargetViewUpdaterTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sFrustumProjectionUpdaterTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sLookAtTargetViewUpdaterTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sMaterialActivatorTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sOrthoProjectionUpdaterTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sRotateViewUpdaterTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sSimpleMaterialActivatorTypeInfo;
extern CourseSelectWorldButtonNrvEnd sCourseSelectWorldButtonNrvEnd;
extern TitleSceneStateStreetPassNrvOpenBackground sTitleSceneStateStreetPassNrvOpenBackground;
extern ItemStateScaleNrvSpring sItemStateScaleNrvSpring;
extern ItemStateScaleNrvAppear sItemStateScaleNrvAppear;
extern nw::ut::internal::RuntimeTypeInfo sParticleCollectionTypeInfo;
extern f32 data_003F2E14;
extern f32 data_003F2E18;
extern KoopaStateReappearNrvTailAttack sKoopaStateReappearNrvTailAttack;
extern LuigiSoundReplacer sLuigiSoundReplacer_00424888;
extern u8 data_0042488C[];
extern f32 data_0042509C;
extern f32 data_004250A0;
extern f32 data_004250A4;
extern f32 data_00430034;
extern f32 data_00430038;
extern f32 data_0043003C;
extern u8 data_004302E8[];

void initStaffRollLayoutHolderStatics()
{
    (s32&)sStaffRollLayoutHolderNrvDelay = (s32)data_003C0138;
    (s32&)sStaffRollLayoutHolderNrvScroll = (s32)data_003C0148;
    (s32&)sStaffRollLayoutHolderNrvWait = (s32)data_003C0158;
    (s32&)sStaffRollLayoutHolderNrvFin = (s32)data_003C0168;
    (s32&)sStaffRollLayoutHolderNrvEnd = (s32)data_003C0178;
    data_003F2E14 = 0.0f;
    data_003F2E18 = 10.0f;
}

void initStartEventLuigiPrisonStatics()
{
    (s32&)sStartEventLuigiPrisonNrvWaitPuppet = (s32)data_003B9188;
    (s32&)sStartEventLuigiPrisonNrvDemo = (s32)data_003B9198;
    (s32&)sStartEventLuigiPrisonNrvDemoEnd = (s32)data_003B91A8;
    (s32&)sStartEventLuigiPrisonNrvHurryUpAppear = (s32)data_003B91B8;
    (s32&)sStartEventLuigiPrisonNrvHurryUpWait = (s32)data_003B91C8;
    (s32&)sStartEventLuigiPrisonNrvHurryUpEnd = (s32)data_003B91D8;
}

void initVisibleSwitchMapPartsStatics()
{
    (s32&)sVisibleSwitchMapPartsNrvAppear = (s32)data_003BF9E0;
    (s32&)sVisibleSwitchMapPartsNrvOn = (s32)data_003BF9F0;
    (s32&)sVisibleSwitchMapPartsNrvDisappear = (s32)data_003BFA00;
    (s32&)sVisibleSwitchMapPartsNrvOff = (s32)data_003BFA10;
}

// The nerves of WalkerStateFind and what it uses when nobody gives it a WalkerStateFindParam.
void initWalkerStateFindStatics()
{
    sWalkerStateFindParamDefault.mFindTime = 0xF;
    sWalkerStateFindParamDefault.mJumpPower = 20.0f;
    sWalkerStateFindParamDefault.mTurnSpeedDegree = 5.0f;
    new ((void*)data_004302E8) sead::FixedSafeString<32>("Walk");
    (s32&)sWalkerStateFindNrvFind = (s32)data_003D591C;
    (s32&)sWalkerStateFindNrvJumpStart = (s32)data_003D594C;
    (s32&)sWalkerStateFindNrvJumpLoop = (s32)data_003D592C;
    (s32&)sWalkerStateFindNrvJumpEnd = (s32)data_003D593C;
}

void initItemStateScaleStatics()
{
    (s32&)sItemStateScaleNrvSpring = (s32)data_003BA118;
    (s32&)sItemStateScaleNrvWait = (s32)data_003BA128;
    (s32&)sItemStateScaleNrvReaction = (s32)data_003BA138;
    (s32&)sItemStateScaleNrvAppear = (s32)data_003BA148;
    sItemStateScaleParam.mSpring = 0.2f;
    sItemStateScaleParam.mDamping = 0.91f;
    sItemStateScaleParam.mScaleMin = 0.2f;
    sItemStateScaleParam.mReactionDamping = 0.91f;
    sItemStateScaleParam.mScaleMax = 1.8f;
    sItemStateScaleParam.mReactionVelocity = 0.06f;
    sItemStateScaleParam.mReactionSpring = 0.12f;
    sItemStateScaleParam.mAppearSteps = 0x14;
    sItemStateScaleParam.mAppearScaleStart = 0.25f;
}

void initBaseAnimEvaluatorTypeInfo()
{
    sBaseAnimEvaluatorTypeInfo.mParent = &sAnimObjectTypeInfo;
}

void initCameraViewUpdaterStatics()
{
    sCameraViewUpdaterTypeInfo.mParent = NULL;
    sDefaultLookAtTarget.x = 0.0f;
    sDefaultLookAtTarget.y = 0.0f;
    sDefaultLookAtTarget.z = -1.0f;
    sDefaultLookAtUpward.x = 0.0f;
    sDefaultLookAtUpward.y = 1.0f;
    sDefaultLookAtUpward.z = 0.0f;
    data_0042509C = 0.0f;
    data_004250A0 = 0.0f;
    data_004250A4 = 0.0f;
}

void initMaterialActivatorTypeInfo()
{
    sMaterialActivatorTypeInfo.mParent = &sIMaterialActivatorTypeInfo;
}

void initRotateViewUpdaterTypeInfo()
{
    sRotateViewUpdaterTypeInfo.mParent = &sCameraViewUpdaterTypeInfo;
}

void initSoundHeapStatics()
{
    new ((void*)&sSoundHeapName) sead::SafeString("SoundHeap");
    __aeabi_atexit();
}

void initDspMasterSettingsStatics()
{
    sDspMasterSettings.mIsInitialized = false;
    sDspMasterSettings.mLock.mLock = 0;
    sDspMasterSettings.mLock.mOwner = 0;
    sDspMasterSettings.mLock.mLockCount = -1;
    __aeabi_atexit();
}

void initBoomerangBrosBoomerangStatics()
{
    (s32&)sBoomerangBrosBoomerangNrvHold = (s32)data_003C06AC;
    (s32&)sBoomerangBrosBoomerangNrvMove = (s32)data_003C06BC;
    (s32&)sBoomerangBrosBoomerangNrvBrake = (s32)data_003C06CC;
    (s32&)sBoomerangBrosBoomerangNrvStop = (s32)data_003C06DC;
    (s32&)sBoomerangBrosBoomerangNrvReturn = (s32)data_003C06EC;
    data_00430034 = 0.0f;
    data_00430038 = 0.0f;
    data_0043003C = 0.0f;
}

void initBunbunStateKouraAttackStatics()
{
    (s32&)sBunbunStateKouraAttackNrvChangeShell = (s32)data_003C17D0;
    (s32&)sBunbunStateKouraAttackNrvSpinSign = (s32)data_003C17E0;
    (s32&)sBunbunStateKouraAttackNrvSpinStart = (s32)data_003C17F0;
    (s32&)sBunbunStateKouraAttackNrvSpin = (s32)data_003C1800;
    (s32&)sBunbunStateKouraAttackNrvSpinBrake = (s32)data_003C1810;
    (s32&)sBunbunStateKouraAttackNrvRecoverShellStart = (s32)data_003C1820;
    (s32&)sBunbunStateKouraAttackNrvRecoverShell = (s32)data_003C1830;
}

void initCameraVerticalAbsorberStatics()
{
    (s32&)sCameraVerticalAbsorberNrvAbsorb = (s32)data_003B1140;
    (s32&)sCameraVerticalAbsorberNrvFollowStart = (s32)data_003B1150;
    (s32&)sCameraVerticalAbsorberNrvFollow = (s32)data_003B1160;
    (s32&)sCameraVerticalAbsorberNrvFollowGround = (s32)data_003B1170;
}

void initCourseSelectWorldButtonStatics()
{
    (s32&)sCourseSelectWorldButtonNrvAppear = (s32)data_003B7E7C;
    (s32&)sCourseSelectWorldButtonNrvWait = (s32)data_003B7E8C;
    (s32&)sCourseSelectWorldButtonNrvEnd = (s32)data_003B7E9C;
}

void initDemoWorldIntervalStatics()
{
    (s32&)sDemoWorldIntervalNrvDemo = (s32)data_003B8EDC;
    (s32&)sDemoWorldIntervalNrvPhoto = (s32)data_003B8EEC;
    (s32&)sDemoWorldIntervalNrvPhotoEnd = (s32)data_003B8EFC;
    (s32&)sDemoWorldIntervalNrvDemo2nd = (s32)data_003B8F0C;
    (s32&)sDemoWorldIntervalNrvEnd = (s32)data_003B8F1C;
}

void initSoundListenerTargetsStatics()
{
    (s32&)sSoundListenerTargetPlayer = (s32)data_003D1B7C;
    (s32&)sSoundListenerTargetCamera = (s32)data_003D1A44;
    __aeabi_atexit();
}

void initKoopaStateReappearStatics()
{
    (s32&)sKoopaStateReappearNrvSearch = (s32)data_003C25C8;
    (s32&)sKoopaStateReappearNrvWait = (s32)data_003C25D8;
    (s32&)sKoopaStateReappearNrvJump = (s32)data_003C25E8;
    (s32&)sKoopaStateReappearNrvLand = (s32)data_003C25F8;
    (s32&)sKoopaStateReappearNrvTailAttack = (s32)data_003C2608;
}

void initKoopaStateFirePlayerStatics()
{
    (s32&)sKoopaStateFirePlayerNrvWait = (s32)data_003C26B8;
    (s32&)sKoopaStateFirePlayerNrvStart = (s32)data_003C26C8;
    (s32&)sKoopaStateFirePlayerNrvFire = (s32)data_003C26D8;
    sFirePlayerMouthOffset.x = 0.0f;
    sFirePlayerMouthOffset.y = -60.0f;
    sFirePlayerMouthOffset.z = 100.0f;
    sFirePlayerPlayerOffset.x = 0.0f;
    sFirePlayerPlayerOffset.y = 120.0f;
    sFirePlayerPlayerOffset.z = 0.0f;
}

void initKoopaStateJumpHorizontalStatics()
{
    (s32&)sKoopaStateJumpHorizontalNrvStart = (s32)data_003C274C;
    (s32&)sKoopaStateJumpHorizontalNrvJump = (s32)data_003C275C;
    (s32&)sKoopaStateJumpHorizontalNrvLand = (s32)data_003C276C;
}

void initKoopaStateJumpVerticalStatics()
{
    (s32&)sKoopaStateJumpVerticalNrvStart = (s32)data_003C27FC;
    (s32&)sKoopaStateJumpVerticalNrvJump = (s32)data_003C280C;
    (s32&)sKoopaStateJumpVerticalNrvLand = (s32)data_003C281C;
}

void initProductStateMysteryBoxStatics()
{
    s32 mainPriority = sMainThreadPriority;
    sProductStateMysteryBoxThreadPriorities[2] = mainPriority + 1;
    sProductStateMysteryBoxThreadPriorities[3] = mainPriority + 1;
    sProductStateMysteryBoxThreadPriorities[4] = mainPriority + 2;
    sProductStateMysteryBoxThreadPriorities[0] = mainPriority;
    sProductStateMysteryBoxThreadPriorities[1] = mainPriority - 1;
    sProductStateMysteryBoxThreadPriorities[5] = mainPriority + 2;
    sProductStateMysteryBoxThreadPriorities[6] = mainPriority + 3;
    (s32&)sProductStateMysteryBoxNrvLoad = (s32)data_003AE51C;
    (s32&)sProductStateMysteryBoxNrvLoadEnd = (s32)data_003AE52C;
    (s32&)sProductStateMysteryBoxNrvPlay = (s32)data_003AE53C;
    (s32&)sProductStateMysteryBoxNrvDestroy = (s32)data_003AE54C;
    (s32&)sProductStateMysteryBoxNrvEndClear = (s32)data_003AE55C;
    (s32&)sProductStateMysteryBoxNrvEndMiss = (s32)data_003AE56C;
    (s32&)sProductStateMysteryBoxNrvEndGameOver = (s32)data_003AE57C;
    (s32&)sProductStateMysteryBoxNrvEndGameOverEnd = (s32)data_003AE58C;
    (s32&)sProductStateMysteryBoxNrvEndGoBack = (s32)data_003AE59C;
    (s32&)data_003F00C8 = (s32)data_003AE5AC;
}

void initRollingReflectMapPartsStatics()
{
    (s32&)sRollingReflectMapPartsNrvWait = (s32)data_003BF14C;
    (s32&)sRollingReflectMapPartsNrvReflect = (s32)data_003BF15C;
}

void initSaveDataAccessSequenceStatics()
{
    (s32&)sSaveDataAccessSequenceNrvWait = (s32)data_003A29EC;
    (s32&)sSaveDataAccessSequenceNrvFormatAppear = (s32)data_003A29FC;
    (s32&)sSaveDataAccessSequenceNrvFormat = (s32)data_003A2A0C;
    (s32&)sSaveDataAccessSequenceNrvLoad = (s32)data_003A2A1C;
    (s32&)sSaveDataAccessSequenceNrvSaveAppear = (s32)data_003A2A2C;
    (s32&)sSaveDataAccessSequenceNrvSave = (s32)data_003A2A3C;
    (s32&)sSaveDataAccessSequenceNrvSaveCompleted = (s32)data_003A2A4C;
    (s32&)sSaveDataAccessSequenceNrvError = (s32)data_003A2A5C;
}

void initTitleSceneStateStreetPassStatics()
{
    (s32&)sTitleSceneStateStreetPassNrvEnd = (s32)data_003B8368;
    (s32&)sTitleSceneStateStreetPassNrvOpenBackground = (s32)data_003B8378;
    (s32&)sTitleSceneStateStreetPassNrvStart = (s32)data_003B8388;
    (s32&)sTitleSceneStateStreetPassNrvCloseBackground = (s32)data_003B8398;
    (s32&)sTitleSceneStateStreetPassNrvBegin00 = (s32)data_003B83A8;
    (s32&)sTitleSceneStateStreetPassNrvBegin01 = (s32)data_003B83B8;
    (s32&)sTitleSceneStateStreetPassNrvBegin02 = (s32)data_003B83C8;
    (s32&)sTitleSceneStateStreetPassNrvSetting = (s32)data_003B83D8;
    (s32&)sTitleSceneStateStreetPassNrvCheckAvailable = (s32)data_003B83E8;
    (s32&)sTitleSceneStateStreetPassNrvCreate = (s32)data_003B83F8;
    (s32&)sTitleSceneStateStreetPassNrvSuccess = (s32)data_003B8408;
    (s32&)sTitleSceneStateStreetPassNrvWireless = (s32)data_003B8418;
    (s32&)sTitleSceneStateStreetPassNrvDisable = (s32)data_003B8428;
    (s32&)sTitleSceneStateStreetPassNrvParentalLock = (s32)data_003B8438;
    (s32&)sTitleSceneStateStreetPassNrvEula = (s32)data_003B8448;
    (s32&)sTitleSceneStateStreetPassNrvNotAvailable = (s32)data_003B8458;
    (s32&)sTitleSceneStateStreetPassNrvMessageBoxFull = (s32)data_003B8468;
}

void initIMaterialActivatorTypeInfo()
{
    sIMaterialActivatorTypeInfo.mParent = NULL;
}

void initParticleCollectionTypeInfo()
{
    sParticleCollectionTypeInfo.mParent = &sSceneObjectTypeInfo;
}

void initPointViewportStatics()
{
    sPointViewport.x = 0.004166667f;
    sPointViewport.y = 0.0025f;
    sPointViewport.z = 0.0f;
    sPointViewport.w = 0.0f;
}

void initBlockStateCoinRandom10Statics()
{
    (s32&)sBlockStateCoinRandom10NrvWait = (s32)data_003C2370;
    (s32&)sBlockStateCoinRandom10NrvReaction = (s32)data_003C2380;
    (s32&)sBlockStateCoinRandom10NrvWaitNextHit = (s32)data_003C2390;
}

void initFugumannenFromGeneratorStatics()
{
    (s32&)sFugumannenFromGeneratorNrvAppear = (s32)data_003C0860;
    (s32&)sFugumannenFromGeneratorNrvFlyWait = (s32)data_003C0870;
    (s32&)sFugumannenFromGeneratorNrvDisappear = (s32)data_003C0880;
    (s32&)sFugumannenFromGeneratorNrvBlowDown = (s32)data_003C0890;
}

void initButtonPushStatics()
{
    (s32&)sButtonPushNrvWait = (s32)data_003B9968;
    (s32&)sButtonPushNrvPush = (s32)data_003B9978;
}

void initStageSceneStateGameOverStatics()
{
    (s32&)sStageSceneStateGameOverNrvStandBy = (s32)data_003B789C;
    (s32&)sStageSceneStateGameOverNrvWait = (s32)data_003B78AC;
    (s32&)sStageSceneStateGameOverNrvDemo = (s32)data_003B78BC;
    (s32&)sStageSceneStateGameOverNrvMenu = (s32)data_003B78CC;
    (s32&)sStageSceneStateGameOverNrvContinue = (s32)data_003B78DC;
    (s32&)sStageSceneStateGameOverNrvEnd = (s32)data_003B78EC;
}

void initActorStateParabolicMoveStatics()
{
    (s32&)sActorStateParabolicMoveNrvMove = (s32)data_003C175C;
}

void initBlockDragonQuestionBlockStatics()
{
    (s32&)sBlockDragonQuestionBlockNrvBefore = (s32)data_003C0604;
    (s32&)sBlockDragonQuestionBlockNrvAfter = (s32)data_003C0614;
    (s32&)sBlockDragonQuestionBlockNrvDown = (s32)data_003C0624;
    sBlockDragonCoinOffset.x = 0.0f;
    sBlockDragonCoinOffset.y = 150.0f;
    sBlockDragonCoinOffset.z = 0.0f;
}

void initBoomerangBrosStateAttackStatics()
{
    (s32&)sBoomerangBrosStateAttackNrvAttack = (s32)data_003C0710;
    (s32&)sBoomerangBrosStateAttackNrvAttack2nd = (s32)data_003C0720;
    (s32&)sBoomerangBrosStateAttackNrvAttackEnd = (s32)data_003C0730;
    (s32&)sBoomerangBrosStateAttackNrvAttack2ndEnd = (s32)data_003C0740;
    (s32&)sBoomerangBrosStateAttackNrvWaitReturn = (s32)data_003C0750;
    (s32&)sBoomerangBrosStateAttackNrvCatch = (s32)data_003C0760;
    (s32&)sBoomerangBrosStateAttackNrvAttackWait = (s32)data_003C0770;
}

void initProductStateCourseSelectStatics()
{
    s32 mainPriority = sMainThreadPriority;
    sProductStateCourseSelectThreadPriorities[2] = mainPriority + 1;
    sProductStateCourseSelectThreadPriorities[3] = mainPriority + 1;
    sProductStateCourseSelectThreadPriorities[4] = mainPriority + 2;
    sProductStateCourseSelectThreadPriorities[0] = mainPriority;
    sProductStateCourseSelectThreadPriorities[1] = mainPriority - 1;
    sProductStateCourseSelectThreadPriorities[5] = mainPriority + 2;
    sProductStateCourseSelectThreadPriorities[6] = mainPriority + 3;
    (s32&)sProductStateCourseSelectNrvLoad = (s32)data_003AE1D0;
    (s32&)sProductStateCourseSelectNrvLoadEnd = (s32)data_003AE1E0;
    (s32&)sProductStateCourseSelectNrvPlay = (s32)data_003AE1F0;
    (s32&)sProductStateCourseSelectNrvDestroy = (s32)data_003AE200;
    (s32&)sProductStateCourseSelectNrvLoadStageClear = (s32)data_003AE210;
    (s32&)sProductStateCourseSelectNrvLoadDemo = (s32)data_003AE220;
    (s32&)sProductStateCourseSelectNrvLoadMiss = (s32)data_003AE230;
    (s32&)sProductStateCourseSelectNrvLoadWorldDemo = (s32)data_003AE240;
    (s32&)sProductStateCourseSelectNrvPlayWorldDemo = (s32)data_003AE250;
    (s32&)sProductStateCourseSelectNrvPlayDemo = (s32)data_003AE260;
    (s32&)sProductStateCourseSelectNrvDestroyDemo = (s32)data_003AE270;
    (s32&)sProductStateCourseSelectNrvChangePlayer = (s32)data_003AE280;
    (s32&)sProductStateCourseSelectNrvEndToTitle = (s32)data_003AE290;
}

void initProductStateKinopioGameOverStatics()
{
    s32 mainPriority = sMainThreadPriority;
    sProductStateKinopioGameOverThreadPriorities[0] = mainPriority;
    sProductStateKinopioGameOverThreadPriorities[2] = mainPriority + 1;
    sProductStateKinopioGameOverThreadPriorities[1] = mainPriority - 1;
    sProductStateKinopioGameOverThreadPriorities[3] = mainPriority + 1;
    sProductStateKinopioGameOverThreadPriorities[4] = mainPriority + 2;
    sProductStateKinopioGameOverThreadPriorities[5] = mainPriority + 2;
    sProductStateKinopioGameOverThreadPriorities[6] = mainPriority + 3;
    (s32&)sProductStateKinopioGameOverNrvLoad = (s32)data_003AE3B0;
    (s32&)sProductStateKinopioGameOverNrvPlay = (s32)data_003AE3C0;
    (s32&)sProductStateKinopioGameOverNrvDestroy = (s32)data_003AE3D0;
}

void initProductStateKinopioHouseStatics()
{
    s32 mainPriority = sMainThreadPriority;
    sProductStateKinopioHouseThreadPriorities[2] = mainPriority + 1;
    sProductStateKinopioHouseThreadPriorities[3] = mainPriority + 1;
    sProductStateKinopioHouseThreadPriorities[4] = mainPriority + 2;
    sProductStateKinopioHouseThreadPriorities[0] = mainPriority;
    sProductStateKinopioHouseThreadPriorities[1] = mainPriority - 1;
    sPhotoAlbumInitThreadPriority = mainPriority + 2;
    data_003F00A0 = mainPriority + 3;
    (s32&)sProductStateKinopioHouseNrvLoad = (s32)data_003AE438;
    (s32&)sProductStateKinopioHouseNrvLoadEnd = (s32)data_003AE448;
    (s32&)sProductStateKinopioHouseNrvPlay = (s32)data_003AE458;
    (s32&)sProductStateKinopioHouseNrvDestroy = (s32)data_003AE468;
    (s32&)sProductStateKinopioHouseNrvEnd = (s32)data_003AE478;
    (s32&)data_003F0078 = (s32)data_003AE488;
    (s32&)sProductStateKinopioHouseNrvLoadPhotoAlbum = (s32)data_003AE498;
    (s32&)sProductStateKinopioHouseNrvPlayPhotoAlbum = (s32)data_003AE4A8;
    (s32&)sProductStateKinopioHouseNrvDestroyPhotoAlbum = (s32)data_003AE4B8;
}

// Fills in the numbers of the two lists of commands that prepare a screen for layouts: the viewport, the scissor box and the depth range, for the upper and the lower screen's size.
void initExecutorListLayoutDrawStatics()
{
    sLayoutDrawScreenWidth = 0xF0;
    sLayoutDrawScreenHeight = 0x190;
    sLayoutDrawCommand[4] = nngx::convertToFloat24(120.0f);
    s32 scaleXBits = bits(2.0f / (f32)(u32)sLayoutDrawScreenWidth);
    s32 scaleX = scaleXBits & (s32)0x80000000;
    if (scaleX != 0) scaleX = 0x40000000;
    s32 exponentX = scaleXBits & 0x7FFFFFFF;
    s32 biasedExponentX = (u32)(scaleXBits << 1) >> 0x18;
    if (exponentX != 0) {
        exponentX = biasedExponentX - 64;
        if (biasedExponentX - 64 < 0) goto L23;
        if (exponentX > 0x7F) {
            scaleX = 0x3F800000;
            goto L23;
        }
    }
    scaleX = scaleXBits & 0x7FFFFF | scaleX | (exponentX & 0x7F) << 0x17;
L23:;
    sLayoutDrawCommand[6] = scaleX << 1;
    sLayoutDrawCommand[7] = nngx::convertToFloat24((f32)(u32)sLayoutDrawScreenHeight * 0.5f);
    u16 height = sLayoutDrawScreenHeight;
    s32 scaleYBits = bits(2.0f / (f32)(u32)height);
    s32 scaleY = scaleYBits & (s32)0x80000000;
    if (scaleY != 0) scaleY = 0x40000000;
    s32 biasedExponentY = (u32)(scaleYBits << 1) >> 0x18;
    s32 exponentY = scaleYBits & 0x7FFFFFFF;
    if (exponentY != 0) {
        exponentY = biasedExponentY - 64;
        if (biasedExponentY - 64 < 0) goto L40;
        if (exponentY > 0x7F) {
            scaleY = 0x3F800000;
            goto L40;
        }
    }
    scaleY = scaleYBits & 0x7FFFFF | scaleY | (exponentY & 0x7F) << 0x17;
L40:;
    sLayoutDrawCommand[8] = scaleY << 1;
    u16 width = sLayoutDrawScreenWidth;
    sLayoutDrawCommand[14] = (u16)(width == 0 ? -1 : 0) | (height == 0 ? -1 : 0) << 16;
    sLayoutDrawCommand[15] = (u16)(width - 1 < 0 ? 0 : width - 1) | (height - 1 < 0 ? 0 : height - 1) << 16;
    sLayoutDrawCommand[18] = nngx::convertToFloat24(-1.0f);
    sLayoutDrawCommand[20] = nngx::convertToFloat24(0.0f / (f32)(lsl(1, !sLayoutDrawUsesDepth24 ? 16 : 0x18) - 1));
    sLayoutDrawBottomScreenWidth = 0xF0;
    sLayoutDrawBottomScreenHeight = 0x140;
    sLayoutDrawBottomCommand[4] = nngx::convertToFloat24(120.0f);
    s32 bottomScaleXBits = bits(2.0f / (f32)(u32)sLayoutDrawBottomScreenWidth);
    s32 bottomScaleX = bottomScaleXBits & (s32)0x80000000;
    if (bottomScaleX != 0) bottomScaleX = 0x40000000;
    s32 bottomBiasedExponentX = (u32)(bottomScaleXBits << 1) >> 0x18;
    s32 bottomExponentX = bottomScaleXBits & 0x7FFFFFFF;
    if (bottomExponentX != 0) {
        bottomExponentX = bottomBiasedExponentX - 64;
        if (bottomBiasedExponentX - 64 < 0) goto L85;
        if (bottomExponentX > 0x7F) {
            bottomScaleX = 0x3F800000;
            goto L85;
        }
    }
    bottomScaleX = bottomScaleXBits & 0x7FFFFF | bottomScaleX | (bottomExponentX & 0x7F) << 0x17;
L85:;
    sLayoutDrawBottomCommand[6] = bottomScaleX << 1;
    sLayoutDrawBottomCommand[7] = nngx::convertToFloat24((f32)(u32)sLayoutDrawBottomScreenHeight * 0.5f);
    u16 bottomHeight = sLayoutDrawBottomScreenHeight;
    s32 bottomScaleYBits = bits(2.0f / (f32)(u32)bottomHeight);
    s32 bottomScaleY = bottomScaleYBits & (s32)0x80000000;
    if (bottomScaleY != 0) bottomScaleY = 0x40000000;
    s32 bottomBiasedExponentY = (u32)(bottomScaleYBits << 1) >> 0x18;
    s32 bottomExponentY = bottomScaleYBits & 0x7FFFFFFF;
    if (bottomExponentY != 0) {
        bottomExponentY = bottomBiasedExponentY - 64;
        if (bottomBiasedExponentY - 64 < 0) goto LA2;
        if (bottomExponentY > 0x7F) {
            bottomScaleY = 0x3F800000;
            goto LA2;
        }
    }
    bottomScaleY = bottomScaleYBits & 0x7FFFFF | bottomScaleY | (bottomExponentY & 0x7F) << 0x17;
LA2:;
    sLayoutDrawBottomCommand[8] = bottomScaleY << 1;
    u16 bottomWidth = sLayoutDrawBottomScreenWidth;
    sLayoutDrawBottomCommand[14] = (u16)(bottomWidth == 0 ? -1 : 0) | (bottomHeight == 0 ? -1 : 0) << 16;
    sLayoutDrawBottomCommand[15] = (u16)(bottomWidth - 1 < 0 ? 0 : bottomWidth - 1) | (bottomHeight - 1 < 0 ? 0 : bottomHeight - 1) << 16;
    sLayoutDrawBottomCommand[18] = nngx::convertToFloat24(-1.0f);
    sLayoutDrawBottomCommand[20] = nngx::convertToFloat24(0.0f / (f32)(lsl(1, !sLayoutDrawBottomUsesDepth24 ? 16 : 0x18) - 1));
}

void initSimpleLayoutAppearWaitStatics()
{
    (s32&)sSimpleLayoutAppearWaitNrvAppear = (s32)data_003B2AFC;
    (s32&)sSimpleLayoutAppearWaitNrvWait = (s32)data_003B2B0C;
}

void initAimTargetViewUpdaterTypeInfo()
{
    sAimTargetViewUpdaterTypeInfo.mParent = &sCameraViewUpdaterTypeInfo;
}

void initBridgePukupukuBreakBridgeStatics()
{
    (s32&)sBridgePukupukuBreakBridgeNrvWait = (s32)data_003BD28C;
    (s32&)sBridgePukupukuBreakBridgeNrvBreak = (s32)data_003BD29C;
}

void initStageSeStatics()
{
    sStageSeFxSends[0].mAreaArg = 0;
    sStageSeFxSends[1].mAreaArg = 1;
    sStageSeFxSends[2].mAreaArg = 2;
    sStageSeFxSends[3].mAreaArg = 3;
}

void initCoinPopUpGatheringObserverStatics()
{
    (s32&)sCoinPopUpGatheringObserverNrvStandBy = (s32)data_003C105C;
    (s32&)sCoinPopUpGatheringObserverNrvComplete = (s32)data_003C106C;
    (s32&)sCoinPopUpGatheringObserverNrvDisappearCoin = (s32)data_003C107C;
}

void initCourseSelectStateExitStatics()
{
    (s32&)sCourseSelectStateExitNrvEnterCourse = (s32)data_003B756C;
    (s32&)sCourseSelectStateExitNrvEnterMysteryBox = (s32)data_003B757C;
    (s32&)sCourseSelectStateExitNrvEnterDokan = (s32)data_003B758C;
    (s32&)sCourseSelectStateExitNrvChangeWorld = (s32)data_003B759C;
    (s32&)sCourseSelectStateExitNrvRunToWorld = (s32)data_003B75AC;
    (s32&)sCourseSelectStateExitNrvRunToNextWorld = (s32)data_003B75BC;
    (s32&)sCourseSelectStateExitNrvChangePlayer = (s32)data_003B75CC;
}

void initKinopioHousePresentMessageStatics()
{
    (s32&)sKinopioHousePresentMessageNrvWait = (s32)data_003B6A28;
    (s32&)sKinopioHousePresentMessageNrvStartPuppet = (s32)data_003B6A38;
    (s32&)sKinopioHousePresentMessageNrvMessage = (s32)data_003B6A48;
    (s32&)sKinopioHousePresentMessageNrvEnd = (s32)data_003B6A58;
}

// Sound replacers for the player's figures and four structs of 48 bytes; nothing uses them.
void func_0038D470()
{
    (s32&)sPlayerSoundReplacer_003EF204 = (s32)data_003D18AC;
    (s32&)sLuigiSoundReplacer_00424888 = (s32)data_003D1894;
    constructArray((void*)data_0042488C, (void*)&construct<nw::snd::SoundStartInfo>, 0x30, 4);
    sLuigiSoundReplacer_00424888.mStartInfos[0].mBankIds[0] = 0x3000001;
    sLuigiSoundReplacer_00424888.mStartInfos[0].mEnableFlag = 16;
    sLuigiSoundReplacer_00424888.mStartInfos[1].mBankIds[0] = 0x3000001 | 0x3000001 >> 0x16;
    sLuigiSoundReplacer_00424888.mStartInfos[1].mEnableFlag = 16;
    sLuigiSoundReplacer_00424888.mStartInfos[2].mEnableFlag = 16;
    sLuigiSoundReplacer_00424888.mStartInfos[2].mBankIds[0] = 0x3000016;
    sLuigiSoundReplacer_00424888.mStartInfos[3].mEnableFlag = 16;
    sLuigiSoundReplacer_00424888.mStartInfos[3].mBankIds[0] = (16 >> 3) + 0x3000016;
    __aeabi_atexit();
}

void initSoundReplacerStatics()
{
    (s32&)sDefaultSoundReplacer = (s32)data_003D7470;
    __aeabi_atexit();
}

void initOrthoProjectionUpdaterTypeInfo()
{
    sOrthoProjectionUpdaterTypeInfo.mParent = &sCameraProjectionUpdaterTypeInfo;
}

void initTransformAnimEvaluatorTypeInfo()
{
    sTransformAnimEvaluatorTypeInfo.mParent = &sBaseAnimEvaluatorTypeInfo;
}

// Nothing uses the number that it sets.
void func_0038D56C()
{
    data_003F09A0 = (s32)(s32)0xE7E3FFFF;
}

void initCourseSelectStateStartStatics()
{
    (s32&)sCourseSelectStateStartNrvOpening = (s32)data_003B770C;
    (s32&)sCourseSelectStateStartNrvKoopaRunaway = (s32)data_003B771C;
    (s32&)sCourseSelectStateStartNrvDokanAppear = (s32)data_003B772C;
    (s32&)sCourseSelectStateStartNrvStageClear = (s32)data_003B773C;
    (s32&)sCourseSelectStateStartNrvMysteryBoxClear = (s32)data_003B774C;
    (s32&)sCourseSelectStateStartNrvMysteryBoxMiss = (s32)data_003B775C;
    (s32&)sCourseSelectStateStartNrvKinopioHousePresent = (s32)data_003B776C;
    (s32&)sCourseSelectStateStartNrvKinopioHouse = (s32)data_003B777C;
    (s32&)sCourseSelectStateStartNrvStretchPath = (s32)data_003B778C;
    (s32&)sCourseSelectStateStartNrvWorldChange = (s32)data_003B779C;
    (s32&)sCourseSelectStateStartNrvDokanOut = (s32)data_003B77AC;
    (s32&)sCourseSelectStateStartNrvChangePlayer = (s32)data_003B77BC;
    (s32&)sCourseSelectStateStartNrvEnd = (s32)data_003B77CC;
    (s32&)sCourseSelectStateStartNrvSave = (s32)data_003B77DC;
    (s32&)sCourseSelectStateStartNrvInterval = (s32)data_003B77EC;
    (s32&)sCourseSelectStateStartNrvMessage = (s32)data_003B77FC;
    (s32&)sCourseSelectStateStartNrvSpecialDokan = (s32)data_003B780C;
}

void initSimpleLayoutAppearWaitEndStatics()
{
    (s32&)sSimpleLayoutAppearWaitEndNrvAppear = (s32)data_003A2D74;
    (s32&)sSimpleLayoutAppearWaitEndNrvWait = (s32)data_003A2D84;
    (s32&)sSimpleLayoutAppearWaitEndNrvEnd = (s32)data_003A2D94;
}

void initCameraProjectionUpdaterStatics()
{
    sCameraProjectionUpdaterTypeInfo.mParent = NULL;
    data_003EF6BC = 0.0f;
    data_003EF6C0 = 0.0f;
}

void initLookAtTargetViewUpdaterTypeInfo()
{
    sLookAtTargetViewUpdaterTypeInfo.mParent = &sCameraViewUpdaterTypeInfo;
}

void initSceneEnvironmentSettingTypeInfo()
{
    sSceneEnvironmentSettingTypeInfo.mParent = &sSceneObjectTypeInfo;
}

void initSimpleMaterialActivatorTypeInfo()
{
    sSimpleMaterialActivatorTypeInfo.mParent = &sIMaterialActivatorTypeInfo;
}

void initCollectCoinBoardStatics()
{
    (s32&)sCollectCoinBoardNrvWait = (s32)data_003C00D0;
    (s32&)sCollectCoinBoardNrvOpen = (s32)data_003C00E0;
    (s32&)sCollectCoinBoardNrvLock = (s32)data_003C00F0;
    sCollectCoinBoardOffset.x = 80.0f;
    sCollectCoinBoardOffset.y = 35.0f;
    sCollectCoinBoardOffset.z = 5.0f;
}

void initPunpunStageDamageLineStatics()
{
    (s32&)sPunpunStageDamageLineNrvWait = (s32)data_003C04C8;
}

void initFrustumProjectionUpdaterTypeInfo()
{
    sFrustumProjectionUpdaterTypeInfo.mParent = &sCameraProjectionUpdaterTypeInfo;
}
