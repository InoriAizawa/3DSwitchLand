#include "System/StaticInitializersCounterMii.hpp"

#include "Boss/KoopaFireGenerator.hpp"
#include "Boss/KoopaStateDemoBattleEndExeTrueForm.hpp"
#include "Boss/KoopaStateDemoBattleEndParts.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Boss/KoopaStateEndDemo.hpp"
#include "Boss/KoopaStateFireLongExeFire.hpp"
#include "Boss/KoopaStateFireLongParts.hpp"
#include "Boss/PunpunStateAttack.hpp"
#include "Enemy/EnemyStateBlowDownParts.hpp"
#include "Enemy/EnemyStateJumpOut.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/Pukupuku.hpp"
#include "Enemy/PukupukuGeneratorParts.hpp"
#include "Enemy/WalkerStateAttack.hpp"
#include "Enemy/WalkerStateWanderParts.hpp"
#include "Item/CoinCollectParts.hpp"
#include "Item/ItemCountUpTimer.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/CounterMii.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/StaffRollNintendoNrvUnused.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Crt/WideString.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ButtonCursorNrvAppear.hpp"
#include "Library/Nerve/CourseSelectCourseNrvBoardEnd.hpp"
#include "Library/Nerve/CourseSelectCourseNrvOpen.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvWorldChange.hpp"
#include "Library/Nerve/CourseSelectWorldNrvOpenCourse.hpp"
#include "Library/Nerve/ItemStockDirectorNrvConfirm.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStockEnd.hpp"
#include "Library/Nerve/PunpunStateAttackNrvThrowEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WipeCurtainNrvClose.hpp"
#include "Library/Nerve/WipeCurtainNrvCloseResult.hpp"
#include "Library/Nn/FsExtSaveData.hpp"
#include "Library/Nn/FsFileAccess.hpp"
#include "Library/Nn/FsFindArchive.hpp"
#include "Library/Nn/ServerDirectory.hpp"
#include "Library/Nn/UnitHeap.hpp"
#include "Library/Nw/AdshrCurve.hpp"
#include "Library/Nw/RenderContextTarget.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SequenceSoundParts.hpp"
#include "Library/Nw/Sound3DEngineTypes.hpp"
#include "Library/Nw/SoundPlayer.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/ControllerWrapper.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "MapObj/AquariumSwimDebris.hpp"
#include "MapObj/BlockQuestionFlying.hpp"
#include "MapObj/CandlestandObserver.hpp"
#include "MapObj/KickStoneStateHole.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "MapObj/PatanBoardStarter.hpp"
#include "MapObj/StartEventHurryUp.hpp"
#include "MapObj/Trampoline.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectPlayerRunDirection.hpp"
#include "Scene/CourseSelectPlayerTryRun.hpp"
#include "Scene/CourseSelectSceneActors.hpp"
#include "Sequence/ProductStateEndingParts.hpp"
#include "Sequence/ProductStateStageParts.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sequence/ProductStateTitle.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003ADF14[];
extern u8 data_003ADF24[];
extern u8 data_003ADF34[];
extern u8 data_003ADF44[];
extern u8 data_003ADF54[];
extern u8 data_003ADF64[];
extern u8 data_003ADF74[];
extern u8 data_003ADF84[];
extern u8 data_003ADF94[];
extern u8 data_003AE338[];
extern u8 data_003AE348[];
extern u8 data_003AE358[];
extern u8 data_003AE368[];
extern u8 data_003AE378[];
extern u8 data_003AE388[];
extern u8 data_003AE398[];
extern u8 data_003AE6A4[];
extern u8 data_003AE6B4[];
extern u8 data_003AE6C4[];
extern u8 data_003AE6D4[];
extern u8 data_003AE6E4[];
extern u8 data_003AE6F4[];
extern u8 data_003AE704[];
extern u8 data_003AE714[];
extern u8 data_003AE724[];
extern u8 data_003AE734[];
extern u8 data_003AE744[];
extern u8 data_003AE754[];
extern u8 data_003AE7DC[];
extern u8 data_003AE7EC[];
extern u8 data_003AE7FC[];
extern u8 data_003AE80C[];
extern u8 data_003AE81C[];
extern u8 data_003AE82C[];
extern u8 data_003AE83C[];
extern u8 data_003AE84C[];
extern u8 data_003AE85C[];
extern u8 data_003AE86C[];
extern u8 data_003AE87C[];
extern u8 data_003AE88C[];
extern u8 data_003AE89C[];
extern u8 data_003B230C[];
extern u8 data_003B2934[];
extern u8 data_003B2944[];
extern u8 data_003B2954[];
extern u8 data_003B2964[];
extern u8 data_003B2974[];
extern u8 data_003B2984[];
extern u8 data_003B6AB0[];
extern u8 data_003B6AC0[];
extern u8 data_003B6AD0[];
extern u8 data_003B6AE0[];
extern u8 data_003B6AF0[];
extern u8 data_003B6B00[];
extern u8 data_003B6B10[];
extern u8 data_003B6B20[];
extern u8 data_003B6B30[];
extern u8 data_003B70EC[];
extern u8 data_003B70FC[];
extern u8 data_003B710C[];
extern u8 data_003B711C[];
extern u8 data_003B712C[];
extern u8 data_003B713C[];
extern u8 data_003B7500[];
extern u8 data_003B7AE4[];
extern u8 data_003B7AF4[];
extern u8 data_003B7B04[];
extern u8 data_003B7B14[];
extern u8 data_003B8AE8[];
extern u8 data_003B8AF8[];
extern u8 data_003B8B08[];
extern u8 data_003B9100[];
extern u8 data_003B9110[];
extern u8 data_003B9120[];
extern u8 data_003B9130[];
extern u8 data_003B97E0[];
extern u8 data_003B97F0[];
extern u8 data_003B9800[];
extern u8 data_003B9810[];
extern u8 data_003B99A8[];
extern u8 data_003BA39C[];
extern u8 data_003BA3AC[];
extern u8 data_003BA3BC[];
extern u8 data_003BC2D8[];
extern u8 data_003BC2E8[];
extern u8 data_003BC2F8[];
extern u8 data_003BCE0C[];
extern u8 data_003BD110[];
extern u8 data_003BD120[];
extern u8 data_003BD130[];
extern u8 data_003BD140[];
extern u8 data_003BD150[];
extern u8 data_003BD160[];
extern u8 data_003BD3D0[];
extern u8 data_003BD3E0[];
extern u8 data_003BECA0[];
extern u8 data_003BECB0[];
extern u8 data_003BECC0[];
extern u8 data_003BECD0[];
extern u8 data_003BF4E4[];
extern u8 data_003BF4F4[];
extern u8 data_003C0198[];
extern u8 data_003C080C[];
extern u8 data_003C0C20[];
extern u8 data_003C0DD0[];
extern u8 data_003C0DE0[];
extern u8 data_003C0DF0[];
extern u8 data_003C0E00[];
extern u8 data_003C0E90[];
extern u8 data_003C0EA0[];
extern u8 data_003C0EB0[];
extern u8 data_003C0EF8[];
extern u8 data_003C0FBC[];
extern u8 data_003C0FCC[];
extern u8 data_003C1704[];
extern u8 data_003C1714[];
extern u8 data_003C1724[];
extern u8 data_003C1BB4[];
extern u8 data_003C1BC4[];
extern u8 data_003C1BD4[];
extern u8 data_003C1BE4[];
extern u8 data_003C1BF4[];
extern u8 data_003C1C04[];
extern u8 data_003C1C14[];
extern u8 data_003C2160[];
extern u8 data_003C24C8[];
extern u8 data_003C24D8[];
extern u8 data_003C24E8[];
extern u8 data_003C24F8[];
extern u8 data_003C2508[];
extern u8 data_003C2518[];
extern u8 data_003C253C[];
extern u8 data_003C254C[];
extern u8 data_003C255C[];
extern u8 data_003C256C[];
extern u8 data_003C257C[];
extern u8 data_003C267C[];
extern u8 data_003C268C[];
extern u8 data_003C2960[];
extern u8 data_003C2970[];
extern u8 data_003C2980[];
extern u8 data_003C2990[];
extern u8 data_003C29A0[];
extern u8 data_003C29B0[];
extern u8 data_003C29C0[];
extern u8 data_003D58D4[];
extern u8 data_003D58E4[];
extern u8 data_003E1000[];
extern u8 data_003E1100[];
extern u8 data_003E1180[];
extern nw::ut::internal::RuntimeTypeInfo sTypeInfo_003EF194;
extern nw::ut::internal::RuntimeTypeInfo sTypeInfo_003EF198;
extern nw::ut::internal::RuntimeTypeInfo sTypeInfo_003EF19C;
extern sead::SafeString sAudio3DMgrName;
extern sead::SafeString sAudioPlayerName;
extern sead::SafeString sAudioSystemName;
extern s32 sProductStateStageThreadPriorities[5];
extern s32 data_003F015C;
extern s32 sProductStateTitleThreadPriorities[5];
extern s32 data_003F01AC;
extern nw::ut::internal::RuntimeTypeInfo sTypeInfo_003F072C;
extern s32 data_003F0998;
extern s32 data_003F099C;
extern s32 data_003F1490;
extern s32 data_003F1498;
extern s32 data_003F14A0;
extern C_003C1724 data_003F327C;
extern f32 data_0042A4C0;
extern f32 data_0042A4C4;
extern f32 data_0042A4C8;
extern f32 data_0042A4CC;
extern u8 data_00430240[];
extern u8 data_00430328[];
extern u8 data_00430354[];

