#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class BlockNoteSuperNrvBindWait;
class BlockStateItemNrvKill;
class CoinRedStarterNrvGet;
class CoinRedStarterNrvSuccess;
class CoinRedStarterNrvTimer;
class CourseSelectBGNrvBestTime;
class CourseSelectBGNrvWait;
class DemoActorNrvWait;
class DokanWorldWarpNrvEnter;
class DokanWorldWarpNrvMoveToCenter;
class FileSelectMenuNrvBack;
class FileSelectMenuNrvCancelCopy;
class FileSelectMenuNrvCloseHead;
class FileSelectMenuNrvConfirm;
class FileSelectMenuNrvDecideCreatedFile;
class FileSelectMenuNrvDecideFile;
class FileSelectMenuNrvDecideNewFile;
class FileSelectMenuNrvDelay;
class FileSelectMenuNrvDeleteFile;
class FileSelectMenuNrvFileInfo;
class FileSelectMenuNrvMessageWindow;
class FileSelectMenuNrvOpenFileInfo;
class FileSelectMenuNrvRenewFile;
class FileSelectMenuNrvSaveMii;
class FileSelectMenuNrvSaveNewFile;
class FileSelectMenuNrvSelectCopyDst;
class FileSelectMenuNrvSelectFile;
class FileSelectMenuNrvSelectMii;
class FileSelectMenuNrvSelectMiiNewFile;
class FileSelectMenuNrvWaitDecidedButton;
class GeneratorEnemyNrvBreak;
class GeneratorEnemyNrvRelease;
class GeneratorEnemyNrvReleaseSign;
class ItemStateFallLeafNrvLand;
class ItemStateOnGroundNrvLandOnParts;
class ItemStateOnGroundNrvWait;
class ItemStateOnGroundNrvWaitOnParts;
class KoopaDoorLastNrvEnd;
class KoopaDoorLastNrvEnter;
class KoopaDoorLastNrvWait;
class KoopaStateFallNrvLand;
class KoopaStateFireNrvFire;
class KoopaStateJumpNrvJump;
class KoopaStateJumpNrvLand;
class LiftGeyserStepNrvStandBy;
class NeedleBarCoreNrvRotate;
namespace NrvTrickHintPanel { class TrickHintPanelNrvOn; }
class PeachForTitleNrvReaction;
class PhotoAlbumMenuNrvBackEnd;
class PropellerBlockNrvBlow;
class RailDotDrawerNrvWait;
class RotateMapPartsNrvStandBy;
class SlideMapPartsNrvStandBy;
class SnowCoverGrassNrvBreak;
class SnowCoverGrassNrvThaw;
class SnowCoverNrvThaw;
class StaffRollNameNrvAppear;
class StaffRollNameNrvWait;
class TelescopeArrowNrvWait;
class TrampleSwitchNrvOnWait;
class TrampleSwitchNrvReaction;
class WarpAreaPointNrvBindWait;
class WarpAreaPointNrvCloseWipe;
class WarpAreaPointNrvFall;
class WarpAreaPointNrvFallStart;
class WarpAreaPointNrvLand;
class WaterFlowCubeNrvWait;
class WindowConfirmNrvWait;
class WindowMessageNrvEnd;
class WindowMessageNrvPageIn;
class WindowMessageNrvPageOut;
class WobbleMapPartsNrvWait;
namespace al { class FogParam; }
namespace al { class LayoutAppearWaitNrvEnd; }
namespace al { class LayoutAppearWaitNrvWait; }
namespace al { class SeUpdaterHold; }
namespace al { class SeUpdaterHoldNoPause; }
namespace al { class SeUpdaterOneShot; }
namespace alNerveFunction { class NerveActionCollector; }

