#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class BarrelNrvFallFirst;
class BarrelNrvWait;
class CoinChargerNrvAdd;
class CoinChargerNrvWait;
class CoinCollectNrvStop;
class CountUpCoinNrvCountUp;
class CountUpCoinNrvDelay;
class CourseClearNrvWait;
class DemoStarterNrvPlay;
class DemoStarterNrvWipe;
class DossunTraceNrvAppear;
class GhostPlayerNrvAppear;
class GhostPlayerNrvDisappear;
class GuideView3DNrvAppear;
class GuideView3DNrvEnd;
class GuideView3DNrvInvalid;
class KinokoOneUpNrvLand;
class KinokoOneUpNrvMove;
class KinokoOneUpNrvPopUpFront;
class KinokoOneUpNrvWait;
class KinokoOneUpNrvWaitFreeze;
class KinokoSuperNrvLand;
class KinokoSuperNrvMove;
class KinokoSuperNrvPopUpFront;
class KinokoSuperNrvWait;
class KoopaPillarNrvBreak;
namespace NrvGhostPlayer { class GhostPlayerNrvNrv5; }
namespace NrvRailDotEnd { class RailDotEndNrvWait; }
class PackunFireNrvAttack;
class PackunFireNrvAttackSign;
class PackunFireNrvTurn;
class PataKuriboNrvTurn;
class PhotoAlbumNrvAppear;
class PhotoAlbumNrvOpen;
class PhotoAlbumNrvReaction;
class PhotoAlbumNrvTrampled;
class PresentBoxNrvOpen;
class RailDrawerNrvWait;
class RestartObjNrvGet;
class RestartObjNrvShake;
class RestartObjNrvShakeBefore;
class SokutenGridPos;
class SpikeStickNrvMoveFront;
class SpikeStickNrvWaitFront;
class StageSceneNrvDemo;
class StageSceneNrvGoBackCourseSelect;
class StageSceneNrvGoBackTitle;
class StageSceneNrvGoal;
class StageSceneNrvItemStock;
class StageSceneNrvKoopaLastDoor;
class StageSceneNrvMiss;
class StageSceneNrvPause;
class StageSceneNrvPlayerDemo;
class StageSceneNrvStop;
class StageSceneNrvTimeUp;
class StageSceneNrvWorldWarp;
class SwingSpikeNrvBreak;
class SwingSpikeNrvWaitSwitch;
class TimerClockNrvWait;
class TitleMenuNrvBegin;
class TitleMenuNrvStart;
class TitleSceneNrvDemoEndClose;
class TitleSceneNrvDemoEndOpen;
class TitleSceneNrvStreetPassConfig;
class TitleSceneNrvTimeOut;
class TitleSceneNrvTitleEnd;
class TitleSceneNrvTitleMenu;
class WarpPorterNrvWarp;
class WindowSaveNrvWait;
class WooGanSandNrvDisappear;
namespace alNerveFunction { class NerveActionCollector; }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }
namespace sead { class Matrix44f; }
namespace sead { class Vector4f; }