void initCounterMiiStatics()
{
    (s32&)sCounterMiiNrvWait = (s32)data_003B99A8;
}

void initMysteryBoxRuleObjStatics()
{
    (s32&)sMysteryBoxRuleObjNrvIntroduce = (s32)data_003B70EC;
    (s32&)sMysteryBoxRuleObjNrvWaitPlayer = (s32)data_003B70FC;
    (s32&)sMysteryBoxRuleObjNrvCountDown = (s32)data_003B710C;
    (s32&)sMysteryBoxRuleObjNrvTimeUp = (s32)data_003B711C;
    (s32&)sMysteryBoxRuleObjNrvStartPuppet = (s32)data_003B712C;
    (s32&)sMysteryBoxRuleObjNrvStreetPassExplain = (s32)data_003B713C;
}

void initPackunTraceStatics()
{
    (s32&)sPackunTraceNrvWait = (s32)data_003C0C20;
}

void initPatanBoardStarterStatics()
{
    (s32&)sPatanBoardStarterNrvOffWait = (s32)data_003BECA0;
    (s32&)sPatanBoardStarterNrvReaction = (s32)data_003BECB0;
    (s32&)sPatanBoardStarterNrvOnWait = (s32)data_003BECC0;
    (s32&)sPatanBoardStarterNrvOnToOff = (s32)data_003BECD0;
}

