#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BlockQuestionLongNrvBlockItem;
class BlockStateCoin10NrvWaitNextHit;
class BoneRollerCoasterNrvOnto;
class BoneRollerCoasterNrvRun;
class BunbunDamageTrackNrvBurn;
class ButtonLuigiNrvDecide;
class ButtonLuigiNrvWait;
class CoinRailGeneratorNrvDisappear;
class CoinRailGeneratorNrvEnd;
class CoinRailGeneratorNrvGenerate;
class CounterTimeLimitNrvCount;
class CounterTimeLimitNrvCountEnd;
class CounterTimeLimitNrvTimeUp;
class CourseSelectFrameNrvAppearCourseFrame;
class CourseSelectFrameNrvEndCourseFrame;
class CourseSelectFrameNrvWait;
class CourseSelectMarioNrvRunIn;
class CourseSelectMarioNrvWait;
class CourseSelectSceneNrvChangePlayer;
class CourseSelectSceneNrvDemoEnd;
class CourseSelectSceneNrvExit;
class CourseSelectSceneNrvOpenCourse;
class CourseSelectSceneNrvPause;
class CourseSelectSceneNrvStretchPath;
class CourseSelectSceneNrvWait;
class CourseSelectWorldNrvOpenCourse;
class CourseSelectWorldNrvOpenRoad;
class CourseSelectWorldNrvWait;
class DemoPoleGoalNrvWait;
class EntranceCameraObjNrvEndByPlayerLand;
class EntranceCameraObjNrvEndByPlayerMove;
class GeneratorBoxChildNrvDisappear;
class GeneratorBoxChildNrvTimeUp;
class GeneratorBoxChildNrvWait;
class ItemStateScaleParam;
class KinopioHouseSceneNrvExit;
class KinopioHouseSceneNrvFirstAlbumMessage;
class KinopioHouseSceneNrvGameOverHint;
class KinopioHouseSceneNrvGameOverStart;
class KinopioHouseSceneNrvGoBackCourseSelect;
class KinopioHouseSceneNrvGoBackTitle;
class KinopioHouseSceneNrvPause;
class KinopioHouseSceneNrvPhotoAlbum;
class KinopioHouseSceneNrvPlayerDemo;
class KinopioHouseSceneNrvPuppet;
class KinopioHouseSceneNrvStopPlay;
class KoopaCollapseStepNrvFall;
class KoopaCollapseStepNrvWait;
class KoopaSequenceLastNrvFall;
class KoopaSequenceLastNrvJumpSuper;
class KoopaSequenceLastNrvJumpVertical;
class KoopaSequenceLastNrvPunch;
class KoopaStateHipDropNrvDrop;
class KoopaStateHipDropNrvLand;
class KoopaStateThrowBarrelNrvThrow;
class KoopaStateThrowBarrelNrvThrowStart;
class KuriboTailSearchNrvAttack;
class KuriboTailSearchNrvFall;
class KuriboTailSearchNrvJump;
class KuriboTailSearchNrvJumpSign;
class KuriboTailSearchNrvJumpWait;
class KuriboTailSearchNrvLand;
class KuriboTailSearchNrvSwitchWait;
class KuriboTowerChildNrvLand;
class KuriboTowerChildNrvWalkRail;
namespace NrvNoteObjGenerator { class NoteObjGeneratorNrvWait; }
class PatapataWingWarperNrvStart;
class PatapataWingWarperNrvWait;
class PatapataWingWarperNrvWarp;
class PlayerBindEndParam;
class PukupukuLoopRailNrvFlyEnd;
class PukupukuLoopRailNrvFlySign;
class PukupukuLoopRailNrvSwimWait;
class PukupukuLoopRailNrvSwitchWait;
class RailMoveMapPartsNrvMove;
class RailMoveMapPartsNrvStandBy;
struct S_0041D1B8;
class SuperLeafSpecialNrvAppearOnSpot;
class SuperLeafSpecialNrvOnGround;
class SuperLeafSpecialNrvPopUpAbove;
class SuperLeafSpecialNrvTakeOut;
class SuperLeafSpecialNrvWait;
class TreeAPlayerBinderNrvCatch;
class TreeAPlayerBinderNrvClimb;
class TreeAPlayerBinderNrvHandStandEnd;
class TreeAPlayerBinderNrvHandStandJump;
class TreeAPlayerBinderNrvHandStandTurn;
class TreeAPlayerBinderNrvHandStandWait;
class TreeAPlayerBinderNrvTurn;
class WalkerStateAttackParam;
class WalkerStateChaseParam;
class WalkerStateFindParam;
class WalkerStateWanderParam;
namespace al { class Nerve; }
namespace alNerveFunction { class NerveActionCollector; }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