void initItemStateOnGroundStatics(); // 00385CD4
void initItemStateFallLeafStatics(); // 00385D1C
void initJumpFlipBoardStatics(); // 00385D44
void initKoopaDoorLastStatics(); // 00385D6C
void initKoopaPartsStatics(); // 00385DB4
void initNeedleBarCoreStatics(); // 00385E50
void initPeachForTitleStatics(); // 00385E78
void initRailDotDrawerStatics(); // 00385ED0
void initSlideMapPartsStatics(); // 00385EE8
void initStaffRollNameStatics(); // 00385F5C
void initStreetPassObjStatics(); // 00385FA8
void initSwingMapPartsStatics(); // 00385FFC
void initTrampleSwitchStatics(); // 00386024
void initWarpAreaPointStatics(); // 0038605C
void initWaterFlowCubeStatics(); // 00386110
void initWheelMapPartsStatics(); // 00386128
void initWindowConfirmStatics(); // 00386154
void initWindowMessageStatics(); // 0038619C
void initFogDirectorStatics(); // 00386204
void initLayoutAppearWaitStatics(); // 00386258
void initCameraSessionStatics(); // 003862A0
void initSceneNodeTypeInfo(); // 003862B4
void initHidSessionStatics(); // 003862CC
void initTypeInfo_003862E0(); // 003862E0
void initMicSessionStatics(); // 003862F8
void initNdmSessionStatics(); // 0038630C
void initWaveSoundTypeInfo(); // 00386320
void initBlockBrickItemStatics(); // 00386338
void initBlockStateItemStatics(); // 00386350
void initBlockNoteSuperStatics(); // 003863A8
void initBlockStateNoteStatics(); // 0038644C
void initCoinRedStarterStatics(); // 00386494
void initCourseSelectBGStatics(); // 003864EC
void initDemoActorStatics(); // 00386534
void initDokanWorldWarpStatics(); // 0038654C
void initFileSelectMenuStatics(); // 00386594
void initGeneratorEnemyStatics(); // 003866FC
void initKoopaStateDashStatics(); // 00386744
void initKoopaStateFallStatics(); // 0038675C
void initKoopaStateFireStatics(); // 00386784
void initKoopaStateJumpStatics(); // 003867AC
void initKoopaStateTurnJumpStatics(); // 003867E4
void initLiftGeyserStepStatics(); // 003867FC
void initPhotoAlbumMenuStatics(); // 003868A0
void initPlayerFireBallStatics(); // 003868F8
void initPlayerModelStatics(); // 0038698C
void initPropellerBlockStatics(); // 003869D0
void initRotateMapPartsStatics(); // 00386A54
void initSeesawMapPartsStatics(); // 00386A98
void initSnowCoverStatics(); // 00386AC4
void initSnowCoverGrassStatics(); // 00386AFC
void initStartEventBattleShipStatics(); // 00386B34
void initTelescopeArrowStatics(); // 00386B7C
void initTitleSecondLoaderStatics(); // 00386B94
void initTrickHintPanelStatics(); // 00386BD4
void initWindowIntervalStatics(); // 00386C1C
void initWobbleMapPartsStatics(); // 00386C54
void initSeUpdaterStatics(); // 00386C6C
void initSleepHandlerStatics(); // 00386CE4
void initUnusedHeapStatics(); // 00386D30