void initProductStateStageStatics()
{
    s32 mainPriority = sMainThreadPriority;
    sProductStateStageThreadPriorities[2] = mainPriority + 1;
    sProductStateStageThreadPriorities[3] = mainPriority + 1;
    sProductStateStageThreadPriorities[4] = mainPriority + 2;
    sProductStateStageThreadPriorities[0] = mainPriority;
    sProductStateStageThreadPriorities[1] = mainPriority - 1;
    sStageSceneInitPriority = mainPriority + 2;
    data_003F015C = mainPriority + 3;
    (s32&)sProductStateStageNrvLoad = (s32)data_003AE6A4;
    (s32&)sProductStateStageNrvLoadKoopaLastDoor = (s32)data_003AE6B4;
    (s32&)sProductStateStageNrvPlay = (s32)data_003AE6C4;
    (s32&)sProductStateStageNrvDestroy = (s32)data_003AE6D4;
    (s32&)sProductStateStageNrvLoadRetry = (s32)data_003AE6E4;
    (s32&)sProductStateStageNrvEndClear = (s32)data_003AE6F4;
    (s32&)sProductStateStageNrvEndGameOver = (s32)data_003AE704;
    (s32&)sProductStateStageNrvEndGameOverEnd = (s32)data_003AE714;
    (s32&)sProductStateStageNrvEndGoBackCourseSelect = (s32)data_003AE724;
    (s32&)sProductStateStageNrvEndGoBackTitle = (s32)data_003AE734;
    (s32&)sProductStateStageNrvEndLastClear = (s32)data_003AE744;
    (s32&)sProductStateStageNrvEndWorldWarp = (s32)data_003AE754;
}

void initProductStateTitleStatics()
{
    s32 mainPriority = sMainThreadPriority;
    sProductStateTitleThreadPriorities[2] = mainPriority + 1;
    sProductStateTitleThreadPriorities[3] = mainPriority + 1;
    sProductStateTitleThreadPriorities[4] = mainPriority + 2;
    sProductStateTitleThreadPriorities[0] = mainPriority;
    sProductStateTitleThreadPriorities[1] = mainPriority - 1;
    sTitleSceneInitPriority = mainPriority + 2;
    data_003F01AC = mainPriority + 3;
    (s32&)sProductStateTitleNrvLoadFirst = (s32)data_003AE7DC;
    (s32&)sProductStateTitleNrvLoad = (s32)data_003AE7EC;
    (s32&)sProductStateTitleNrvWipeOpen = (s32)data_003AE7FC;
    (s32&)sProductStateTitleNrvWipeOpenFirst = (s32)data_003AE80C;
    (s32&)sProductStateTitleNrvRemoveAllConfirmFirst = (s32)data_003AE81C;
    (s32&)sProductStateTitleNrvRemoveAllConfirmSecond = (s32)data_003AE82C;
    (s32&)sProductStateTitleNrvRemoveAllFormat = (s32)data_003AE83C;
    (s32&)sProductStateTitleNrvRemoveAllWait = (s32)data_003AE84C;
    (s32&)sProductStateTitleNrvRemoveAllResult = (s32)data_003AE85C;
    (s32&)sProductStateTitleNrvTitle = (s32)data_003AE86C;
    (s32&)sProductStateTitleNrvReload = (s32)data_003AE87C;
    (s32&)sProductStateTitleNrvDestroy = (s32)data_003AE88C;
    (s32&)sProductStateTitleNrvEnd = (s32)data_003AE89C;
}