void initTaskThreadStatics(); // 00387FBC
void initStreamSoundTypeInfo(); // 00387FE4
void initBlockTransparentStatics(); // 00387FFC
void initBombHeiGeneratorStatics(); // 00388024
void initBunbunMysteryBoxStatics(); // 0038803C
void initCollapseMapPartsStatics(); // 003880A4
void initCounterMarioInfoStatics(); // 00388130
void initCourseRoadStatics(); // 00388188
void initDemoEndRollStatics(); // 003881C0
void initDemoOpeningStatics(); // 00388278
void initGoAndReturnPartsStatics(); // 003882F0
void initHammerBrosHammerStatics(); // 00388394
void initPhotoAllocatorsStatics(); // 003883DC
void initItemStateMoveStatics(); // 00388420
void initItemStateAppearTakeOutStatics(); // 00388458
void initKinopioTelescopeStatics(); // 00388470
void initKoopaPillarBreakModelStatics(); // 00388568
void initKoopaSequenceLv1Statics(); // 00388590
void initKoopaSequenceLv2Statics(); // 00388618
void initKoopaSequenceLv3Statics(); // 003886B0
void initKoopaStateTailAttackStatics(); // 00388758
void initKoopaStateThrowBarrelStatics(); // 00388780
void initKuriboTailSearchStatics(); // 00388808
void initKuriboTowerChildStatics(); // 003888E0
void initNoteObjGeneratorStatics(); // 00388B00
void initPatapataWingWarperStatics(); // 00388B74
void initPukupukuLoopRailStatics(); // 00388BCC
void initRailMoveMapPartsStatics(); // 00388C54
void initCounterTimeLimitStatics(); // 00388CB0
void initSuperLeafSpecialStatics(); // 00388CF8
void initTreeAPlayerBinderStatics(); // 00388D60
void initWalkerStateChaseStatics(); // 00388F20
void initKCHitInfoBufferStatics(); // 00388FF0
void initShadowVolumeColorStatics(); // 00389014
void initAmbientLightTypeInfo(); // 00389038
void initGxlowStatics(); // 00389050
void initTypeInfo_00389168(); // 00389168
void initAssertEventStatics(); // 00389180
void initCalendarTimeStatics(); // 003891BC
sead::BufferedSafeString* func_00389298(); // 00389298
void initVoiceManagerStatics(); // 00389330
void initHeadphoneFilterStatics(); // 003893DC
void initBlockStateCoin10Statics(); // 00389404
void initBlockQuestionLongStatics(); // 0038943C
void initBoneRollerCoasterStatics(); // 003894A4
void initBunbunDamageTrackStatics(); // 003894FC
void initCoinRailGeneratorStatics(); // 00389514
void initCourseSelectFrameStatics(); // 0038954C
void initButtonLuigiStatics(); // 003895A4
void initCourseSelectMarioStatics(); // 003895EC
void initCourseSelectSceneStatics(); // 00389634
void initCourseSelectWorldStatics(); // 003896CC
void initDemoPoleGoalStatics(); // 00389704
void initEntranceCameraObjStatics(); // 0038971C
void initGeneratorBoxChildStatics(); // 00389744
void initItemScaleParamStatics(); // 0038979C
void initKinopioHouseSceneStatics(); // 003897EC
void initKoopaCollapseStepStatics(); // 003898C4
void initKoopaSequenceLastStatics(); // 00389968
void initKoopaStateHipDropStatics(); // 00389A90

