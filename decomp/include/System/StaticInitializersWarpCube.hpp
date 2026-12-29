#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class AssistItemNrvAppear;
class AssistItemNrvLeaf;
class AssistItemNrvPopUpAbove;
class BeatBlockNrvHide;
class BlindCloudNrvStandBy;
class BlockBrickNrvBreak;
class BlockBrickNrvPunch;
class BlockHelpNrvWait;
class BlockNoteNrvNote;
class ButtonBackNrvEnd;
class ButtonBackNrvWait;
class CameraMenuNrvRotateLeft;
class CameraMenuNrvRotateRight;
class CameraMenuNrvWait;
class ChildStepNrvWait;
class CoinPopUpNrvOnSpot;
class DemoSceneNrvPlay;
class DemoSceneNrvStart;
class DokanGuideNrvAppear;
class DokanGuideNrvEnd;
class DokanGuideNrvWait;
class FallStoneNrvFall;
class FallStoneNrvWait;
class FireFlowerNrvOnGround;
class FireFlowerNrvWait;
class GameOneUpNrvAppear;
class GameOneUpNrvWait;
class GameSystemNrvRun;
class GrassMikeNrvWait;
class HammerBrosNrvSwitchWait;
class HammerBrosNrvWait;
class KickStoneNrvBury;
class KickStoneNrvWait;
class KinopioTelescopeStateWaitFoundNrvFound;
class KoopaDoorNrvEnter;
class KoopaDoorNrvRestart;
class KoopaDoorNrvStartDemo;
class KoopaDoorNrvWait;
class KuriboTailNrvLand;
class LavaGeyserNrvAppearSign;
class LavaGeyserNrvDelay;
class LavaGeyserNrvDisappear;
class LavaGeyserNrvTopLava;
class LiftGeyserNrvEmit;
class LiftGeyserNrvEmitSign;
class LiftGeyserNrvFall;
class NeedleTrapNrvAttack;
class NeedleTrapNrvAttackEnd;
class NeedleTrapNrvWait;
namespace NrvAppearStep { class AppearStepNrvEnd; }
namespace NrvAppearStep { class AppearStepNrvWait; }
namespace NrvFlowerPot { class FlowerPotNrvWait; }
namespace NrvFugumannen { class FugumannenNrvMove2; }
class PackunInkNrvAttack;
class PackunInkNrvStandBy;
class PackunInkNrvWait;
class PaneMovementBoundNrvBound;
class PaneMovementSwingNrvSwing;
class PauseMenuNrvAppear;
class PauseMenuNrvConfirmCourseSelect;
class PauseMenuNrvConfirmTitle;
class PauseMenuNrvEnd;
class PauseMenuNrvEndCourseSelect;
class PauseMenuNrvEndTitle;
class SamboBodyNrvAppear;
class SamboBodyNrvLand;
class SamboHeadNrvAppear;
class SamboHeadNrvBrake;
class SamboHeadNrvFall;
class SamboHeadNrvLand;
class SpotlightNrvEnd;
class SuperLeafNrvAppearOnSpot;
class SuperLeafNrvPopUpAbove;
class SuperLeafNrvTakeOut;
class SuperStarNrvAppearOnSpot;
class SuperStarNrvAppearPopUpAbove;
class SuperStarNrvWait;
class TelescopeNrvBindStart;
class TelescopeNrvReaction;
class TelescopeNrvReactionTail;
class TelescopeNrvReactionTailEnd;
class TelescopeNrvStepOnto;
class TelescopeTargetNrvWait;
class TitleLogoNrvBegin;
class TitleLogoNrvEnd;
class TitleLogoNrvFileAppear;
class TitleLogoNrvFileWait;
class TitleLogoNrvWait;
class TogeMetboNrvAttackSign;
class TogeMetboNrvLand;
class TogeMetboNrvReactionFireBall;
class TogeMetboNrvSearch;
class TogeMetboNrvTurn;
class WalkerStateWanderParam;
class WarpDoorNrvBindStart;
class WarpDoorNrvIn;
class WarpDoorNrvOut;
class WarpDoorNrvWaitArrive;
class WarpDoorNrvWarp;
class WipeBookNrvClose;
class WipeBookNrvHide;
class WipeBookNrvNeverSet;
class WipeBookNrvOpen;
namespace al { class BgmLineNrvStartAfterStop; }
namespace al { class BgmLineNrvStartDelayed; }
namespace al { class BgmLineNrvStartPaused; }
namespace alNerveFunction { class NerveActionCollector; }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }
namespace sead { class Color4f; }