void initPackunFireStatics(); // 0038282C
void initPaneMovementShakeStatics(); // 003828B8
void initPaneMovementSquashStatics(); // 003828D0
void initPataKuriboStatics(); // 003828E8
void initPatanBoardStatics(); // 00382940
void initPhotoAlbumStatics(); // 00382998
void initPlayerUtilStatics(); // 00382A00
void initPresentBoxStatics(); // 00382A40
void initRailDotEndStatics(); // 00382A8C
void initRailDrawerStatics(); // 00382AA4
void initRestartObjStatics(); // 00382ABC
void initSpikeStickStatics(); // 00382B34
void initStageSceneStatics(); // 00382C0C
void initSwingSpikeStatics(); // 00382E00
void initTeresaRailStatics(); // 00382E38
void initTimerClockStatics(); // 00382EA0
void initTitleSceneStatics(); // 00382EB8
void initTitleMenuStatics(); // 00382F80
void initTrampolineStatics(); // 00383008
void initUpperBlockStatics(); // 00383040
void initWanwanRootStatics(); // 00383068
void initWarpPorterStatics(); // 00383090
void initWindowSaveStatics(); // 0038315C
void initWooGanSandStatics(); // 00383194
void initColliderStatics(); // 0038326C
void initDirectoryEntriesStatics(); // 00383290
void initAppletStatics(); // 003832CC
void initAptSessionStatics(); // 003833F4
void initCecSystemSessionStatics(); // 00383408
void initCameraTypeInfo(); // 0038341C
void initWindowTypeInfo(); // 00383434
void func_0038344C(); // 0038344C
void initEndianStatics(); // 0038347C
void initMatrixStatics(); // 003834C0
void initStreamFormats(); // 0038382C
void initVectorStatics(); // 00383868
void initDspInterfaceStatics(); // 00383DF8
void initializeStaticThreadPriorities(); // 00383E38
void initBombHeiTailStatics(); // 00383E78
void initCandlestandStatics(); // 00383F30
void initChangeCoverStatics(); // 00383F58
void initCoinChargerStatics(); // 00383F90
void initCoinCollectStatics(); // 00383FD8
void initCountUpCoinStatics(); // 00384040
void initGameCountUpStatics(); // 00384078
void initCounterCoinStatics(); // 00384090
void initCourseClearStatics(); // 003840D8
void initDemoStarterStatics(); // 00384100
void initDossunTraceStatics(); // 00384148
void initGhostPlayerStatics(); // 00384160
void initGuideView3DStatics(); // 003841B8
void initKinokoOneUpStatics(); // 00384210
void initKinokoSuperStatics(); // 00384298
void initBarrelStatics(); // 00384320
void initKoopaPillarStatics(); // 003843B8
void initKoopaSwitchStatics(); // 003843F0
void initKuriboTowerStatics(); // 00384448
void initMarinePlantStatics(); // 0038447C
void initNeedleBlockStatics(); // 003844C4
void initNeedleFloorStatics(); // 003844FC