extern u8 data_003D9868[];
extern s32 sGxlowHandle;
extern s32 sGspSession;
extern s32 sDefaultYear;
extern s32 sDefaultMonth;
extern s32 sDefaultDay;
extern PatapataWingWarperNrvWait sPatapataWingWarperNrvWait;
extern PatapataWingWarperNrvStart sPatapataWingWarperNrvStart;
extern PatapataWingWarperNrvWarp sPatapataWingWarperNrvWarp;
extern CourseSelectSceneNrvWait sCourseSelectSceneNrvWait;
extern CourseSelectSceneNrvPause sCourseSelectSceneNrvPause;
extern al::Nerve sCourseSelectSceneNrvEndToTitle;
extern CourseSelectSceneNrvStretchPath sCourseSelectSceneNrvStretchPath;
extern CourseSelectSceneNrvOpenCourse sCourseSelectSceneNrvOpenCourse;
extern CourseSelectSceneNrvDemoEnd sCourseSelectSceneNrvDemoEnd;
extern CourseSelectSceneNrvChangePlayer sCourseSelectSceneNrvChangePlayer;
extern CourseSelectSceneNrvExit sCourseSelectSceneNrvExit;
extern KinopioHouseSceneNrvGameOverStart sKinopioHouseSceneNrvGameOverStart;
extern KinopioHouseSceneNrvGameOverHint sKinopioHouseSceneNrvGameOverHint;
extern KinopioHouseSceneNrvFirstAlbumMessage sKinopioHouseSceneNrvFirstAlbumMessage;
extern KinopioHouseSceneNrvStopPlay sKinopioHouseSceneNrvStopPlay;
extern KinopioHouseSceneNrvPlayerDemo sKinopioHouseSceneNrvPlayerDemo;
extern KinopioHouseSceneNrvPuppet sKinopioHouseSceneNrvPuppet;
extern KinopioHouseSceneNrvPause sKinopioHouseSceneNrvPause;
extern KinopioHouseSceneNrvExit sKinopioHouseSceneNrvExit;
extern KinopioHouseSceneNrvGoBackCourseSelect sKinopioHouseSceneNrvGoBackCourseSelect;
extern KinopioHouseSceneNrvGoBackTitle sKinopioHouseSceneNrvGoBackTitle;
extern KinopioHouseSceneNrvPhotoAlbum sKinopioHouseSceneNrvPhotoAlbum;
extern CounterTimeLimitNrvCount sCounterTimeLimitNrvCount;
extern CounterTimeLimitNrvCountEnd sCounterTimeLimitNrvCountEnd;
extern CounterTimeLimitNrvTimeUp sCounterTimeLimitNrvTimeUp;
extern nw::ut::internal::RuntimeTypeInfo sAmbientLightTypeInfo;
extern CourseSelectWorldNrvWait sCourseSelectWorldNrvWait;
extern CourseSelectWorldNrvOpenRoad sCourseSelectWorldNrvOpenRoad;
extern CourseSelectWorldNrvOpenCourse sCourseSelectWorldNrvOpenCourse;
extern SuperLeafSpecialNrvWait sSuperLeafSpecialNrvWait;
extern SuperLeafSpecialNrvAppearOnSpot sSuperLeafSpecialNrvAppearOnSpot;
extern SuperLeafSpecialNrvPopUpAbove sSuperLeafSpecialNrvPopUpAbove;
extern SuperLeafSpecialNrvTakeOut sSuperLeafSpecialNrvTakeOut;
extern SuperLeafSpecialNrvOnGround sSuperLeafSpecialNrvOnGround;
extern CourseSelectFrameNrvAppearCourseFrame sCourseSelectFrameNrvAppearCourseFrame;
extern CourseSelectFrameNrvWait sCourseSelectFrameNrvWait;
extern CourseSelectFrameNrvEndCourseFrame sCourseSelectFrameNrvEndCourseFrame;
extern ButtonLuigiNrvWait sButtonLuigiNrvWait;
extern ButtonLuigiNrvDecide sButtonLuigiNrvDecide;
extern CourseSelectMarioNrvWait sCourseSelectMarioNrvWait;
extern CourseSelectMarioNrvRunIn sCourseSelectMarioNrvRunIn;
extern nw::ut::internal::RuntimeTypeInfo sLightTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sTypeInfo_003F1AC0;
extern DemoPoleGoalNrvWait sDemoPoleGoalNrvWait;
extern EntranceCameraObjNrvEndByPlayerMove sEntranceCameraObjNrvEndByPlayerMove;
extern EntranceCameraObjNrvEndByPlayerLand sEntranceCameraObjNrvEndByPlayerLand;
extern KuriboTailSearchNrvFall sKuriboTailSearchNrvFall;
extern KuriboTailSearchNrvSwitchWait sKuriboTailSearchNrvSwitchWait;
extern KuriboTailSearchNrvJumpSign sKuriboTailSearchNrvJumpSign;
extern KuriboTailSearchNrvJump sKuriboTailSearchNrvJump;
extern KuriboTailSearchNrvJumpWait sKuriboTailSearchNrvJumpWait;
extern KuriboTailSearchNrvLand sKuriboTailSearchNrvLand;
extern KuriboTailSearchNrvAttack sKuriboTailSearchNrvAttack;
extern PukupukuLoopRailNrvSwitchWait sPukupukuLoopRailNrvSwitchWait;
extern PukupukuLoopRailNrvSwimWait sPukupukuLoopRailNrvSwimWait;
extern PukupukuLoopRailNrvFlySign sPukupukuLoopRailNrvFlySign;
extern PukupukuLoopRailNrvFlyEnd sPukupukuLoopRailNrvFlyEnd;
extern BlockQuestionLongNrvBlockItem sBlockQuestionLongNrvBlockItem;
extern BoneRollerCoasterNrvOnto sBoneRollerCoasterNrvOnto;
extern BoneRollerCoasterNrvRun sBoneRollerCoasterNrvRun;
extern CoinRailGeneratorNrvGenerate sCoinRailGeneratorNrvGenerate;
extern CoinRailGeneratorNrvDisappear sCoinRailGeneratorNrvDisappear;
extern CoinRailGeneratorNrvEnd sCoinRailGeneratorNrvEnd;
extern KoopaCollapseStepNrvWait sKoopaCollapseStepNrvWait;
extern KoopaCollapseStepNrvFall sKoopaCollapseStepNrvFall;
extern NrvNoteObjGenerator::NoteObjGeneratorNrvWait sNoteObjGeneratorNrvWait;
extern RailMoveMapPartsNrvStandBy sRailMoveMapPartsNrvStandBy;
extern RailMoveMapPartsNrvMove sRailMoveMapPartsNrvMove;
extern BunbunDamageTrackNrvBurn sBunbunDamageTrackNrvBurn;
extern KuriboTowerChildNrvWalkRail sKuriboTowerChildNrvWalkRail;
extern KuriboTowerChildNrvLand sKuriboTowerChildNrvLand;
extern GeneratorBoxChildNrvWait sGeneratorBoxChildNrvWait;
extern GeneratorBoxChildNrvDisappear sGeneratorBoxChildNrvDisappear;
extern GeneratorBoxChildNrvTimeUp sGeneratorBoxChildNrvTimeUp;
extern TreeAPlayerBinderNrvCatch sTreeAPlayerBinderNrvCatch;
extern TreeAPlayerBinderNrvClimb sTreeAPlayerBinderNrvClimb;
extern TreeAPlayerBinderNrvTurn sTreeAPlayerBinderNrvTurn;
extern TreeAPlayerBinderNrvHandStandWait sTreeAPlayerBinderNrvHandStandWait;
extern TreeAPlayerBinderNrvHandStandTurn sTreeAPlayerBinderNrvHandStandTurn;
extern TreeAPlayerBinderNrvHandStandEnd sTreeAPlayerBinderNrvHandStandEnd;
extern TreeAPlayerBinderNrvHandStandJump sTreeAPlayerBinderNrvHandStandJump;
extern KoopaSequenceLastNrvFall sKoopaSequenceLastNrvFall;
extern KoopaSequenceLastNrvJumpVertical sKoopaSequenceLastNrvJumpVertical;
extern KoopaSequenceLastNrvJumpSuper sKoopaSequenceLastNrvJumpSuper;
extern KoopaSequenceLastNrvPunch sKoopaSequenceLastNrvPunch;
extern KoopaStateHipDropNrvDrop sKoopaStateHipDropNrvDrop;
extern KoopaStateHipDropNrvLand sKoopaStateHipDropNrvLand;
extern BlockStateCoin10NrvWaitNextHit sBlockStateCoin10NrvWaitNextHit;
extern KoopaStateThrowBarrelNrvThrowStart sKoopaStateThrowBarrelNrvThrowStart;
extern KoopaStateThrowBarrelNrvThrow sKoopaStateThrowBarrelNrvThrow;
extern S_0041D1B8* data_0041D1B8;
extern s32 data_0041D208;
extern sead::Vector3f sDefaultShadowVolumeColor;
extern sead::Vector3f sItemCoinOffset;
extern ItemStateScaleParam sItemScaleParam;
extern alNerveFunction::NerveActionCollector sKoopaCollapseStepNerveActionCollector;
extern alNerveFunction::NerveActionCollector sNoteObjGeneratorNerveActionCollector;
extern alNerveFunction::NerveActionCollector sRailMoveMapPartsNerveActionCollector;
extern WalkerStateFindParam sKuriboTowerChildWalkerStateFindParam;
extern WalkerStateChaseParam sKuriboTowerChildWalkerStateChaseParam;
extern WalkerStateWanderParam sKuriboTowerChildWalkerStateWanderParam;
extern WalkerStateAttackParam sKuriboTowerChildWalkerStateAttackParam;
extern WalkerStateChaseParam sWalkerStateChaseParam;
extern PlayerBindEndParam sTreeAJumpBindEndParam;
extern PlayerBindEndParam sTreeAHandStandJumpBindEndParam;
extern sead::Vector3f sKoopaBarrelOffsetStart;
extern sead::Vector3f sKoopaBarrelOffsetEnd;