void initWarpCubeStatics(); // 00381150
void initWarpDoorStatics(); // 0038120C
void initWarpLiftStatics(); // 00381274
void initWipeBookStatics(); // 003812B8
void initPaneTypeInfo(); // 00381330
void initQuatStatics(); // 00381348
void func_003813B0(); // 003813B0
void initBeatBlockStatics(); // 003813E4
void initBlockHelpStatics(); // 0038142C
void initBlockNoteStatics(); // 00381444
void initChildStepStatics(); // 0038145C
void initCoinPopUpStatics(); // 00381474
void initDemoSceneStatics(); // 003814BC
void initFallStoneStatics(); // 003814E4
void initFlowerPotStatics(); // 0038150C
void initGrassMikeStatics(); // 00381524
void initKickKouraStatics(); // 0038154C
void initKickStoneStatics(); // 00381594
void initKoopaDoorStatics(); // 0038163C
void initKoopaFireStatics(); // 00381694
void initMagicBallStatics(); // 003816CC
void initMarioFlagStatics(); // 003816F4
void initGameOneUpStatics(); // 0038172C
void initPackunInkStatics(); // 00381754
void initPaneMovementBoundStatics(); // 00381804
void initPaneMovementSwingStatics(); // 0038181C
void initPauseMenuStatics(); // 00381834
void initSamboBodyStatics(); // 003818AC
void initSamboHeadStatics(); // 00381904
void initSpotlightStatics(); // 003819AC
void initSuperLeafStatics(); // 003819F4
void initSuperStarStatics(); // 00381A6C
void initSwingLiftStatics(); // 00381AC4
void initTelescopeStatics(); // 00381AEC
void initTitleLogoStatics(); // 00381BD4
void initTogeMetboStatics(); // 00381C3C
void initBgmLineStatics(); // 00381E78
void initLightTypeInfo(); // 00381ED0
void initModelTypeInfo(); // 00381EE8
void initVramBaseStatics(); // 00381F00
void initMainThreadStatics(); // 00381F24
void initializeStaticColors(); // 00381F84
void initAppearStepStatics(); // 00382114
void initAssistItemStatics(); // 0038215C
void initBlindCloudStatics(); // 003821B4
void initBlockBrickStatics(); // 00382228
void initButtonBackStatics(); // 00382260
void initCameraMenuStatics(); // 00382298
void initDokanGuideStatics(); // 003822D0
void initDossunTailStatics(); // 00382308
void initFireFlowerStatics(); // 003823A0
void initFugumannenStatics(); // 00382408
void initGameSystemStatics(); // 00382440
void initHammerBrosStatics(); // 00382494
void initPhotoWriterStatics(); // 0038254C
void initKillerTailStatics(); // 0038258C
void initKuriboTailStatics(); // 0038262C
void initLavaGeyserStatics(); // 003826F4
void initLiftGeyserStatics(); // 0038276C
void initNeedleTrapStatics(); // 003827C4

