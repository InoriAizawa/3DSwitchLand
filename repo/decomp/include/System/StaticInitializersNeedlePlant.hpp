#pragma once

#include "Types.hpp"

class BlockQuestionNrvBlockItem;
class BlockRouletteNrvRoulette;
class BoomerangBrosNrvStatueWait;
class BoomerangBrosNrvSwitchWait;
class BrosStateMoveNrvEnd;
class BrosStateMoveNrvJump;
class DemoEndRollFlyControllerNrvMove;
class DemoEndRollFlyControllerNrvWait;
class ItemGatheringNrvComplete;
class ItemGatheringNrvFail;
class ItemGatheringNrvWait;
class PhotoLayoutNrvEnd;
namespace alNerveFunction { class NerveActionCollector; }
namespace nw { namespace snd { namespace internal { class AdshrCurve; } } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }
namespace sead { class Arena; }

void initNeedlePlantStatics(); // 00384564
void initPhotoLayoutStatics(); // 003845AC
void initPlayerActorStatics(); // 00384614
void initPlayerConstStatics(); // 003848E8
void initTeresaGroupStatics(); // 0038492C
void initAreaLightStatics(); // 00384944
void initCecDaemonStatics(); // 00384CB4
void initCfgSessionStatics(); // 00384D00
void initTypeInfo_00384D14(); // 00384D14
void initPictureTypeInfo(); // 00384D28
void initTextBoxTypeInfo(); // 00384D40
void initHeapMgrStatics(); // 00384D58
void func_00384DA4(); // 00384DA4
void initSrvSessionStatics(); // 00384DB8
void initHeapBaseStatics(); // 00384DCC
void initBalanceTruckStatics(); // 00384DFC
void initBunbunStateBattleStatics(); // 00384E34
void initCounterMarioStatics(); // 00384EEC
void initCounterWorldStatics(); // 00384F44
void initEnemyCounterStatics(); // 00384F6C
void initFallMapPartsStatics(); // 00384F84
void initFileInfoStatics(); // 00384FDC
void initGamaguchiKunStatics(); // 00385034
void initGameOverMenuStatics(); // 00385288
void initGeneratorBoxStatics(); // 003852D0
void initGyroLauncherStatics(); // 00385318
void initPhotoDirectoriesStatics(); // 00385400
void initKillerMagnumStatics(); // 00385478
void initKinokoPoisonStatics(); // 003854D8
void initLavaConveyerStatics(); // 00385530
void initNeedleRollerStatics(); // 003855A4
void initPackunFlowerStatics(); // 003855DC
void initPatapataWingStatics(); // 00385664
void initPauseMenuMapStatics(); // 003856CC
void initSoundEmitObjStatics(); // 00385714
void initStaffRollFinStatics(); // 0038572C
void initStaffRollJobStatics(); // 00385778
void initWoodBoxTraceStatics(); // 003857C4
void initBreakModelStatics(); // 003857DC
void initMainStringStatics(); // 00385804
void initWipeSimpleStatics(); // 0038583C
void initSystemTimeOffsetStatics(); // 00385874
void initTypeInfo_003858AC(); // 003858AC
void initMaterialTypeInfo(); // 003858C0
void initSkeletonTypeInfo(); // 003858D8
void func_003858F0(); // 003858F0
void initBoundingTypeInfo(); // 00385928
void initTickFrequencyStatics(); // 00385940
void initBankFileStatics(); // 0038595C
void initReverbFilterSizeStatics(); // 00385980
void initBlockQuestionStatics(); // 003859A4
void initBlockRouletteStatics(); // 003859BC
void initBoomerangBrosStatics(); // 003859E4
void initBrosStateMoveStatics(); // 00385A9C
void initClockMapPartsStatics(); // 00385AD4
void initCoinGeneratorStatics(); // 00385B48
void initDemoDefaultStatics(); // 00385B70
void initDemoEndRollFlyControllerStatics(); // 00385BC8
void initInkOnScreenStatics(); // 00385C10
void initItemGatheringStatics(); // 00385C9C

extern u32 sSystemTimeOffsetLow;
extern s32 sSystemTimeOffsetHigh;
extern nw::ut::internal::RuntimeTypeInfo sBoundingTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sPaneTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sPictureTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sMaterialTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sSceneObjectTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sSkeletonTypeInfo;
extern nw::snd::internal::AdshrCurve sDefaultAdshrCurve;
extern PhotoLayoutNrvEnd sPhotoLayoutNrvEnd;
extern DemoEndRollFlyControllerNrvWait sDemoEndRollFlyControllerNrvWait;
extern DemoEndRollFlyControllerNrvMove sDemoEndRollFlyControllerNrvMove;
extern BoomerangBrosNrvSwitchWait sBoomerangBrosNrvSwitchWait;
extern BoomerangBrosNrvStatueWait sBoomerangBrosNrvStatueWait;
extern BlockQuestionNrvBlockItem sBlockQuestionNrvBlockItem;
extern BlockRouletteNrvRoulette sBlockRouletteNrvRoulette;
extern BrosStateMoveNrvJump sBrosStateMoveNrvJump;
extern BrosStateMoveNrvEnd sBrosStateMoveNrvEnd;
extern ItemGatheringNrvWait sItemGatheringNrvWait;
extern ItemGatheringNrvComplete sItemGatheringNrvComplete;
extern ItemGatheringNrvFail sItemGatheringNrvFail;
extern sead::Arena sDefaultArena;
extern alNerveFunction::NerveActionCollector sInkOnScreenNerveActionCollector;