void initPukupukuGeneratorStatics()
{
    (s32&)sPukupukuGeneratorNrvStandBy = (s32)data_003BC2D8;
    (s32&)sPukupukuGeneratorNrvWait = (s32)data_003BC2E8;
    (s32&)sPukupukuGeneratorNrvGenerate = (s32)data_003BC2F8;
}

void initPunpunStateAttackStatics()
{
    (s32&)sPunpunStateAttackNrvThrowSign = (s32)data_003C2960;
    (s32&)sPunpunStateAttackNrvThrow = (s32)data_003C2970;
    (s32&)sPunpunStateAttackNrvThrowNext = (s32)data_003C2980;
    (s32&)sPunpunStateAttackNrvThrowEnd = (s32)data_003C2990;
    (s32&)sPunpunStateAttackNrvCatch = (s32)data_003C29A0;
    (s32&)sPunpunStateAttackNrvInterval = (s32)data_003C29B0;
    (s32&)sPunpunStateAttackNrvThrowWait = (s32)data_003C29C0;
}

void initEnemyStateDownActionStatics()
{
    (s32&)sEnemyStateDownActionNrvDown = (s32)data_003C2160;
}

void initStaffRollNintendoStatics()
{
    (s32&)sStaffRollNintendoNrvAppear = (s32)data_003C1704;
    (s32&)sStaffRollNintendoNrvWait = (s32)data_003C1714;
    (s32&)data_003F327C = (s32)data_003C1724;
}

void initStartEventHurryUpStatics()
{
    (s32&)sStartEventHurryUpNrvStandBy = (s32)data_003B9100;
    (s32&)sStartEventHurryUpNrvAppear = (s32)data_003B9110;
    (s32&)sStartEventHurryUpNrvWait = (s32)data_003B9120;
    (s32&)sStartEventHurryUpNrvEnd = (s32)data_003B9130;
}

void initSwingNeedleRollerStatics()
{
    (s32&)sSwingNeedleRollerNrvWaitSwitch = (s32)data_003BF4E4;
    (s32&)sSwingNeedleRollerNrvSwing = (s32)data_003BF4F4;
}

void initItemCountUpTimerStatics()
{
    (s32&)sItemCountUpTimerNrvAppear = (s32)data_003B7500;
}

void initWalkerStateAttackStatics()
{
    sWalkerStateAttackParamDefault.mJumpPower = 20.0f;
    sWalkerStateAttackParamDefault.mEndStep = 0x1E;
    new ((void*)data_00430240) sead::FixedSafeString<32>("Wait");
    (s32&)sWalkerStateAttackNrvStart = (s32)data_003C0DD0;
    (s32&)sWalkerStateAttackNrvLoop = (s32)data_003C0DE0;
    (s32&)sWalkerStateAttackNrvEnd = (s32)data_003C0DF0;
    (s32&)sWalkerStateAttackNrvWait = (s32)data_003C0E00;
}

void initWalkerStateWanderStatics()
{
    sWalkerStateWanderParamDefault.mWaitTime = 0x3C;
    sWalkerStateWanderParamDefault.mWalkTime = 0x3C;
    sWalkerStateWanderParamDefault.mWalkAccel = 0.4f;
    sWalkerStateWanderParamDefault.mTurnSpeedDegree = 6.0f;
    sWalkerStateWanderParamDefault.mNearTargetDistance = 20.0f;
    new ((void*)data_00430328) sead::FixedSafeString<32>("Walk");
    new ((void*)data_00430354) sead::FixedSafeString<32>("Wait");
    (s32&)sWalkerStateWanderNrvWait = (s32)data_003D58D4;
    (s32&)sWalkerStateWanderNrvWalk = (s32)data_003D58E4;
}