extern al::SeUpdaterOneShot sSeUpdaterOneShot;
extern al::SeUpdaterHold sSeUpdaterHold;
extern al::SeUpdaterHoldNoPause sSeUpdaterHoldNoPause;
extern s32 sTitleSecondLoaderThreadPriorities[7];
extern WindowConfirmNrvWait sWindowConfirmNrvWait;
extern WindowMessageNrvEnd sWindowMessageNrvEnd;
extern WindowMessageNrvPageOut sWindowMessageNrvPageOut;
extern WindowMessageNrvPageIn sWindowMessageNrvPageIn;
extern KoopaDoorLastNrvWait sKoopaDoorLastNrvWait;
extern KoopaDoorLastNrvEnter sKoopaDoorLastNrvEnter;
extern KoopaDoorLastNrvEnd sKoopaDoorLastNrvEnd;
extern DokanWorldWarpNrvMoveToCenter sDokanWorldWarpNrvMoveToCenter;
extern DokanWorldWarpNrvEnter sDokanWorldWarpNrvEnter;
extern CourseSelectBGNrvWait sCourseSelectBGNrvWait;
extern CourseSelectBGNrvBestTime sCourseSelectBGNrvBestTime;
extern FileSelectMenuNrvSelectFile sFileSelectMenuNrvSelectFile;
extern FileSelectMenuNrvSelectCopyDst sFileSelectMenuNrvSelectCopyDst;
extern FileSelectMenuNrvDecideFile sFileSelectMenuNrvDecideFile;
extern FileSelectMenuNrvDecideCreatedFile sFileSelectMenuNrvDecideCreatedFile;
extern FileSelectMenuNrvBack sFileSelectMenuNrvBack;
extern FileSelectMenuNrvCancelCopy sFileSelectMenuNrvCancelCopy;
extern FileSelectMenuNrvOpenFileInfo sFileSelectMenuNrvOpenFileInfo;
extern FileSelectMenuNrvFileInfo sFileSelectMenuNrvFileInfo;
extern FileSelectMenuNrvDecideNewFile sFileSelectMenuNrvDecideNewFile;
extern FileSelectMenuNrvSelectMii sFileSelectMenuNrvSelectMii;
extern FileSelectMenuNrvSelectMiiNewFile sFileSelectMenuNrvSelectMiiNewFile;
extern FileSelectMenuNrvConfirm sFileSelectMenuNrvConfirm;
extern FileSelectMenuNrvMessageWindow sFileSelectMenuNrvMessageWindow;
extern FileSelectMenuNrvCloseHead sFileSelectMenuNrvCloseHead;
extern FileSelectMenuNrvDeleteFile sFileSelectMenuNrvDeleteFile;
extern FileSelectMenuNrvRenewFile sFileSelectMenuNrvRenewFile;
extern FileSelectMenuNrvSaveNewFile sFileSelectMenuNrvSaveNewFile;
extern FileSelectMenuNrvSaveMii sFileSelectMenuNrvSaveMii;
extern FileSelectMenuNrvDelay sFileSelectMenuNrvDelay;
extern FileSelectMenuNrvWaitDecidedButton sFileSelectMenuNrvWaitDecidedButton;
extern PhotoAlbumMenuNrvBackEnd sPhotoAlbumMenuNrvBackEnd;
extern al::LayoutAppearWaitNrvWait sLayoutAppearWaitNrvWait;
extern al::LayoutAppearWaitNrvEnd sLayoutAppearWaitNrvEnd;
extern DemoActorNrvWait sDemoActorNrvWait;
extern ItemStateOnGroundNrvWait sItemStateOnGroundNrvWait;
extern ItemStateOnGroundNrvLandOnParts sItemStateOnGroundNrvLandOnParts;
extern ItemStateOnGroundNrvWaitOnParts sItemStateOnGroundNrvWaitOnParts;
extern ItemStateFallLeafNrvLand sItemStateFallLeafNrvLand;
extern BlockNoteSuperNrvBindWait sBlockNoteSuperNrvBindWait;
extern CoinRedStarterNrvGet sCoinRedStarterNrvGet;
extern CoinRedStarterNrvTimer sCoinRedStarterNrvTimer;
extern CoinRedStarterNrvSuccess sCoinRedStarterNrvSuccess;
extern GeneratorEnemyNrvReleaseSign sGeneratorEnemyNrvReleaseSign;
extern GeneratorEnemyNrvRelease sGeneratorEnemyNrvRelease;
extern GeneratorEnemyNrvBreak sGeneratorEnemyNrvBreak;
extern LiftGeyserStepNrvStandBy sLiftGeyserStepNrvStandBy;
extern NeedleBarCoreNrvRotate sNeedleBarCoreNrvRotate;
extern PropellerBlockNrvBlow sPropellerBlockNrvBlow;
extern RailDotDrawerNrvWait sRailDotDrawerNrvWait;
extern RotateMapPartsNrvStandBy sRotateMapPartsNrvStandBy;
extern SlideMapPartsNrvStandBy sSlideMapPartsNrvStandBy;
extern TrampleSwitchNrvReaction sTrampleSwitchNrvReaction;
extern TrampleSwitchNrvOnWait sTrampleSwitchNrvOnWait;
extern NrvTrickHintPanel::TrickHintPanelNrvOn sTrickHintPanelNrvOn;
extern WarpAreaPointNrvCloseWipe sWarpAreaPointNrvCloseWipe;
extern WarpAreaPointNrvBindWait sWarpAreaPointNrvBindWait;
extern WarpAreaPointNrvFallStart sWarpAreaPointNrvFallStart;
extern WarpAreaPointNrvFall sWarpAreaPointNrvFall;
extern WarpAreaPointNrvLand sWarpAreaPointNrvLand;
extern WaterFlowCubeNrvWait sWaterFlowCubeNrvWait;
extern WobbleMapPartsNrvWait sWobbleMapPartsNrvWait;
extern PeachForTitleNrvReaction sPeachForTitleNrvReaction;
extern BlockStateItemNrvKill sBlockStateItemNrvKill;
extern SnowCoverNrvThaw sSnowCoverNrvThaw;
extern SnowCoverGrassNrvThaw sSnowCoverGrassNrvThaw;
extern SnowCoverGrassNrvBreak sSnowCoverGrassNrvBreak;
extern StaffRollNameNrvAppear sStaffRollNameNrvAppear;
extern StaffRollNameNrvWait sStaffRollNameNrvWait;
extern TelescopeArrowNrvWait sTelescopeArrowNrvWait;
extern KoopaStateFireNrvFire sKoopaStateFireNrvFire;
extern KoopaStateJumpNrvJump sKoopaStateJumpNrvJump;
extern KoopaStateJumpNrvLand sKoopaStateJumpNrvLand;
extern KoopaStateFallNrvLand sKoopaStateFallNrvLand;
extern sead::Vector3f sFireBallBoundUpDir;
extern al::FogParam sDefaultFogParam;
extern alNerveFunction::NerveActionCollector sLiftGeyserStepNerveActionCollector;
extern sead::Vector3f sPropellerBlockShadowRateOnGround;
extern sead::Vector3f sPropellerBlockShadowRateInAir;
extern alNerveFunction::NerveActionCollector sRotateMapPartsNerveActionCollector;
extern alNerveFunction::NerveActionCollector sSeesawMapPartsNerveActionCollector;
extern alNerveFunction::NerveActionCollector sSlideMapPartsNerveActionCollector;
extern sead::Vector3f sStreetPassCoinPositions[4];
extern alNerveFunction::NerveActionCollector sWheelMapPartsNerveActionCollector;
extern sead::Vector3f sKoopaBeamOffset;
extern sead::Vector3f sKoopaHitCheckOffset;
extern f32 data_0042FFF8;
extern f32 data_00430004;
