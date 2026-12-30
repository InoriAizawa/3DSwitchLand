#pragma once

#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BeatBlockHolderNrvAppear;
class BeatBlockHolderNrvAppearDisappear;
class BeatBlockHolderNrvSwitch;
class BlockDragonBodyNrvBefore;
class BlockDragonHeadNrvDamage;
class ChainNrvBreak;
class ChainNrvWait;
class GeneratorBoxHopNrvReaction;
class GororiGeneratorNrvStandBy;
class GuideMiiPresentNrvWait;
class KeyMoveMapPartsNrvStandBy;
struct S_0042487C;
class TentenGeneratorNrvStandBy;
namespace al { class Nerve; }
namespace alNerveFunction { class NerveActionCollector; }
namespace nn { namespace os { class CriticalSection; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

void initCecBoxStatics(); // 00386DB4
void initAnimObjectTypeInfo(); // 00386E34
void initWarningStatics(); // 00386E48
void initSafeStringStatics(); // 00386E84
void func_00386EF0(); // 00386EF0
void func_00386F10(); // 00386F10
void initBasicSoundTypeInfo(); // 00386F38
void initBeatBlockHolderStatics(); // 00386F4C
void initBlockDragonBodyStatics(); // 00386F84
void initBlockDragonHeadStatics(); // 00386FBC
void initBlockDragonTailStatics(); // 00387014
void initBoomerangFlowerStatics(); // 0038706C
void initBrosStateAppearStatics(); // 003870D4
void initBunbunStateBattleVs2Statics(); // 003870FC
void initButtonItemStockStatics(); // 003871B4
void initCandlestandFireStatics(); // 0038723C
void initCourseSelectMapStatics(); // 00387254
void initDemoSwitchStatics(); // 0038728C
void initEffectObjSensorStatics(); // 003872E4
void initEffectObjStreamStatics(); // 0038730C
void initEffectObjSwitchStatics(); // 00387324
void initFloaterMapPartsStatics(); // 0038734C
void initFrameOutCheckerStatics(); // 003873A8
void initPlayerSoundReplacerStatics(); // 003873E0
void initGeneratorBoxHopStatics(); // 00387424
void initGororiGeneratorStatics(); // 0038747C
void initGuideMiiPresentStatics(); // 003874E4
void initItemStateAppearOnSpotStatics(); // 00387520
void initKeyMoveMapPartsStatics(); // 00387538
void initKillerGeneratorStatics(); // 003875F4
void initKoopaStatePunchStatics(); // 0038761C
void initKoopaStateThrowGororiStatics(); // 00387644
void initButtonGroupStatics(); // 0038770C
void initPackunInkBulletStatics(); // 00387734
void initPhotoAlbumSceneStatics(); // 0038777C
void initPlayerBoomerangStatics(); // 003877E4
void initPlayerFireBallAttackInfoStatics(); // 003878AC
void initProductSequenceStatics(); // 003878C0
void initPunpunStateBattleVs1Statics(); // 003879BC
void initPunpunStateBattleVs2Statics(); // 00387AA4
void initPunpunStateBattleVs4Statics(); // 00387B9C
void initPunpunBoomerangStatics(); // 00387C84
void initPunpunStateMoveStatics(); // 00387CEC
void initStartEventDoorStatics(); // 00387D44
void initChainStatics(); // 00387D6C
void initTentenGeneratorStatics(); // 00387D94
void initWalkerStateFallStatics(); // 00387DBC
void initSphereMoveTriangleFilterStatics(); // 00387DE4
void func_00387E18(); // 00387E18
void initSoundArchiveAccessorStatics(); // 00387E4C
void initSoundEmitter3DStatics(); // 00387E74
void initSwingMovementStatics(); // 00387EAC
void func_00387ED4(); // 00387ED4
void initAnimBlenderTypeInfo(); // 00387EE8
void initParticleSetTypeInfo(); // 00387F00
void func_00387F18(); // 00387F18
void initSceneObjectTypeInfo(); // 00387F2C
void initVertexLightTypeInfo(); // 00387F40
void initNdmLockStatics(); // 00387F58
void initStreamStatics(); // 00387FA4

extern nw::ut::internal::RuntimeTypeInfo sAnimObjectTypeInfo;
extern GororiGeneratorNrvStandBy sGororiGeneratorNrvStandBy;
extern TentenGeneratorNrvStandBy sTentenGeneratorNrvStandBy;
extern BeatBlockHolderNrvAppear sBeatBlockHolderNrvAppear;
extern BeatBlockHolderNrvAppearDisappear sBeatBlockHolderNrvAppearDisappear;
extern BeatBlockHolderNrvSwitch sBeatBlockHolderNrvSwitch;
extern GeneratorBoxHopNrvReaction sGeneratorBoxHopNrvReaction;
extern KeyMoveMapPartsNrvStandBy sKeyMoveMapPartsNrvStandBy;
extern BlockDragonBodyNrvBefore sBlockDragonBodyNrvBefore;
extern BlockDragonHeadNrvDamage sBlockDragonHeadNrvDamage;
extern ChainNrvWait sChainNrvWait;
extern ChainNrvBreak sChainNrvBreak;
extern GuideMiiPresentNrvWait sGuideMiiPresentNrvWait;
extern al::Nerve sPunpunStateMoveNrvFall;
extern al::Nerve sPunpunStateMoveNrvLand;
extern sead::WSafeString sEmptyWideString;
extern nn::os::CriticalSection sNdmLock;
extern sead::ListImpl sWarningSlots;
extern S_0042487C* data_00424880;
extern s32 data_00424884;
extern alNerveFunction::NerveActionCollector sKeyMoveMapPartsNerveActionCollector;
extern sead::Vector3f sGuideMiiPresentBackOffset;