void initWipeCurtainStatics()
{
    (s32&)sWipeCurtainNrvClose = (s32)data_003B2934;
    (s32&)sWipeCurtainNrvCloseWait = (s32)data_003B2944;
    (s32&)sWipeCurtainNrvOpen = (s32)data_003B2954;
    (s32&)sWipeCurtainNrvCloseResult = (s32)data_003B2964;
    (s32&)sWipeCurtainNrvResultWait = (s32)data_003B2974;
    (s32&)sWipeCurtainNrvOpenResult = (s32)data_003B2984;
}

void initActorPoseKeeperStatics()
{
    sDefaultGravity.x = 0.0f;
    sDefaultGravity.y = -1.0f;
    sDefaultGravity.z = 0.0f;
}

void initShadowVolumeQuadStatics()
{
    sShadowVolumeQuadSize.x = 30.0f;
    sShadowVolumeQuadSize.y = 30.0f;
    sShadowVolumeQuadCenter.x = -210.0f;
    sShadowVolumeQuadCenter.y = 70.0f;
    sShadowVolumeQuadCenter.z = 0.0f;
}

void initFsServerStatics()
{
    s32 isFailed;
    constructArray((void*)sArchiveEntries, (void*)&method<nn::fs::Path, &nn::fs::Path::clear>, 16, 32);
    sFsSession = 0;
    sRomFsArchiveHeapLock.mLock = 0;
    do {
        s32 oldValue = ldrex((s32)&sRomFsArchiveHeapLock);
        isFailed = strex(1, (s32)&sRomFsArchiveHeapLock);
    } while (isFailed != 0);
    sRomFsArchiveHeapLock.mOwner = 0;
    sRomFsArchiveHeapLockCount = 0;
    new ((void*)&sServerArchiveHeap) nn::fnd::UnitHeap(16, (s32)data_003E1000, 0x100, 4, 0);
    new ((void*)&sServerFileHeap) nn::fnd::UnitHeap(8, (s32)data_003E1100, 128, 4, 0);
    new ((void*)&sServerDirectoryHeap) nn::fnd::UnitHeap(8, (s32)data_003E1180, 128, 4, 0);
    __aeabi_atexit();
}

void initAnimEvaluatorTypeInfo()
{
    sAnimEvaluatorTypeInfo.mParent = &sBaseAnimEvaluatorTypeInfo;
}

void initFragmentLightTypeInfo()
{
    sFragmentLightTypeInfo.mParent = &sLightTypeInfo;
}

// The type information of an interface of nw::gfx (its file has 13 letters and stands between FragmentLight and ParticleModel); 0038AB2C and 0038B334 set those of two of its children. Nothing asks for any of them.
void initTypeInfo_0038A2D4()
{
    sTypeInfo_003EF6C8.mParent = NULL;
}

void initParticleModelTypeInfo()
{
    sParticleModelTypeInfo.mParent = &sModelTypeInfo;
}

void initParticleShapeTypeInfo()
{
    sParticleShapeTypeInfo.mParent = &sSceneObjectTypeInfo;
}

// The vector (0, 0, 0, 1); nothing uses it.
void func_0038A318()
{
    data_0042A4C0 = 0.0f;
    data_0042A4C4 = 0.0f;
    data_0042A4C8 = 0.0f;
    data_0042A4CC = 1.0f;
}

void initSkeletalModelTypeInfo()
{
    sSkeletalModelTypeInfo.mParent = &sModelTypeInfo;
}

void initTransformNodeTypeInfo()
{
    sTransformNodeTypeInfo.mParent = &sSceneNodeTypeInfo;
}

void initAudio3DMgrStatics()
{
    new ((void*)&sAudio3DMgrName) sead::SafeString("Audio3DMgr");
    __aeabi_atexit();
}

void initMasterSettingsStatics()
{
    sMasterSettings.mIsInitialized = false;
    sMasterSettings.mLock.mLock = 0;
    sMasterSettings.mLock.mOwner = 0;
    sMasterSettings.mLock.mLockCount = -1;
    __aeabi_atexit();
}

void initSequenceSoundTypeInfo()
{
    sSequenceSoundTypeInfo.mParent = &sBasicSoundTypeInfo;
}

// Named by its place: nw::snd's WaveSoundFile stands there, right after SequenceSound.
void initWaveSoundFileStatics()
{
    sWaveSoundDefaultAdshrCurve.mAttack = 0x7F;
    sWaveSoundDefaultAdshrCurve.mDecay = 0x7F;
    sWaveSoundDefaultAdshrCurve.mSustain = 0x7F;
    sWaveSoundDefaultAdshrCurve.mHold = 0x7F;
    sWaveSoundDefaultAdshrCurve.mRelease = 0x7F;
}