extern s32 sRetryIntervalLow;
extern s32 sRetryIntervalHigh;
extern WindowSaveNrvWait sWindowSaveNrvWait;
extern nw::ut::internal::RuntimeTypeInfo sWindowTypeInfo;
extern GhostPlayerNrvAppear sGhostPlayerNrvAppear;
extern GhostPlayerNrvDisappear sGhostPlayerNrvDisappear;
extern NrvGhostPlayer::GhostPlayerNrvNrv5 sGhostPlayerNrvNrv5;
extern CoinChargerNrvWait sCoinChargerNrvWait;
extern CoinChargerNrvAdd sCoinChargerNrvAdd;
extern CoinCollectNrvStop sCoinCollectNrvStop;
extern CountUpCoinNrvDelay sCountUpCoinNrvDelay;
extern CountUpCoinNrvCountUp sCountUpCoinNrvCountUp;
extern StageSceneNrvStop sStageSceneNrvStop;
extern StageSceneNrvPlayerDemo sStageSceneNrvPlayerDemo;
extern StageSceneNrvDemo sStageSceneNrvDemo;
extern StageSceneNrvPause sStageSceneNrvPause;
extern StageSceneNrvItemStock sStageSceneNrvItemStock;
extern StageSceneNrvGoal sStageSceneNrvGoal;
extern StageSceneNrvWorldWarp sStageSceneNrvWorldWarp;
extern StageSceneNrvKoopaLastDoor sStageSceneNrvKoopaLastDoor;
extern StageSceneNrvTimeUp sStageSceneNrvTimeUp;
extern StageSceneNrvMiss sStageSceneNrvMiss;
extern StageSceneNrvGoBackCourseSelect sStageSceneNrvGoBackCourseSelect;
extern StageSceneNrvGoBackTitle sStageSceneNrvGoBackTitle;
extern TitleSceneNrvStreetPassConfig sTitleSceneNrvStreetPassConfig;
extern TitleSceneNrvTitleMenu sTitleSceneNrvTitleMenu;
extern TitleSceneNrvDemoEndClose sTitleSceneNrvDemoEndClose;
extern TitleSceneNrvDemoEndOpen sTitleSceneNrvDemoEndOpen;
extern TitleSceneNrvTitleEnd sTitleSceneNrvTitleEnd;
extern TitleSceneNrvTimeOut sTitleSceneNrvTimeOut;
extern GuideView3DNrvInvalid sGuideView3DNrvInvalid;
extern GuideView3DNrvAppear sGuideView3DNrvAppear;
extern GuideView3DNrvEnd sGuideView3DNrvEnd;
extern KinokoOneUpNrvWait sKinokoOneUpNrvWait;
extern KinokoOneUpNrvWaitFreeze sKinokoOneUpNrvWaitFreeze;
extern KinokoOneUpNrvLand sKinokoOneUpNrvLand;
extern KinokoOneUpNrvPopUpFront sKinokoOneUpNrvPopUpFront;
extern KinokoOneUpNrvMove sKinokoOneUpNrvMove;
extern KinokoSuperNrvWait sKinokoSuperNrvWait;
extern KinokoSuperNrvLand sKinokoSuperNrvLand;
extern KinokoSuperNrvPopUpFront sKinokoSuperNrvPopUpFront;
extern KinokoSuperNrvMove sKinokoSuperNrvMove;
extern PhotoAlbumNrvAppear sPhotoAlbumNrvAppear;
extern PhotoAlbumNrvReaction sPhotoAlbumNrvReaction;
extern PhotoAlbumNrvTrampled sPhotoAlbumNrvTrampled;
extern PhotoAlbumNrvOpen sPhotoAlbumNrvOpen;
extern CourseClearNrvWait sCourseClearNrvWait;
extern TitleMenuNrvStart sTitleMenuNrvStart;
extern TitleMenuNrvBegin sTitleMenuNrvBegin;
extern DemoStarterNrvPlay sDemoStarterNrvPlay;
extern DemoStarterNrvWipe sDemoStarterNrvWipe;
extern PackunFireNrvTurn sPackunFireNrvTurn;
extern PackunFireNrvAttackSign sPackunFireNrvAttackSign;
extern PackunFireNrvAttack sPackunFireNrvAttack;
extern PataKuriboNrvTurn sPataKuriboNrvTurn;
extern WooGanSandNrvDisappear sWooGanSandNrvDisappear;
extern KoopaPillarNrvBreak sKoopaPillarNrvBreak;
extern PresentBoxNrvOpen sPresentBoxNrvOpen;
extern RestartObjNrvShakeBefore sRestartObjNrvShakeBefore;
extern RestartObjNrvGet sRestartObjNrvGet;
extern RestartObjNrvShake sRestartObjNrvShake;
extern SpikeStickNrvMoveFront sSpikeStickNrvMoveFront;
extern SpikeStickNrvWaitFront sSpikeStickNrvWaitFront;
extern SwingSpikeNrvWaitSwitch sSwingSpikeNrvWaitSwitch;
extern SwingSpikeNrvBreak sSwingSpikeNrvBreak;
extern TimerClockNrvWait sTimerClockNrvWait;
extern WarpPorterNrvWarp sWarpPorterNrvWarp;
extern DossunTraceNrvAppear sDossunTraceNrvAppear;
extern NrvRailDotEnd::RailDotEndNrvWait sRailDotEndNrvWait;
extern RailDrawerNrvWait sRailDrawerNrvWait;
extern BarrelNrvWait sBarrelNrvWait;
extern BarrelNrvFallFirst sBarrelNrvFallFirst;
extern SokutenGridPos sSokutenGridPosZero;
extern sead::Vector3f sShadowSizeRateOnGround;
extern sead::Vector3f sBombHeiTailCoinOffset;
extern sead::Vector3f sPackunFireHeadOffset;
extern sead::Vector3f sPresentBoxMiiIconOffset;
extern alNerveFunction::NerveActionCollector sSpikeStickNerveActionCollector;
extern sead::Vector3f sSpikeStickBodyEndOffset;
extern alNerveFunction::NerveActionCollector sBarrelNerveActionCollector;
extern sead::Vector3f sBarrelHoldRotateDegree;
extern s32 data_00430670;
extern s32 data_00430674;
extern s32 data_00430678;
extern sead::Vector4f sUnitW;
extern sead::Vector4f sDefaultUvSize;
extern sead::Vector4f sDefaultUvSource;
extern sead::Matrix44f sIdentityMatrix44;
