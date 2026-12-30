#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class BlockQuestionFlyingNrvStandBy;
class ButtonCursorNrvAppear;
class ButtonCursorNrvEnd;
class ButtonCursorNrvPush;
class CandlestandObserverNrvWait;
class CourseSelectPlayerNrvDemoExit;
class EnemyStateDownActionNrvDown;
class ItemStockDirectorNrvStock;
class ItemStockDirectorNrvStockEnd;
class ItemStockDirectorNrvStockIntroduce;
class MysteryBoxRuleObjNrvCountDown;
class MysteryBoxRuleObjNrvStartPuppet;
class MysteryBoxRuleObjNrvStreetPassExplain;
class MysteryBoxRuleObjNrvTimeUp;
class ProductStateEndingNrvPlayEndRoll;
class ProductStateStageNrvDestroy;
class ProductStateStageNrvEndClear;
class ProductStateStageNrvEndGameOver;
class ProductStateStageNrvEndGameOverEnd;
class ProductStateStageNrvEndGoBackCourseSelect;
class ProductStateStageNrvEndGoBackTitle;
class ProductStateStageNrvEndLastClear;
class ProductStateStageNrvEndWorldWarp;
class ProductStateStageNrvLoadKoopaLastDoor;
class ProductStateStageNrvLoadRetry;
class ProductStateStageNrvPlay;
class ProductStateTitleNrvDestroy;
class ProductStateTitleNrvEnd;
class ProductStateTitleNrvLoadFirst;
class ProductStateTitleNrvReload;
class ProductStateTitleNrvRemoveAllConfirmFirst;
class ProductStateTitleNrvRemoveAllConfirmSecond;
class ProductStateTitleNrvRemoveAllFormat;
class ProductStateTitleNrvRemoveAllResult;
class ProductStateTitleNrvRemoveAllWait;
class ProductStateTitleNrvTitle;
class ProductStateTitleNrvWipeOpen;
class ProductStateTitleNrvWipeOpenFirst;
class PukupukuGeneratorNrvWait;
class PunpunStateAttackNrvCatch;
class PunpunStateAttackNrvThrowNext;
class StaffRollNintendoNrvAppear;
class StaffRollNintendoNrvWait;
class SwingNeedleRollerNrvSwing;
class SwingNeedleRollerNrvWaitSwitch;
class WalkerStateAttackParam;
class WalkerStateWanderParam;
class WipeCurtainNrvClose;
class WipeCurtainNrvCloseResult;
class WipeCurtainNrvOpen;
class WipeCurtainNrvOpenResult;
namespace nn { namespace os { class CriticalSection; } }
namespace nw { namespace snd { class Sound3DEngine; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

void initCounterMiiStatics(); // 00389AC8
void initMysteryBoxRuleObjStatics(); // 00389AE0
void initPackunTraceStatics(); // 00389B48
void initPatanBoardStarterStatics(); // 00389B60
void initProductStateStageStatics(); // 00389BA8
void initProductStateTitleStatics(); // 00389CB0
void initPukupukuGeneratorStatics(); // 00389DC8
void initPunpunStateAttackStatics(); // 00389E00
void initEnemyStateDownActionStatics(); // 00389E78
void initStaffRollNintendoStatics(); // 00389E90
void initStartEventHurryUpStatics(); // 00389EC8
void initSwingNeedleRollerStatics(); // 00389F10
void initItemCountUpTimerStatics(); // 00389F38
void initWalkerStateAttackStatics(); // 00389F50
void initWalkerStateWanderStatics(); // 00389FFC
void initWipeCurtainStatics(); // 0038A0BC
void initActorPoseKeeperStatics(); // 0038A124
void initShadowVolumeQuadStatics(); // 0038A148
void initFsServerStatics(); // 0038A188
void initAnimEvaluatorTypeInfo(); // 0038A2A4
void initFragmentLightTypeInfo(); // 0038A2BC
void initTypeInfo_0038A2D4(); // 0038A2D4
void initParticleModelTypeInfo(); // 0038A2E8
void initParticleShapeTypeInfo(); // 0038A300
void func_0038A318(); // 0038A318
void initSkeletalModelTypeInfo(); // 0038A344
void initTransformNodeTypeInfo(); // 0038A35C
void initAudio3DMgrStatics(); // 0038A374
void initMasterSettingsStatics(); // 0038A3B0
void initSequenceSoundTypeInfo(); // 0038A3E4
void initWaveSoundFileStatics(); // 0038A3FC
void initKickStoneStateHoleStatics(); // 0038A420
void initAquariumSwimDebrisStatics(); // 0038A438
void initBlockStateRouletteStatics(); // 0038A450
void initCounterCollectCoinStatics(); // 0038A478
void initCourseSelectCourseStatics(); // 0038A4C0
void initCourseSelectLayoutStatics(); // 0038A55C
void initCourseSelectPlayerStatics(); // 0038A574
void initEnemyStateBlowDownStatics(); // 0038A60C
void initKoopaFireGeneratorStatics(); // 0038A6B8
void initKoopaStateDemoBlowDamageStatics(); // 0038A6F0
void initKoopaStateDemoBattleEndStatics(); // 0038A758
void initKoopaStateEndDemoStatics(); // 0038A7F0
void initKoopaStateFireLongStatics(); // 0038A848
void initButtonCursorStatics(); // 0038A8A8
void initItemStockDirectorStatics(); // 0038A8F0
void initProductStateEndingStatics(); // 0038A9CC
void initEnemyStateJumpOutStatics(); // 0038AA80
void initRailMoveMovementStatics(); // 0038AAB8
void initLookupTablesStatics(); // 0038AAD0
void initTypeInfo_0038AB2C(); // 0038AB2C
void initAudioPlayerStatics(); // 0038AB44
void initAudioSystemStatics(); // 0038AB80
void func_0038ABE8(); // 0038ABE8
void initTypeInfos_0038AC00(); // 0038AC00
void initBoundRenderBufferStatics(); // 0038AC38
void initSound3DManagerStatics(); // 0038AC44
void initBlockQuestionFlyingStatics(); // 0038AC6C
void initCandlestandObserverStatics(); // 0038ACD4
s32 func_0038ABBC(); // 0038ABBC

extern sead::Vector2f sShadowVolumeQuadSize;
extern nw::ut::internal::RuntimeTypeInfo sTypeInfo_003EF6C8;
extern ItemStockDirectorNrvStock sItemStockDirectorNrvStock;
extern ItemStockDirectorNrvStockIntroduce sItemStockDirectorNrvStockIntroduce;
extern ItemStockDirectorNrvStockEnd sItemStockDirectorNrvStockEnd;
extern ProductStateEndingNrvPlayEndRoll sProductStateEndingNrvPlayEndRoll;
extern ProductStateStageNrvLoadKoopaLastDoor sProductStateStageNrvLoadKoopaLastDoor;
extern ProductStateStageNrvPlay sProductStateStageNrvPlay;
extern ProductStateStageNrvDestroy sProductStateStageNrvDestroy;
extern ProductStateStageNrvLoadRetry sProductStateStageNrvLoadRetry;
extern ProductStateStageNrvEndClear sProductStateStageNrvEndClear;
extern ProductStateStageNrvEndGameOver sProductStateStageNrvEndGameOver;
extern ProductStateStageNrvEndGameOverEnd sProductStateStageNrvEndGameOverEnd;
extern ProductStateStageNrvEndGoBackCourseSelect sProductStateStageNrvEndGoBackCourseSelect;
extern ProductStateStageNrvEndGoBackTitle sProductStateStageNrvEndGoBackTitle;
extern ProductStateStageNrvEndLastClear sProductStateStageNrvEndLastClear;
extern ProductStateStageNrvEndWorldWarp sProductStateStageNrvEndWorldWarp;
extern ProductStateTitleNrvLoadFirst sProductStateTitleNrvLoadFirst;
extern ProductStateTitleNrvWipeOpen sProductStateTitleNrvWipeOpen;
extern ProductStateTitleNrvWipeOpenFirst sProductStateTitleNrvWipeOpenFirst;
extern ProductStateTitleNrvRemoveAllConfirmFirst sProductStateTitleNrvRemoveAllConfirmFirst;
extern ProductStateTitleNrvRemoveAllConfirmSecond sProductStateTitleNrvRemoveAllConfirmSecond;
extern ProductStateTitleNrvRemoveAllFormat sProductStateTitleNrvRemoveAllFormat;
extern ProductStateTitleNrvRemoveAllWait sProductStateTitleNrvRemoveAllWait;
extern ProductStateTitleNrvRemoveAllResult sProductStateTitleNrvRemoveAllResult;
extern ProductStateTitleNrvTitle sProductStateTitleNrvTitle;
extern ProductStateTitleNrvReload sProductStateTitleNrvReload;
extern ProductStateTitleNrvDestroy sProductStateTitleNrvDestroy;
extern ProductStateTitleNrvEnd sProductStateTitleNrvEnd;
extern s32 sTitleSceneInitPriority;
extern nw::ut::internal::RuntimeTypeInfo sAnimEvaluatorTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sModelTypeInfo;
extern WipeCurtainNrvClose sWipeCurtainNrvClose;
extern WipeCurtainNrvOpen sWipeCurtainNrvOpen;
extern WipeCurtainNrvCloseResult sWipeCurtainNrvCloseResult;
extern WipeCurtainNrvOpenResult sWipeCurtainNrvOpenResult;
extern nw::ut::internal::RuntimeTypeInfo sFragmentLightTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sParticleModelTypeInfo;
extern CourseSelectPlayerNrvDemoExit sCourseSelectPlayerNrvDemoExit;
extern MysteryBoxRuleObjNrvCountDown sMysteryBoxRuleObjNrvCountDown;
extern MysteryBoxRuleObjNrvTimeUp sMysteryBoxRuleObjNrvTimeUp;
extern MysteryBoxRuleObjNrvStartPuppet sMysteryBoxRuleObjNrvStartPuppet;
extern MysteryBoxRuleObjNrvStreetPassExplain sMysteryBoxRuleObjNrvStreetPassExplain;
extern nw::ut::internal::RuntimeTypeInfo sParticleShapeTypeInfo;
extern ButtonCursorNrvAppear sButtonCursorNrvAppear;
extern ButtonCursorNrvPush sButtonCursorNrvPush;
extern ButtonCursorNrvEnd sButtonCursorNrvEnd;
extern PukupukuGeneratorNrvWait sPukupukuGeneratorNrvWait;
extern BlockQuestionFlyingNrvStandBy sBlockQuestionFlyingNrvStandBy;
extern CandlestandObserverNrvWait sCandlestandObserverNrvWait;
extern SwingNeedleRollerNrvWaitSwitch sSwingNeedleRollerNrvWaitSwitch;
extern SwingNeedleRollerNrvSwing sSwingNeedleRollerNrvSwing;
extern StaffRollNintendoNrvAppear sStaffRollNintendoNrvAppear;
extern StaffRollNintendoNrvWait sStaffRollNintendoNrvWait;
extern EnemyStateDownActionNrvDown sEnemyStateDownActionNrvDown;
extern PunpunStateAttackNrvThrowNext sPunpunStateAttackNrvThrowNext;
extern PunpunStateAttackNrvCatch sPunpunStateAttackNrvCatch;
extern nn::os::CriticalSection sRomFsArchiveHeapLock;
extern s32 sRomFsArchiveHeapLockCount;
extern sead::Vector3f sShadowVolumeQuadCenter;
extern sead::Vector3f sItemStockTransEnd;
extern sead::Vector3f sItemStockTransMiddle;
extern nw::snd::Sound3DEngine sDefaultSound3DEngine;
extern WalkerStateAttackParam sWalkerStateAttackParamDefault;
extern WalkerStateWanderParam sWalkerStateWanderParamDefault;