void initKickStoneStateHoleStatics()
{
    (s32&)sKickStoneStateHoleNrvFall = (s32)data_003C0EF8;
}

void initAquariumSwimDebrisStatics()
{
    (s32&)sAquariumSwimDebrisNrvAppear = (s32)data_003BCE0C;
}

void initBlockStateRouletteStatics()
{
    (s32&)sBlockStateRouletteNrvRoulette = (s32)data_003C0FBC;
    (s32&)sBlockStateRouletteNrvEnd = (s32)data_003C0FCC;
}

void initCounterCollectCoinStatics()
{
    (s32&)sCounterCollectCoinNrvAppear = (s32)data_003B7AE4;
    (s32&)sCounterCollectCoinNrvWait = (s32)data_003B7AF4;
    (s32&)sCounterCollectCoinNrvFlash = (s32)data_003B7B04;
    (s32&)sCounterCollectCoinNrvStandBy = (s32)data_003B7B14;
}

void initCourseSelectCourseStatics()
{
    (s32&)sCourseSelectCourseNrvWait = (s32)data_003B8AE8;
    (s32&)sCourseSelectCourseNrvOpen = (s32)data_003B8AF8;
    (s32&)sCourseSelectCourseNrvBoardEnd = (s32)data_003B8B08;
    sCourseMiniatureOffset.x = 0.0f;
    sCourseMiniatureOffset.y = -49.0f;
    sCourseMiniatureOffset.z = -360.0f;
    sSignboardMiniatureOffset.x = -330.0f;
    sSignboardMiniatureOffset.y = 100.0f;
    sSignboardMiniatureOffset.z = -660.0f;
    sCourseMiiIconOffset.x = 45.0f;
    sCourseMiiIconOffset.y = 86.0f;
    sCourseMiiIconOffset.z = -10.0f;
}

void initCourseSelectLayoutStatics()
{
    (s32&)sCourseSelectLayoutNrvWait = (s32)data_003B230C;
}

void initCourseSelectPlayerStatics()
{
    (s32&)sCourseSelectPlayerNrvWait = (s32)data_003B6AB0;
    (s32&)sCourseSelectPlayerNrvRun = (s32)data_003B6AC0;
    (s32&)sCourseSelectPlayerNrvRunEnd = (s32)data_003B6AD0;
    (s32&)sCourseSelectPlayerNrvDemoExit = (s32)data_003B6AE0;
    (s32&)sCourseSelectPlayerNrvDemo = (s32)data_003B6AF0;
    (s32&)sCourseSelectPlayerNrvRunToWorld = (s32)data_003B6B00;
    (s32&)sCourseSelectPlayerNrvRunToWorldEnd = (s32)data_003B6B10;
    (s32&)sCourseSelectPlayerNrvRunFromWorld = (s32)data_003B6B20;
    (s32&)sCourseSelectPlayerNrvHide = (s32)data_003B6B30;
}

void initEnemyStateBlowDownStatics()
{
    (s32&)sEnemyStateBlowDownNrvBlowDown = (s32)data_003C080C;
    sEnemyStateBlowDownParamDefault.mGravity = 3.5f;
    sEnemyStateBlowDownParamDefault.mAirFriction = 0.98f;
    sEnemyStateBlowDownParamDefault.mGroundFriction = 0.87f;
    sEnemyStateBlowDownParamDefault.mVelocityH = 10.0f;
    sEnemyStateBlowDownParamDefault.mVelocityUp = 43.0f;
    sEnemyStateBlowDownParamDefault.mDownStep = 0x11;
    sEnemyStateBlowDownParamDefault.mWallDownStep = 0xA;
    sEnemyStateBlowDownParamStrong.mAirFriction = 0.98f;
    sEnemyStateBlowDownParamStrong.mGroundFriction = 0.87f;
    sEnemyStateBlowDownParamStrong.mWallDownStep = 0xA;
    sEnemyStateBlowDownParamStrong.mGravity = 1.0f;
    sEnemyStateBlowDownParamStrong.mVelocityH = 3.0f;
    sEnemyStateBlowDownParamStrong.mVelocityUp = 20.0f;
    sEnemyStateBlowDownParamStrong.mDownStep = 0x1B;
}

void initKoopaFireGeneratorStatics()
{
    (s32&)sKoopaFireGeneratorNrvStartDelay = (s32)data_003BA39C;
    (s32&)sKoopaFireGeneratorNrvInterval = (s32)data_003BA3AC;
    (s32&)sKoopaFireGeneratorNrvShoot = (s32)data_003BA3BC;
}