extern GameSystemNrvRun sGameSystemNrvRun;
extern s32 cFileLoadPriorityBoot;
extern s32 cFileLoadPriorityPlay;
extern s32 sPhotoWriterThreadPriority;
extern al::BgmLineNrvStartPaused sBgmLineNrvStartPaused;
extern al::BgmLineNrvStartDelayed sBgmLineNrvStartDelayed;
extern al::BgmLineNrvStartAfterStop sBgmLineNrvStartAfterStop;
extern nw::ut::internal::RuntimeTypeInfo sTransformNodeTypeInfo;
extern CoinPopUpNrvOnSpot sCoinPopUpNrvOnSpot;
extern DemoSceneNrvStart sDemoSceneNrvStart;
extern DemoSceneNrvPlay sDemoSceneNrvPlay;
extern SpotlightNrvEnd sSpotlightNrvEnd;
extern TitleLogoNrvWait sTitleLogoNrvWait;
extern TitleLogoNrvEnd sTitleLogoNrvEnd;
extern TitleLogoNrvFileAppear sTitleLogoNrvFileAppear;
extern TitleLogoNrvFileWait sTitleLogoNrvFileWait;
extern TitleLogoNrvBegin sTitleLogoNrvBegin;
extern WipeBookNrvHide sWipeBookNrvHide;
extern WipeBookNrvOpen sWipeBookNrvOpen;
extern WipeBookNrvClose sWipeBookNrvClose;
extern WipeBookNrvNeverSet sWipeBookNrvNeverSet;
extern AssistItemNrvAppear sAssistItemNrvAppear;
extern AssistItemNrvPopUpAbove sAssistItemNrvPopUpAbove;
extern AssistItemNrvLeaf sAssistItemNrvLeaf;
extern FireFlowerNrvWait sFireFlowerNrvWait;
extern FireFlowerNrvOnGround sFireFlowerNrvOnGround;
extern SuperLeafNrvAppearOnSpot sSuperLeafNrvAppearOnSpot;
extern SuperLeafNrvPopUpAbove sSuperLeafNrvPopUpAbove;
extern SuperLeafNrvTakeOut sSuperLeafNrvTakeOut;
extern SuperStarNrvWait sSuperStarNrvWait;
extern SuperStarNrvAppearOnSpot sSuperStarNrvAppearOnSpot;
extern SuperStarNrvAppearPopUpAbove sSuperStarNrvAppearPopUpAbove;
extern CameraMenuNrvWait sCameraMenuNrvWait;
extern CameraMenuNrvRotateLeft sCameraMenuNrvRotateLeft;
extern CameraMenuNrvRotateRight sCameraMenuNrvRotateRight;
extern GameOneUpNrvWait sGameOneUpNrvWait;
extern GameOneUpNrvAppear sGameOneUpNrvAppear;
extern PauseMenuNrvAppear sPauseMenuNrvAppear;
extern PauseMenuNrvConfirmCourseSelect sPauseMenuNrvConfirmCourseSelect;
extern PauseMenuNrvConfirmTitle sPauseMenuNrvConfirmTitle;
extern PauseMenuNrvEnd sPauseMenuNrvEnd;
extern PauseMenuNrvEndCourseSelect sPauseMenuNrvEndCourseSelect;
extern PauseMenuNrvEndTitle sPauseMenuNrvEndTitle;
extern ButtonBackNrvWait sButtonBackNrvWait;
extern ButtonBackNrvEnd sButtonBackNrvEnd;
extern DokanGuideNrvAppear sDokanGuideNrvAppear;
extern DokanGuideNrvWait sDokanGuideNrvWait;
extern DokanGuideNrvEnd sDokanGuideNrvEnd;
extern PaneMovementBoundNrvBound sPaneMovementBoundNrvBound;
extern PaneMovementSwingNrvSwing sPaneMovementSwingNrvSwing;
extern KoopaDoorNrvWait sKoopaDoorNrvWait;
extern KoopaDoorNrvEnter sKoopaDoorNrvEnter;
extern KoopaDoorNrvStartDemo sKoopaDoorNrvStartDemo;
extern KoopaDoorNrvRestart sKoopaDoorNrvRestart;
extern NrvFugumannen::FugumannenNrvMove2 sFugumannenNrvMove2;
extern HammerBrosNrvSwitchWait sHammerBrosNrvSwitchWait;
extern HammerBrosNrvWait sHammerBrosNrvWait;
extern KuriboTailNrvLand sKuriboTailNrvLand;
extern PackunInkNrvStandBy sPackunInkNrvStandBy;
extern PackunInkNrvWait sPackunInkNrvWait;
extern PackunInkNrvAttack sPackunInkNrvAttack;
extern SamboBodyNrvAppear sSamboBodyNrvAppear;
extern SamboBodyNrvLand sSamboBodyNrvLand;
extern SamboHeadNrvAppear sSamboHeadNrvAppear;
extern SamboHeadNrvBrake sSamboHeadNrvBrake;
extern SamboHeadNrvFall sSamboHeadNrvFall;
extern SamboHeadNrvLand sSamboHeadNrvLand;
extern TogeMetboNrvTurn sTogeMetboNrvTurn;
extern TogeMetboNrvSearch sTogeMetboNrvSearch;
extern TogeMetboNrvLand sTogeMetboNrvLand;
extern TogeMetboNrvAttackSign sTogeMetboNrvAttackSign;
extern TogeMetboNrvReactionFireBall sTogeMetboNrvReactionFireBall;
extern NrvAppearStep::AppearStepNrvWait sAppearStepNrvWait;
extern NrvAppearStep::AppearStepNrvEnd sAppearStepNrvEnd;
extern BeatBlockNrvHide sBeatBlockNrvHide;
extern BlindCloudNrvStandBy sBlindCloudNrvStandBy;
extern BlockBrickNrvPunch sBlockBrickNrvPunch;
extern BlockBrickNrvBreak sBlockBrickNrvBreak;
extern BlockHelpNrvWait sBlockHelpNrvWait;
extern BlockNoteNrvNote sBlockNoteNrvNote;
extern FallStoneNrvWait sFallStoneNrvWait;
extern FallStoneNrvFall sFallStoneNrvFall;
extern GrassMikeNrvWait sGrassMikeNrvWait;
extern KickStoneNrvBury sKickStoneNrvBury;
extern KickStoneNrvWait sKickStoneNrvWait;
extern LavaGeyserNrvDelay sLavaGeyserNrvDelay;
extern LavaGeyserNrvAppearSign sLavaGeyserNrvAppearSign;
extern LavaGeyserNrvTopLava sLavaGeyserNrvTopLava;
extern LavaGeyserNrvDisappear sLavaGeyserNrvDisappear;
extern LiftGeyserNrvEmitSign sLiftGeyserNrvEmitSign;
extern LiftGeyserNrvEmit sLiftGeyserNrvEmit;
extern LiftGeyserNrvFall sLiftGeyserNrvFall;
extern NeedleTrapNrvWait sNeedleTrapNrvWait;
extern NeedleTrapNrvAttack sNeedleTrapNrvAttack;
extern NeedleTrapNrvAttackEnd sNeedleTrapNrvAttackEnd;
extern TelescopeNrvBindStart sTelescopeNrvBindStart;
extern TelescopeNrvReaction sTelescopeNrvReaction;
extern TelescopeNrvReactionTail sTelescopeNrvReactionTail;
extern TelescopeNrvReactionTailEnd sTelescopeNrvReactionTailEnd;
extern TelescopeNrvStepOnto sTelescopeNrvStepOnto;
extern KinopioTelescopeStateWaitFoundNrvFound sKinopioTelescopeStateWaitFoundNrvFound;
extern TelescopeTargetNrvWait sTelescopeTargetNrvWait;
extern WarpDoorNrvBindStart sWarpDoorNrvBindStart;
extern WarpDoorNrvIn sWarpDoorNrvIn;
extern WarpDoorNrvWarp sWarpDoorNrvWarp;
extern WarpDoorNrvOut sWarpDoorNrvOut;
extern WarpDoorNrvWaitArrive sWarpDoorNrvWaitArrive;
extern ChildStepNrvWait sChildStepNrvWait;
extern NrvFlowerPot::FlowerPotNrvWait sFlowerPotNrvWait;
extern sead::Color4f sColorYellow;
extern sead::Vector3f sDossunTailItemOffset;
extern sead::Vector3f sPackunInkShootOffset;
extern sead::Vector3f sTogeMetboShadowSizeRate;
extern WalkerStateWanderParam sTogeMetboWalkerStateWanderParam;
extern alNerveFunction::NerveActionCollector sBlindCloudNerveActionCollector;
extern alNerveFunction::NerveActionCollector sKickStoneNerveActionCollector;
extern alNerveFunction::NerveActionCollector sWarpLiftNerveActionCollector;