void initKoopaStateDemoBlowDamageStatics()
{
    (s32&)sKoopaStateDemoBlowDamageNrvRun = (s32)data_003C24C8;
    (s32&)sKoopaStateDemoBlowDamageNrvFlinch = (s32)data_003C24D8;
    (s32&)sKoopaStateDemoBlowDamageNrvBreakPillar = (s32)data_003C24E8;
    (s32&)sKoopaStateDemoBlowDamageNrvSwitchOn = (s32)data_003C24F8;
    (s32&)sKoopaStateDemoBlowDamageNrvBlow = (s32)data_003C2508;
    (s32&)sKoopaStateDemoBlowDamageNrvEnd = (s32)data_003C2518;
}

void initKoopaStateDemoBattleEndStatics()
{
    (s32&)sKoopaStateDemoBattleEndNrvRun = (s32)data_003C1BB4;
    (s32&)sKoopaStateDemoBattleEndNrvFlinch = (s32)data_003C1BC4;
    (s32&)sKoopaStateDemoBattleEndNrvBreakPillar = (s32)data_003C1BD4;
    (s32&)sKoopaStateDemoBattleEndNrvDownStart = (s32)data_003C1BE4;
    (s32&)sKoopaStateDemoBattleEndNrvDown = (s32)data_003C1BF4;
    (s32&)sKoopaStateDemoBattleEndNrvTrueForm = (s32)data_003C1C04;
    (s32&)sKoopaStateDemoBattleEndNrvEnd = (s32)data_003C1C14;
    sKoopaTrueFormOffset.x = 0.0f;
    sKoopaTrueFormOffset.y = 150.0f;
    sKoopaTrueFormOffset.z = 0.0f;
}

void initKoopaStateEndDemoStatics()
{
    (s32&)sKoopaStateEndDemoNrvFlinchBack = (s32)data_003C253C;
    (s32&)sKoopaStateEndDemoNrvDash = (s32)data_003C254C;
    (s32&)sKoopaStateEndDemoNrvSwitchOn = (s32)data_003C255C;
    (s32&)sKoopaStateEndDemoNrvBlowDamage = (s32)data_003C256C;
    (s32&)sKoopaStateEndDemoNrvWaitDemoEnd = (s32)data_003C257C;
}

void initKoopaStateFireLongStatics()
{
    (s32&)sKoopaStateFireLongNrvStart = (s32)data_003C267C;
    (s32&)sKoopaStateFireLongNrvFire = (s32)data_003C268C;
    sFireLongMouthOffset.x = 0.0f;
    sFireLongMouthOffset.y = -60.0f;
    sFireLongMouthOffset.z = 100.0f;
    sFireLongPlayerOffset.x = 0.0f;
    sFireLongPlayerOffset.y = 120.0f;
    sFireLongPlayerOffset.z = 0.0f;
}

void initButtonCursorStatics()
{
    (s32&)sButtonCursorNrvAppear = (s32)data_003B97E0;
    (s32&)sButtonCursorNrvWait = (s32)data_003B97F0;
    (s32&)sButtonCursorNrvPush = (s32)data_003B9800;
    (s32&)sButtonCursorNrvEnd = (s32)data_003B9810;
}

void initItemStockDirectorStatics()
{
    (s32&)sItemStockDirectorNrvWait = (s32)data_003ADF14;
    (s32&)sItemStockDirectorNrvStock = (s32)data_003ADF24;
    (s32&)sItemStockDirectorNrvStockIntroduce = (s32)data_003ADF34;
    (s32&)sItemStockDirectorNrvStockEnd = (s32)data_003ADF44;
    (s32&)sItemStockDirectorNrvStockEndIntroduce = (s32)data_003ADF54;
    (s32&)sItemStockDirectorNrvIntroduceWait = (s32)data_003ADF64;
    (s32&)sItemStockDirectorNrvIntroduce = (s32)data_003ADF74;
    (s32&)sItemStockDirectorNrvConfirm = (s32)data_003ADF84;
    (s32&)sItemStockDirectorNrvStartWarp = (s32)data_003ADF94;
    sItemStockTransEnd.x = 20.0f;
    sItemStockTransEnd.y = -130.0f;
    sItemStockTransEnd.z = 10.0f;
    sItemStockTransMiddle.x = 80.0f;
    sItemStockTransMiddle.y = 60.0f;
    sItemStockTransMiddle.z = 5.0f;
}

void initProductStateEndingStatics()
{
    s32 mainPriority = sMainThreadPriority;
    sProductStateEndingThreadPriorities[0] = mainPriority;
    sProductStateEndingThreadPriorities[2] = mainPriority + 1;
    sProductStateEndingThreadPriorities[1] = mainPriority - 1;
    sProductStateEndingThreadPriorities[4] = mainPriority + 2;
    sProductStateEndingThreadPriorities[3] = mainPriority + 1;
    sProductStateEndingThreadPriorities[5] = mainPriority + 2;
    sProductStateEndingThreadPriorities[6] = mainPriority + 3;
    (s32&)sProductStateEndingNrvLoadEndRoll = (s32)data_003AE338;
    (s32&)sProductStateEndingNrvPlayEndRoll = (s32)data_003AE348;
    (s32&)sProductStateEndingNrvDestroyEndRoll = (s32)data_003AE358;
    (s32&)sProductStateEndingNrvLoadLetter = (s32)data_003AE368;
    (s32&)sProductStateEndingNrvPlayLetter = (s32)data_003AE378;
    (s32&)sProductStateEndingNrvDestroyLetter = (s32)data_003AE388;
    (s32&)sProductStateEndingNrvSave = (s32)data_003AE398;
}

void initEnemyStateJumpOutStatics()
{
    (s32&)sEnemyStateJumpOutNrvStart = (s32)data_003C0E90;
    (s32&)sEnemyStateJumpOutNrvLoop = (s32)data_003C0EA0;
    (s32&)sEnemyStateJumpOutNrvEnd = (s32)data_003C0EB0;
}

void initRailMoveMovementStatics()
{
    (s32&)sRailMoveMovementNrvMove = (s32)data_003C0198;
}

void initLookupTablesStatics()
{
    sDepthScaleCommand = 0xBF0000;
    constructArray((void*)sSentLookupTables, (void*)&func_0010CAA4, 4, 0x18);
    data_003F1490 = 0xF0111;
    data_003F1498 = 0xF0110;
    data_003F14A0 = (s32)(s32)0x803F0112;
}

void initTypeInfo_0038AB2C()
{
    sTypeInfo_003F072C.mParent = &sTypeInfo_003EF6C8;
}

void initAudioPlayerStatics()
{
    new ((void*)&sAudioPlayerName) sead::SafeString("AudioPlayer");
    __aeabi_atexit();
}

void initAudioSystemStatics()
{
    new ((void*)&sAudioSystemName) sead::SafeString("AudioSystem");
    __aeabi_atexit();
}

// Two numbers, 6 and 8, that nothing uses.
void func_0038ABE8()
{
    data_003F0998 = 6;
    data_003F099C = 8;
}

// Three classes of one file: the children of the interface of 0038A2D4, of CameraProjectionUpdater and of CameraViewUpdater. Nothing asks for them.
void initTypeInfos_0038AC00()
{
    sTypeInfo_003EF194.mParent = &sTypeInfo_003EF6C8;
    sTypeInfo_003EF198.mParent = &sCameraProjectionUpdaterTypeInfo;
    sTypeInfo_003EF19C.mParent = &sCameraViewUpdaterTypeInfo;
}

void initBoundRenderBufferStatics()
{
    new ((void*)&sBoundRenderBuffer) nn::gr::RenderBuffer();
}

void initSound3DManagerStatics()
{
    new ((void*)&sDefaultSound3DEngine) nw::snd::Sound3DEngine();
    __aeabi_atexit();
}

void initBlockQuestionFlyingStatics()
{
    (s32&)sBlockQuestionFlyingNrvStandBy = (s32)data_003BD110;
    (s32&)sBlockQuestionFlyingNrvAppear = (s32)data_003BD120;
    (s32&)sBlockQuestionFlyingNrvWait = (s32)data_003BD130;
    (s32&)sBlockQuestionFlyingNrvMove = (s32)data_003BD140;
    (s32&)sBlockQuestionFlyingNrvAppearItem = (s32)data_003BD150;
    (s32&)sBlockQuestionFlyingNrvEnd = (s32)data_003BD160;
}

void initCandlestandObserverStatics()
{
    (s32&)sCandlestandObserverNrvWait = (s32)data_003BD3D0;
    (s32&)sCandlestandObserverNrvComplete = (s32)data_003BD3E0;
}

void func_0038ABBC(s32 a0)
{
    cInvalidPointer.x = -3.40282347e38f;
    cInvalidPointer.y = -3.40282347e38f;
    cInvalidPointerInt[0] = (s32)(s32)0x80000000;
    cInvalidPointerInt[1] = (s32)(s32)0x80000000;
}
