#include "System/StaticInitializersCounterCoinController.hpp"

#include "Boss/BunbunAndPunpunTagObj.hpp"
#include "Boss/BunbunAndPunpunTagObjUpdateBattle.hpp"
#include "Boss/BunbunStateBattle.hpp"
#include "Boss/BunbunStateSpinAttackParts.hpp"
#include "Boss/KoopaStateDashAttack.hpp"
#include "Boss/KoopaStateDemoBattleMiddle.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Boss/KoopaStateJumpSuper.hpp"
#include "Boss/PunpunStateDemoAppear.hpp"
#include "Boss/PunpunStateDown.hpp"
#include "Boss/PunpunStateShellAttackChangeShell.hpp"
#include "Boss/PunpunStateShellAttackFall.hpp"
#include "Boss/PunpunStateShellAttackParts.hpp"
#include "Boss/PunpunStateShellAttackRecoverShell.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Demo/DemoLastLetter.hpp"
#include "Demo/DemoLuigiLetter.hpp"
#include "Demo/DemoLuigiRescue.hpp"
#include "Demo/StartEventFirstStage.hpp"
#include "Effect/EffectObjBreathBubble.hpp"
#include "Effect/EffectObjBreathBubbleBubble.hpp"
#include "Enemy/EnemyStateAirDie.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/Fugumannen.hpp"
#include "Enemy/HammerBrosStateAttack.hpp"
#include "Enemy/PukupukuFromGenerator.hpp"
#include "Enemy/PukupukuGeneratorParts.hpp"
#include "Input/HidDevices.hpp"
#include "Item/CoinRailMoveGenerator.hpp"
#include "Item/CoinRing.hpp"
#include "Item/ItemStateAppearPopUpAbove.hpp"
#include "Item/ItemStateAppearPopUpForward.hpp"
#include "Layout/ButtonAppear.hpp"
#include "Layout/ButtonDecide.hpp"
#include "Layout/ButtonHoldParts.hpp"
#include "Layout/HomeNixSign.hpp"
#include "Layout/StageClearInfoEnd.hpp"
#include "Layout/StageClearInfoExeAppear.hpp"
#include "Layout/StageClearInfoStart.hpp"
#include "Layout/WindowConfirmSingleParts.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Audio/BgmStagePause.hpp"
#include "Library/Camera/CameraDashAngleTunerUpdate.hpp"
#include "Library/Camera/CameraTicketInit.hpp"
#include "Library/Camera/PropellerCameraExeFallStart.hpp"
#include "Library/Camera/PropellerCameraExeFly.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Crt/WideString.hpp"
#include "Library/Eft/EmitterComplexCalc.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CollapseBreakMapPartsNrvFall.hpp"
#include "Library/Nerve/CounterCoinControllerNrvHide.hpp"
#include "Library/Nerve/CourseSelectCourseNrvOpen.hpp"
#include "Library/Nerve/EnemyStateAirDamageNrvFallOnActor.hpp"
#include "Library/Nerve/GeneratorBoxHopChildNrvAppear.hpp"
#include "Library/Nerve/HammerBrosStateAttackNrvAttack2nd.hpp"
#include "Library/Nerve/HammerBrosStateAttackNrvInterval.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvActivate.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFallSign.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvMove.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvMoveSign.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvStop.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/KeyMoveMapPartsNrvDisappear.hpp"
#include "Library/Nerve/NerveAction.hpp"
#include "Library/Nerve/NerveStateBase.hpp"
#include "Library/Nerve/PunpunNrvBattle.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvAirWait.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvBrake.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvJump.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvJumpStart.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvSpinSign.hpp"
#include "Library/Nerve/SwitchSlideMapPartsNrvMove.hpp"
#include "Library/Nerve/SwitchSlideMapPartsNrvMoveSign.hpp"
#include "Library/Nerve/SwitchSlideMapPartsNrvStopSign.hpp"
#include "Library/Nerve/SwitchSlideMapPartsNrvWait.hpp"
#include "Library/Nerve/al__CameraDashAngleTunerNrvDash.hpp"
#include "Library/Nerve/al__CameraDashAngleTunerNrvDashStart.hpp"
#include "Library/Nerve/al__CameraDashAngleTunerNrvWait.hpp"
#include "Library/Nerve/al__PropellerCameraNrvEnd.hpp"
#include "Library/Nerve/al__PropellerCameraNrvFlyStart.hpp"
#include "Library/Nn/Direction.hpp"
#include "Library/Nn/GyroscopeReaderDirection.hpp"
#include "Library/Nn/NngxUniformAndProgram.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimBlender.hpp"
#include "Library/Nw/ParticleEmitter.hpp"
#include "Library/Nw/ResHemiSphereLight.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/TagProcessorEmptyInit.hpp"
#include "Library/Nw/TransformPose.hpp"
#include "Library/Nw/WideTextWriterCtor.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/MutexTypes.hpp"
#include "Library/Sead/S_00426020.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sound/SoundHandle.hpp"
#include "MapObj/AttackRevolvingPanel.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/CollapseBreakMapParts.hpp"
#include "MapObj/EffectObjWaterColumn.hpp"
#include "MapObj/GeneratorBoxHop.hpp"
#include "MapObj/GroundRiserAttachment.hpp"
#include "MapObj/JumpFlipBoard.hpp"
#include "MapObj/KeyMoveAndFallPartsParts.hpp"
#include "MapObj/PunpunStageDamageFire.hpp"
#include "MapObj/RollingShakeMapParts.hpp"
#include "MapObj/SwingSpike.hpp"
#include "MapObj/SwitchSlideMapParts.hpp"
#include "Math/Vector.hpp"
#include "Npc/KinopioTelescopeStateWaitFoundIsFound.hpp"
#include "Player/PlayerBoomerangAttack.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerFigureAfterGetItem.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerThrowAttackInfo.hpp"
#include "Raw.hpp"
#include "Scene/CourseMiniatureReaction.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "Sequence/ProductStateOpeningParts.hpp"
#include "System/Heap.hpp"
#include "System/PhotoPath.hpp"
#include "System/S_003F0408.hpp"
#include "System/S_003F0428.hpp"
#include "System/S_003F0448.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003A2AA0[];
extern u8 data_003A2AB0[];
extern u8 data_003A2AC0[];
extern u8 data_003A2AD0[];
extern u8 data_003A2AE0[];
extern u8 data_003A2DA4[];
extern u8 data_003A8904[];
extern u8 data_003A8914[];
extern u8 data_003A8924[];
extern u8 data_003A8934[];
extern u8 data_003A8F78[];
extern u8 data_003ADDE4[];
extern u8 data_003ADDF4[];
extern u8 data_003ADE04[];
extern u8 data_003ADE14[];
extern u8 data_003ADE24[];
extern u8 data_003ADE34[];
extern u8 data_003ADE44[];
extern u8 data_003ADE54[];
extern u8 data_003AE5F4[];
extern u8 data_003AE604[];
extern u8 data_003AE614[];
extern u8 data_003AE624[];
extern u8 data_003B1470[];
extern u8 data_003B1480[];
extern u8 data_003B149C[];
extern u8 data_003B22BC[];
extern u8 data_003B22CC[];
extern u8 data_003B22DC[];
extern u8 data_003B22EC[];
extern u8 data_003B22FC[];
extern u8 data_003B2780[];
extern u8 data_003B2790[];
extern u8 data_003B27A0[];
extern u8 data_003B6548[];
extern s32 data_003B6550;
extern s32 data_003B6554;
extern s32 data_003B6558;
extern s32 data_003B655C;
extern u8 data_003B6560[];
extern u8 data_003B6568[];
extern s32 data_003B6570;
extern s32 data_003B6574;
extern s32 data_003B6578;
extern s32 data_003B657C;
extern u8 data_003B6580[];
extern u8 data_003B6588[];
extern s32 data_003B6590;
extern s32 data_003B6594;
extern s32 data_003B6598;
extern s32 data_003B659C;
extern s32 data_003B65A0;
extern s32 data_003B65A4;
extern u8 data_003B7A68[];
extern u8 data_003B7A78[];
extern u8 data_003B7A88[];
extern u8 data_003B7A98[];
extern u8 data_003B7AA8[];
extern u8 data_003B8D6C[];
extern u8 data_003B8D7C[];
extern u8 data_003B8D8C[];
extern u8 data_003B8DC8[];
extern u8 data_003B8DD8[];
extern u8 data_003B8DE8[];
extern u8 data_003B8DF8[];
extern u8 data_003B91F0[];
extern u8 data_003B9200[];
extern u8 data_003B9210[];
extern u8 data_003B9328[];
extern u8 data_003B9338[];
extern u8 data_003B9350[];
extern u8 data_003B9360[];
extern u8 data_003B984C[];
extern u8 data_003B985C[];
extern u8 data_003B986C[];
extern u8 data_003B987C[];
extern u8 data_003B98D8[];
extern u8 data_003B98E8[];
extern u8 data_003B98F8[];
extern u8 data_003B9908[];
extern u8 data_003B9918[];
extern u8 data_003B9928[];
extern u8 data_003B9938[];
extern u8 data_003BA26C[];
extern u8 data_003BA27C[];
extern u8 data_003BA28C[];
extern u8 data_003BA29C[];
extern u8 data_003BA2AC[];
extern u8 data_003BA454[];
extern u8 data_003BA498[];
extern u8 data_003BA4A8[];
extern u8 data_003BA4B8[];
extern u8 data_003BA4C8[];
extern u8 data_003BA594[];
extern u8 data_003BA5A4[];
extern u8 data_003BA5B4[];
extern u8 data_003BA858[];
extern u8 data_003BA868[];
extern u8 data_003BAD88[];
extern u8 data_003BAD98[];
extern u8 data_003BADA8[];
extern u8 data_003BCE2C[];
extern u8 data_003BCE3C[];
extern u8 data_003BD5FC[];
extern u8 data_003BD60C[];
extern u8 data_003BD7C4[];
extern u8 data_003BD7D8[];
extern u8 data_003BD7EC[];
extern u8 data_003BD800[];
extern u8 data_003BDCE0[];
extern u8 data_003BDCF0[];
extern u8 data_003BDD00[];
extern u8 data_003BDFC4[];
extern u8 data_003BDFD4[];
extern u8 data_003BDFE4[];
extern u8 data_003BDFF4[];
extern u8 data_003BE004[];
extern u8 data_003BE014[];
extern u8 data_003BE024[];
extern u8 data_003BE210[];
extern u8 data_003BE224[];
extern u8 data_003BE238[];
extern u8 data_003BE24C[];
extern u8 data_003BE260[];
extern u8 data_003BE274[];
extern u8 data_003BE288[];
extern u8 data_003BE29C[];
extern u8 data_003BE2B0[];
extern u8 data_003BF17C[];
extern u8 data_003BF18C[];
extern u8 data_003BF58C[];
extern u8 data_003BF59C[];
extern u8 data_003BF5EC[];
extern u8 data_003BF600[];
extern u8 data_003BF614[];
extern u8 data_003BF628[];
extern u8 data_003BF63C[];
extern u8 data_003C0464[];
extern u8 data_003C0474[];
extern u8 data_003C0484[];
extern u8 data_003C0494[];
extern u8 data_003C0504[];
extern u8 data_003C0514[];
extern u8 data_003C0524[];
extern u8 data_003C0534[];
extern u8 data_003C0544[];
extern u8 data_003C081C[];
extern u8 data_003C08E8[];
extern u8 data_003C08F8[];
extern u8 data_003C0908[];
extern u8 data_003C0918[];
extern u8 data_003C0928[];
extern u8 data_003C0938[];
extern u8 data_003C0CD8[];
extern u8 data_003C0CE8[];
extern u8 data_003C0CF8[];
extern u8 data_003C0D08[];
extern u8 data_003C0D18[];
extern u8 data_003C0D28[];
extern u8 data_003C1B78[];
extern u8 data_003C1C4C[];
extern u8 data_003C1C5C[];
extern u8 data_003C1C6C[];
extern u8 data_003C2234[];
extern u8 data_003C2244[];
extern u8 data_003C2254[];
extern u8 data_003C2264[];
extern u8 data_003C2274[];
extern u8 data_003C2284[];
extern u8 data_003C2294[];
extern u8 data_003C22A4[];
extern u8 data_003C22B4[];
extern u8 data_003C22C4[];
extern u8 data_003C249C[];
extern u8 data_003C24AC[];
extern u8 data_003C27A4[];
extern u8 data_003C27B4[];
extern u8 data_003C27C4[];
extern u8 data_003C29E8[];
extern u8 data_003C29F8[];
extern u8 data_003C2A08[];
extern u8 data_003C2A18[];
extern u8 data_003C2A28[];
extern u8 data_003D8DF8[];
extern u8 data_003D8E0C[];
extern u8 data_003D8E20[];
extern u8 data_003D8E50[];
extern u8 data_003D8E64[];
extern u8 data_003D92BC[];
extern u8 data_003D92D4[];
extern u8 data_003D9C94[];
extern s32 data_003F03F0;
extern s32 data_003F03F8;
extern s32 data_003F0400;
extern S_003F0408* data_003F0408;
extern s32 data_003F0410;
extern s32 data_003F0418;
extern s32 data_003F0420;
extern S_003F0428* data_003F0428;
extern s32 data_003F0430;
extern s32 data_003F0438;
extern s32 data_003F0440;
extern S_003F0448* data_003F0448;
extern s32 data_003F0450;
extern s32 data_003F0458;
extern s32 data_003F0470;
extern s32 data_003F0488;
extern s32 data_003F04A0;
extern s32 data_003F04B8;
extern s32 data_003F04D0;
extern s32 data_003F04E8;
extern s32 data_003F0500;
extern s32 data_003F0518;
extern s32 data_003F0530;
extern s32 data_003F0548;
extern nw::ut::internal::RuntimeTypeInfo sTypeInfo_003F0728;
extern CollapseBreakMapPartsNrvFall sCollapseBreakMapPartsNrvFall;
extern KeyMoveAndFallPartsNrvActivate sKeyMoveAndFallPartsNrvActivate;
extern KeyMoveAndFallPartsNrvWait sKeyMoveAndFallPartsNrvWait;
extern KeyMoveAndFallPartsNrvMoveSign sKeyMoveAndFallPartsNrvMoveSign;
extern KeyMoveAndFallPartsNrvMove sKeyMoveAndFallPartsNrvMove;
extern KeyMoveAndFallPartsNrvFallSign sKeyMoveAndFallPartsNrvFallSign;
extern KeyMoveAndFallPartsNrvFall sKeyMoveAndFallPartsNrvFall;
extern KeyMoveAndFallPartsNrvStop sKeyMoveAndFallPartsNrvStop;
extern KeyMoveMapPartsNrvDisappear sKeyMoveMapPartsNrvDisappear;
extern SwitchSlideMapPartsNrvWait sSwitchSlideMapPartsNrvWait;
extern SwitchSlideMapPartsNrvMoveSign sSwitchSlideMapPartsNrvMoveSign;
extern SwitchSlideMapPartsNrvMove sSwitchSlideMapPartsNrvMove;
extern SwitchSlideMapPartsNrvStopSign sSwitchSlideMapPartsNrvStopSign;
extern s32 sTagProcessorGuard;
extern s32 data_003F3610;
extern s32 sWideTagProcessorGuard;
extern s32 sHidVectorZeroGuard;
extern s32 sHidDirectionIdentityGuard;
extern u8 data_0042000C[];
extern u8 data_00425BE0[];
extern s32 data_00425C18;
extern s32 data_00425C1C;
extern s32 data_00425C20;
extern u8 data_00426028[];
extern u8 data_0042AF80[];
extern u8 data_0042AFA0[];
extern s32 sPhotoListUpdateFuncs[8];
extern sead::Vector3f sHidVectorZero;
extern nn::hid::Direction sHidDirectionIdentity;

void initCounterCoinControllerStatics()
{
    (s32&)sCounterCoinControllerNrvCount = (s32)data_003B7A68;
    (s32&)sCounterCoinControllerNrvShow = (s32)data_003B7A78;
    (s32&)sCounterCoinControllerNrvHide = (s32)data_003B7A88;
    (s32&)sCounterCoinControllerNrvForceShow = (s32)data_003B7A98;
    (s32&)sCounterCoinControllerNrvForceHide = (s32)data_003B7AA8;
}

void initStageClearInfoStatics()
{
    (s32&)sStageClearInfoNrvHide = (s32)data_003B22BC;
    (s32&)sStageClearInfoNrvAppear = (s32)data_003B22CC;
    (s32&)sStageClearInfoNrvCount = (s32)data_003B22DC;
    (s32&)sStageClearInfoNrvCountEnd = (s32)data_003B22EC;
    (s32&)sStageClearInfoNrvEnd = (s32)data_003B22FC;
}

void initDemoLastLetterStatics()
{
    (s32&)sDemoLastLetterNrvCut = (s32)data_003B8D6C;
    (s32&)sDemoLastLetterNrvPhoto = (s32)data_003B8D7C;
    (s32&)sDemoLastLetterNrvEnd = (s32)data_003B8D8C;
}

void initFugumannenGeneratorStatics()
{
    (s32&)sFugumannenGeneratorNrvSwitchWait = (s32)data_003BAD88;
    (s32&)sFugumannenGeneratorNrvWait = (s32)data_003BAD98;
    (s32&)sFugumannenGeneratorNrvGenerate = (s32)data_003BADA8;
}

void initItemStateAppearPopUpAboveStatics()
{
    (s32&)sItemStateAppearPopUpAboveNrvStart = (s32)data_003B9328;
    (s32&)sItemStateAppearPopUpAboveNrvFall = (s32)data_003B9338;
}

void initItemStateAppearPopUpForwardStatics()
{
    (s32&)sItemStateAppearPopUpForwardNrvStart = (s32)data_003B9350;
    (s32&)sItemStateAppearPopUpForwardNrvFall = (s32)data_003B9360;
}

void initKeyMoveAndFallPartsStatics()
{
    new ((void*)&sKeyMoveAndFallPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sKeyMoveAndFallPartsNrvStandBy) al::NerveAction();
    (s32&)sKeyMoveAndFallPartsNrvStandBy = (s32)data_003BE210;
    new ((void*)&sKeyMoveAndFallPartsNrvActivate) al::NerveAction();
    (s32&)sKeyMoveAndFallPartsNrvActivate = (s32)data_003BE224;
    new ((void*)&sKeyMoveAndFallPartsNrvWait) al::NerveAction();
    (s32&)sKeyMoveAndFallPartsNrvWait = (s32)data_003BE238;
    new ((void*)&sKeyMoveAndFallPartsNrvMoveSign) al::NerveAction();
    (s32&)sKeyMoveAndFallPartsNrvMoveSign = (s32)data_003BE24C;
    new ((void*)&sKeyMoveAndFallPartsNrvMove) al::NerveAction();
    (s32&)sKeyMoveAndFallPartsNrvMove = (s32)data_003BE260;
    new ((void*)&sKeyMoveAndFallPartsNrvFallSign) al::NerveAction();
    (s32&)sKeyMoveAndFallPartsNrvFallSign = (s32)data_003BE274;
    new ((void*)&sKeyMoveAndFallPartsNrvFall) al::NerveAction();
    (s32&)sKeyMoveAndFallPartsNrvFall = (s32)data_003BE288;
    new ((void*)&sKeyMoveAndFallPartsNrvStop) al::NerveAction();
    (s32&)sKeyMoveAndFallPartsNrvStop = (s32)data_003BE29C;
    new ((void*)&sKeyMoveMapPartsNrvDisappear) al::NerveAction();
    (s32&)sKeyMoveMapPartsNrvDisappear = (s32)data_003BE2B0;
}

void initKoopaStateJumpSuperStatics()
{
    (s32&)sKoopaStateJumpSuperNrvStart = (s32)data_003C27A4;
    (s32&)sKoopaStateJumpSuperNrvJump = (s32)data_003C27B4;
    (s32&)sKoopaStateJumpSuperNrvLand = (s32)data_003C27C4;
}

void initProductStateOpeningStatics()
{
    s32 mainPriority = sMainThreadPriority;
    sProductStateOpeningThreadPriorities[0] = mainPriority;
    sProductStateOpeningThreadPriorities[2] = mainPriority + 1;
    sProductStateOpeningThreadPriorities[1] = mainPriority - 1;
    sProductStateOpeningThreadPriorities[4] = mainPriority + 2;
    sProductStateOpeningThreadPriorities[3] = mainPriority + 1;
    sProductStateOpeningThreadPriorities[5] = mainPriority + 2;
    sProductStateOpeningThreadPriorities[6] = mainPriority + 3;
    (s32&)sProductStateOpeningNrvLoadSound = (s32)data_003AE5F4;
    (s32&)sProductStateOpeningNrvLoad = (s32)data_003AE604;
    (s32&)sProductStateOpeningNrvPlay = (s32)data_003AE614;
    (s32&)sProductStateOpeningNrvDestroy = (s32)data_003AE624;
}

void initPunpunStateDownStatics()
{
    (s32&)sPunpunStateDownNrvDown = (s32)data_003C0524;
    (s32&)sPunpunStateDownNrvPressDown = (s32)data_003C0534;
    (s32&)sPunpunStateDownNrvInterval = (s32)data_003C0544;
}

void initSwitchSlideMapPartsStatics()
{
    new ((void*)&sSwitchSlideMapPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sSwitchSlideMapPartsNrvWait) al::NerveAction();
    (s32&)sSwitchSlideMapPartsNrvWait = (s32)data_003BF5EC;
    new ((void*)&sSwitchSlideMapPartsNrvMoveSign) al::NerveAction();
    (s32&)sSwitchSlideMapPartsNrvMoveSign = (s32)data_003BF600;
    new ((void*)&sSwitchSlideMapPartsNrvMove) al::NerveAction();
    (s32&)sSwitchSlideMapPartsNrvMove = (s32)data_003BF614;
    new ((void*)&sSwitchSlideMapPartsNrvStopSign) al::NerveAction();
    (s32&)sSwitchSlideMapPartsNrvStopSign = (s32)data_003BF628;
    new ((void*)&sSwitchSlideMapPartsNrvStop) al::NerveAction();
    (s32&)sSwitchSlideMapPartsNrvStop = (s32)data_003BF63C;
}

void initWindowConfirmSingleStatics()
{
    (s32&)sWindowConfirmSingleNrvAppear = (s32)data_003B2780;
    (s32&)sWindowConfirmSingleNrvWait = (s32)data_003B2790;
    (s32&)sWindowConfirmSingleNrvEnd = (s32)data_003B27A0;
}

void initBgmLineDirectorStatics()
{
    (s32&)sBgmLineDirectorNrvWait = (s32)data_003A8F78;
}

void initBgmDirectorStatics()
{
    new ((void*)data_0042000C) sead::SoundHandle();
    (s32&)data_003E2B38 = (s32)data_003A2AA0;
    (s32&)sBgmDirectorNrvPlay = (s32)data_003A2AB0;
    (s32&)sBgmDirectorNrvPause = (s32)data_003A2AC0;
    (s32&)data_003E2B44 = (s32)data_003A2AD0;
    (s32&)sBgmDirectorNrvStop = (s32)data_003A2AE0;
}

void initHomeNixSignStatics()
{
    (s32&)sHomeNixSignNrvInOut = (s32)data_003A2DA4;
}

// The tag processors that text writers use until they get one of their own.
void initTagProcessorStatics()
{
    s32 wideGuard;
    if ((sTagProcessorGuard & 1) != 0) {
        wideGuard = sWideTagProcessorGuard;
        if ((wideGuard & 1) != 0) return;
    } else if (!__cxa_guard_acquire(&sTagProcessorGuard)) {
        wideGuard = sWideTagProcessorGuard;
        if ((wideGuard & 1) != 0) return;
    } else {
        data_003F3610 = (s32)data_003D92BC;
        wideGuard = sWideTagProcessorGuard;
        if ((wideGuard & 1) != 0) return;
    }
    wideGuard = __cxa_guard_acquire(&sWideTagProcessorGuard);
    if (wideGuard != 0) {
        (s32&)sWideTagProcessor = (s32)data_003D92D4;
        func_00377D98();
    }
}

void initCommandHeadersStatics()
{
    data_003F03F0 = 0xF0202;
    data_003F03F8 = 0xF0205;
    data_003F0400 = 0xF0208;
    s32 v = 0xF0208 | 0xF0208 >> 0x12;
    data_003F0408 = (S_003F0408*)v;
    data_003F0410 = v + 3;
    data_003F0418 = v + 6;
    data_003F0420 = v + 9;
    s32 v2 = v + 9 | v + 9 >> 0x11;
    data_003F0428 = (S_003F0428*)v2;
    data_003F0430 = v2 + 3;
    data_003F0438 = v2 + 6;
    data_003F0440 = v2 + 9;
    s32 v3 = v2 + 9 | v2 + 9 >> 0x12;
    data_003F0448 = (S_003F0448*)v3;
    data_003F0450 = v3 + 3;
    data_003F0458 = (s32)(s32)0x803F0232;
    data_003F0470 = (s32)(s32)0x803F0232;
    data_003F0488 = (s32)(s32)0x803F0232;
    data_003F04A0 = (s32)(s32)0x803F0232;
    data_003F04B8 = (s32)(s32)0x803F0232;
    data_003F04D0 = (s32)(s32)0x803F0232;
    data_003F04E8 = (s32)(s32)0x803F0232;
    data_003F0500 = (s32)(s32)0x803F0232;
    data_003F0518 = (s32)(s32)0x803F0232;
    data_003F0530 = (s32)(s32)0x803F0232;
    data_003F0548 = (s32)(s32)0x803F0232;
}

void initHemiSphereLightTypeInfo()
{
    sHemiSphereLightTypeInfo.mParent = &sLightTypeInfo;
}

void initTypeInfo_0038B334()
{
    sTypeInfo_003F0728.mParent = &sTypeInfo_003EF6C8;
}

void initParticleEmitterTypeInfo()
{
    sParticleEmitterTypeInfo.mParent = &sTransformNodeTypeInfo;
}

void initGyroscopeStatics()
{
    if ((sHidVectorZeroGuard & 1) == 0 && __cxa_guard_acquire(&sHidVectorZeroGuard)) {
        sHidVectorZero.x = 0.0f;
        sHidVectorZero.y = 0.0f;
        sHidVectorZero.z = 0.0f;
    }
    sZeroVector3 = sHidVectorZero;
    if ((sHidDirectionIdentityGuard & 1) == 0 && __cxa_guard_acquire(&sHidDirectionIdentityGuard)) {
        sHidDirectionIdentity.x.x = 1.0f;
        sHidDirectionIdentity.x.y = 0.0f;
        sHidDirectionIdentity.x.z = 0.0f;
        sHidDirectionIdentity.y.x = 0.0f;
        sHidDirectionIdentity.y.y = 1.0f;
        sHidDirectionIdentity.y.z = 0.0f;
        sHidDirectionIdentity.z.x = 0.0f;
        sHidDirectionIdentity.z.y = 0.0f;
        sHidDirectionIdentity.z.z = 1.0f;
    }
    sIdentityDirection = sHidDirectionIdentity;
    sGyroscopeReadyTickLow = 0;
    sGyroscopeReadyTickHigh = 0;
}

void initParticleVertexStartsStatics()
{
    sParticleVertexStarts[0] = 14.0f;
    sParticleVertexStarts[1] = 23.0f;
    sParticleVertexStarts[2] = 32.0f;
    sParticleVertexStarts[3] = 41.0f;
    sParticleVertexStarts[4] = 50.0f;
    sParticleVertexStarts[5] = 59.0f;
    sParticleVertexStarts[6] = 68.0f;
    sParticleVertexStarts[7] = 77.0f;
    sBillboardVertexStarts[1] = 5.0f;
    sBillboardVertexStarts[0] = 0.0f;
    sBillboardVertexStarts[2] = 5.0f;
    sBillboardVertexStarts[3] = 0.0f;
}

void initHardwareManagerStatics()
{
    constructArray((void*)data_00425BE0, (void*)&construct<S_0010CAB0>, 8, 7);
    data_00425C18 = 0;
    data_00425C1C = 0;
    data_00425C20 = 0;
    (s32&)sBiquadFilterLpf = (s32)data_003D8E0C;
    (s32&)sBiquadFilterHpf = (s32)data_003D8DF8;
    (s32&)sBiquadFilterBpf512 = (s32)data_003D8E20;
    (s32&)sBiquadFilterBpf1024 = (s32)data_003D8E50;
    (s32&)sBiquadFilterBpf2048 = (s32)data_003D8E64;
    __aeabi_atexit();
}

void initAttackRevolvingPanelStatics()
{
    (s32&)sAttackRevolvingPanelNrvWait = (s32)data_003BCE2C;
    (s32&)sAttackRevolvingPanelNrvRotate = (s32)data_003BCE3C;
}

void initBlockDragonStatics()
{
    (s32&)sBlockDragonNrvWait = (s32)data_003BA594;
    (s32&)sBlockDragonNrvMove = (s32)data_003BA5A4;
    (s32&)sBlockDragonNrvDown = (s32)data_003BA5B4;
    sPopCoinOffset.x = 0.0f;
    sPopCoinOffset.y = 0.0f;
    sPopCoinOffset.z = 0.0f;
    sCountUpCoinOffset.x = 0.0f;
    sCountUpCoinOffset.y = 150.0f;
    sCountUpCoinOffset.z = 0.0f;
}

void initBombHeiTailGeneratorStatics()
{
    (s32&)sBombHeiTailGeneratorNrvWait = (s32)data_003BA858;
    (s32&)sBombHeiTailGeneratorNrvGenerate = (s32)data_003BA868;
}

void initCameraDashAngleTunerStatics()
{
    (s32&)sCameraDashAngleTunerNrvWait = (s32)data_003A8904;
    (s32&)sCameraDashAngleTunerNrvDashStart = (s32)data_003A8914;
    (s32&)sCameraDashAngleTunerNrvDash = (s32)data_003A8924;
    (s32&)sCameraDashAngleTunerNrvDashEnd = (s32)data_003A8934;
}

void initPropellerCameraStatics()
{
    (s32&)sPropellerCameraNrvWait = (s32)data_003ADDE4;
    (s32&)sPropellerCameraNrvStandBy = (s32)data_003ADDF4;
    (s32&)sPropellerCameraNrvAir = (s32)data_003ADE04;
    (s32&)sPropellerCameraNrvFlyStart = (s32)data_003ADE14;
    (s32&)sPropellerCameraNrvFly = (s32)data_003ADE24;
    (s32&)sPropellerCameraNrvFallStart = (s32)data_003ADE34;
    (s32&)sPropellerCameraNrvFall = (s32)data_003ADE44;
    (s32&)sPropellerCameraNrvEnd = (s32)data_003ADE54;
}

void initDemoLuigiLetterStatics()
{
    (s32&)sDemoLuigiLetterNrvCut = (s32)data_003B8DC8;
    (s32&)sDemoLuigiLetterNrvPhoto = (s32)data_003B8DD8;
    (s32&)sDemoLuigiLetterNrvEnd = (s32)data_003B8DE8;
}

void initDemoLuigiRescueStatics()
{
    (s32&)sDemoLuigiRescueNrvCut = (s32)data_003B8DF8;
}

void initEffectObjWaterColumnStatics()
{
    (s32&)sEffectObjWaterColumnNrvAppear = (s32)data_003B149C;
}

void initGeneratorBoxHopChildStatics()
{
    (s32&)sGeneratorBoxHopChildNrvAppear = (s32)data_003BDCE0;
    (s32&)sGeneratorBoxHopChildNrvDisappear = (s32)data_003BDCF0;
    (s32&)sGeneratorBoxHopChildNrvWait = (s32)data_003BDD00;
}

void initKoopaStateDashAttackStatics()
{
    (s32&)sKoopaStateDashAttackNrvAttack = (s32)data_003C249C;
    (s32&)sKoopaStateDashAttackNrvEnd = (s32)data_003C24AC;
}

void initKoopaStateDemoBattleMiddleStatics()
{
    (s32&)sKoopaStateDemoBattleMiddleNrvRoar = (s32)data_003C1B78;
}

void initButtonHoldStatics()
{
    (s32&)sButtonHoldNrvWait = (s32)data_003B984C;
    (s32&)sButtonHoldNrvPush = (s32)data_003B985C;
    (s32&)sButtonHoldNrvPushByCode = (s32)data_003B986C;
    (s32&)sButtonHoldNrvDisable = (s32)data_003B987C;
}

void initButtonDecideStatics()
{
    (s32&)sButtonAppearNrvAppear = (s32)data_003B98D8;
    (s32&)sButtonDecideNrvWait = (s32)data_003B98E8;
    (s32&)sButtonDecideNrvPush = (s32)data_003B98F8;
    (s32&)sButtonDecideNrvPushOut = (s32)data_003B9908;
    (s32&)sButtonDecideNrvDecide = (s32)data_003B9918;
    (s32&)sButtonDecideNrvDecideEnd = (s32)data_003B9928;
    (s32&)sButtonDecideNrvDisable = (s32)data_003B9938;
}

// Which figure the player has after damage, and after getting an item (by the item's figure and the player's).
void initFigureAfterDamageStatics()
{
    sFigureAfterDamage[0] = cPlayerFigure_Mini;
    sFigureAfterDamage[1] = cPlayerFigure_Mini;
    sFigureAfterDamage[2] = cPlayerFigure_Super;
    sFigureAfterDamage[3] = cPlayerFigure_Super;
    sFigureAfterDamage[4] = cPlayerFigure_Super;
    sFigureAfterDamage[5] = cPlayerFigure_Super;
    sFigureAfterDamage[6] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[0] = cPlayerFigure_Super;
    sFigureAfterGetItem[1] = cPlayerFigure_Super;
    sFigureAfterGetItem[2] = cPlayerFigure_Fire;
    sFigureAfterGetItem[3] = cPlayerFigure_RaccoonDog;
    sFigureAfterGetItem[4] = cPlayerFigure_Boomerang;
    sFigureAfterGetItem[5] = cPlayerFigure_RaccoonDogSpecial;
    sFigureAfterGetItem[6] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[7] = cPlayerFigure_Mini;
    sFigureAfterGetItem[8] = cPlayerFigure_Mini;
    sFigureAfterGetItem[9] = cPlayerFigure_Super;
    sFigureAfterGetItem[10] = cPlayerFigure_Super;
    sFigureAfterGetItem[11] = cPlayerFigure_Super;
    sFigureAfterGetItem[12] = cPlayerFigure_Super;
    sFigureAfterGetItem[13] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[14] = cPlayerFigure_Fire;
    sFigureAfterGetItem[15] = cPlayerFigure_Fire;
    sFigureAfterGetItem[16] = cPlayerFigure_Fire;
    sFigureAfterGetItem[17] = cPlayerFigure_Fire;
    sFigureAfterGetItem[18] = cPlayerFigure_Fire;
    sFigureAfterGetItem[19] = cPlayerFigure_Fire;
    sFigureAfterGetItem[20] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[21] = cPlayerFigure_RaccoonDog;
    sFigureAfterGetItem[22] = cPlayerFigure_RaccoonDog;
    sFigureAfterGetItem[23] = cPlayerFigure_RaccoonDog;
    sFigureAfterGetItem[24] = cPlayerFigure_RaccoonDog;
    sFigureAfterGetItem[25] = cPlayerFigure_RaccoonDog;
    sFigureAfterGetItem[26] = cPlayerFigure_RaccoonDog;
    sFigureAfterGetItem[27] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[28] = cPlayerFigure_Boomerang;
    sFigureAfterGetItem[29] = cPlayerFigure_Boomerang;
    sFigureAfterGetItem[30] = cPlayerFigure_Boomerang;
    sFigureAfterGetItem[31] = cPlayerFigure_Boomerang;
    sFigureAfterGetItem[32] = cPlayerFigure_Boomerang;
    sFigureAfterGetItem[33] = cPlayerFigure_Boomerang;
    sFigureAfterGetItem[34] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[35] = cPlayerFigure_RaccoonDogSpecial;
    sFigureAfterGetItem[36] = cPlayerFigure_RaccoonDogSpecial;
    sFigureAfterGetItem[37] = cPlayerFigure_RaccoonDogSpecial;
    sFigureAfterGetItem[38] = cPlayerFigure_RaccoonDogSpecial;
    sFigureAfterGetItem[39] = cPlayerFigure_RaccoonDogSpecial;
    sFigureAfterGetItem[40] = cPlayerFigure_RaccoonDogSpecial;
    sFigureAfterGetItem[41] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[42] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[43] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[44] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[45] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[46] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[47] = cPlayerFigure_RaccoonDogWhite;
    sFigureAfterGetItem[48] = cPlayerFigure_RaccoonDogWhite;
}

void initPlayerBoomerangAttackInfoStatics()
{
    sPlayerBoomerangAttackInfo.mFigure = cPlayerFigure_Boomerang;
}

void initEnemyStateAirDamageStatics()
{
    (s32&)sEnemyStateAirDamageNrvStart = (s32)data_003C29E8;
    (s32&)sEnemyStateAirDamageNrvFall = (s32)data_003C29F8;
    (s32&)sEnemyStateAirDamageNrvLand = (s32)data_003C2A08;
    (s32&)sEnemyStateAirDamageNrvLandDie = (s32)data_003C2A18;
    (s32&)sEnemyStateAirDamageNrvFallOnActor = (s32)data_003C2A28;
}

void initPunpunStateShellAttackStatics()
{
    (s32&)sPunpunStateShellAttackNrvChangeShell = (s32)data_003C2234;
    (s32&)sPunpunStateShellAttackNrvSpinSign = (s32)data_003C2244;
    (s32&)sPunpunStateShellAttackNrvJumpStart = (s32)data_003C2254;
    (s32&)sPunpunStateShellAttackNrvJump = (s32)data_003C2264;
    (s32&)sPunpunStateShellAttackNrvAirWait = (s32)data_003C2274;
    (s32&)sPunpunStateShellAttackNrvFall = (s32)data_003C2284;
    (s32&)sPunpunStateShellAttackNrvLand = (s32)data_003C2294;
    (s32&)sPunpunStateShellAttackNrvBrake = (s32)data_003C22A4;
    (s32&)sPunpunStateShellAttackNrvRecoverShellStart = (s32)data_003C22B4;
    (s32&)sPunpunStateShellAttackNrvRecoverShell = (s32)data_003C22C4;
}

void initRollingShakeMapPartsStatics()
{
    (s32&)sRollingShakeMapPartsNrvWait = (s32)data_003BF17C;
    (s32&)sRollingShakeMapPartsNrvShake = (s32)data_003BF18C;
}

void initStartEventFirstStageStatics()
{
    (s32&)sStartEventFirstStageNrvStandBy = (s32)data_003B91F0;
    (s32&)sStartEventFirstStageNrvDemo = (s32)data_003B9200;
    (s32&)sStartEventFirstStageNrvEnd = (s32)data_003B9210;
}

void initSwitchRotateMapPartsStatics()
{
    (s32&)sSwitchRotateMapPartsNrvWait = (s32)data_003BF58C;
    (s32&)sSwitchRotateMapPartsNrvMove = (s32)data_003BF59C;
}

void initAnimInterpolatorTypeInfo()
{
    sAnimInterpolatorTypeInfo.mParent = &sAnimBlenderTypeInfo;
}

void initBasicSkeletonTypeInfo()
{
    sBasicSkeletonTypeInfo.mParent = &sSkeletonTypeInfo;
}

void initTextWorkBufferStatics()
{
    data_00426020 = (S_00426020*)data_00426028;
    data_00426024 = 0x400;
    data_00426020->unk3FF = 0;
    data_00426020->unk0 = 0;
    (s32&)sTextWorkBuffer = (s32)data_003D9C94;
    new ((void*)&sTextWorkMutex) sead::Mutex();
    __aeabi_atexit();
}

void initBunbunAndPunpunTagObjStatics()
{
    (s32&)sBunbunAndPunpunTagObjNrvStandBy = (s32)data_003BA26C;
    (s32&)sBunbunAndPunpunTagObjNrvDemo = (s32)data_003BA27C;
    (s32&)sBunbunAndPunpunTagObjNrvBattle = (s32)data_003BA28C;
    (s32&)sBunbunAndPunpunTagObjNrvBattleBunbun = (s32)data_003BA29C;
    (s32&)sBunbunAndPunpunTagObjNrvBattlePunpun = (s32)data_003BA2AC;
}

void initBunbunStateSpinAttackStatics()
{
    (s32&)sBunbunStateSpinAttackNrvAttackSign = (s32)data_003C0464;
    (s32&)sBunbunStateSpinAttackNrvAttackStart = (s32)data_003C0474;
    (s32&)sBunbunStateSpinAttackNrvAttack = (s32)data_003C0484;
    (s32&)sBunbunStateSpinAttackNrvAttackEnd = (s32)data_003C0494;
}

void initCoinRailMoveGeneratorStatics()
{
    (s32&)sCoinRailMoveGeneratorNrvDelay = (s32)data_003BD5FC;
    (s32&)sCoinRailMoveGeneratorNrvMove = (s32)data_003BD60C;
}

void initCollapseBreakMapPartsStatics()
{
    new ((void*)&sCollapseBreakMapPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sCollapseBreakMapPartsNrvWait) al::NerveAction();
    (s32&)sCollapseBreakMapPartsNrvWait = (s32)data_003BD7C4;
    new ((void*)&sCollapseBreakMapPartsNrvSign) al::NerveAction();
    (s32&)sCollapseBreakMapPartsNrvSign = (s32)data_003BD7D8;
    new ((void*)&sCollapseBreakMapPartsNrvFall) al::NerveAction();
    (s32&)sCollapseBreakMapPartsNrvFall = (s32)data_003BD7EC;
    new ((void*)&sCollapseBreakMapPartsNrvBreak) al::NerveAction();
    (s32&)sCollapseBreakMapPartsNrvBreak = (s32)data_003BD800;
}

void initCourseMiniatureStatics()
{
    (s32&)sCourseMiniatureNrvWait = (s32)data_003BA498;
    (s32&)sCourseMiniatureNrvOpenBox = (s32)data_003BA4A8;
    (s32&)sCourseMiniatureNrvOpen = (s32)data_003BA4B8;
    (s32&)sCourseMiniatureNrvReaction = (s32)data_003BA4C8;
}

void initEffectObjBreathBubbleStatics()
{
    sBreathBubbleTopOffset.x = 0.0f;
    sBreathBubbleTopOffset.y = 150.0f;
    sBreathBubbleTopOffset.z = 0.0f;
    (s32&)sEffectObjBreathBubbleNrvBubble = (s32)data_003B1470;
    (s32&)sEffectObjBreathBubbleNrvRipple = (s32)data_003B1480;
}

void initEnemyStatePressDownStatics()
{
    (s32&)sEnemyStatePressDownNrvPressDown = (s32)data_003C081C;
    sEnemyStatePressDownParamDefault.unk0 = 3.5f;
    sEnemyStatePressDownParamDefault.mVelocityScale = 0.98f;
    sEnemyStatePressDownParamDefault.mGravityAccel = 0.87f;
    sEnemyStatePressDownParamDefault.mGroundStep = 3;
    sEnemyStatePressDownParamDefault.mDownStep = 0xD;
    sEnemyStatePressDownParamDefault.mPlayerOffsetY = 0.0f;
}

void initGroundRiserAttachmentStatics()
{
    (s32&)sGroundRiserAttachmentNrvWaitBlock = (s32)data_003BDFC4;
    (s32&)sGroundRiserAttachmentNrvAppear = (s32)data_003BDFD4;
    (s32&)sGroundRiserAttachmentNrvWait = (s32)data_003BDFE4;
    (s32&)sGroundRiserAttachmentNrvRise = (s32)data_003BDFF4;
    (s32&)sGroundRiserAttachmentNrvRiseEnd = (s32)data_003BE004;
    (s32&)sGroundRiserAttachmentNrvTop = (s32)data_003BE014;
    (s32&)sGroundRiserAttachmentNrvFall = (s32)data_003BE024;
}

void initHammerBrosStateAttackStatics()
{
    (s32&)sHammerBrosStateAttackNrvAttack = (s32)data_003C08E8;
    (s32&)sHammerBrosStateAttackNrvAttack2nd = (s32)data_003C08F8;
    (s32&)sHammerBrosStateAttackNrvAttackEnd = (s32)data_003C0908;
    (s32&)sHammerBrosStateAttackNrvAttack2ndEnd = (s32)data_003C0918;
    (s32&)sHammerBrosStateAttackNrvInterval = (s32)data_003C0928;
    (s32&)sHammerBrosStateAttackNrvAfterAttack = (s32)data_003C0938;
}

void initPhotoListUpdaterStatics()
{
    copy<2>((void*)sPhotoListEnterFuncs, (void*)data_003B6548);
    s32 v = data_003B6554;
    sPhotoListEnterFuncs[2] = data_003B6550;
    sPhotoListEnterFuncs[3] = v;
    s32 v2 = data_003B655C;
    sPhotoListEnterFuncs[4] = data_003B6558;
    sPhotoListEnterFuncs[5] = v2;
    copy<2>((void*)data_0042AF80, (void*)data_003B6560);
    copy<2>((void*)sPhotoListExitFuncs, (void*)data_003B6568);
    s32 v3 = data_003B6574;
    sPhotoListExitFuncs[2] = data_003B6570;
    sPhotoListExitFuncs[3] = v3;
    s32 v4 = data_003B657C;
    sPhotoListExitFuncs[4] = data_003B6578;
    sPhotoListExitFuncs[5] = v4;
    copy<2>((void*)data_0042AFA0, (void*)data_003B6580);
    copy<2>((void*)sPhotoListUpdateFuncs, (void*)data_003B6588);
    s32 v5 = data_003B6594;
    sPhotoListUpdateFuncs[2] = data_003B6590;
    sPhotoListUpdateFuncs[3] = v5;
    s32 v6 = data_003B659C;
    sPhotoListUpdateFuncs[4] = data_003B6598;
    sPhotoListUpdateFuncs[5] = v6;
    s32 v7 = data_003B65A4;
    sPhotoListUpdateFuncs[6] = data_003B65A0;
    sPhotoListUpdateFuncs[7] = v7;
}

void initKoopaStateDemoBattleStartStatics()
{
    (s32&)sKoopaStateDemoBattleStartNrvStart = (s32)data_003C1C4C;
    (s32&)sKoopaStateDemoBattleStartNrvRoar = (s32)data_003C1C5C;
    (s32&)sKoopaStateDemoBattleStartNrvEnd = (s32)data_003C1C6C;
}

void initPukupukuFromGeneratorStatics()
{
    (s32&)sPukupukuFromGeneratorNrvAppear = (s32)data_003C0CD8;
    (s32&)sPukupukuFromGeneratorNrvMove = (s32)data_003C0CE8;
    (s32&)sPukupukuFromGeneratorNrvDisappear = (s32)data_003C0CF8;
    (s32&)sPukupukuFromGeneratorNrvPressDown = (s32)data_003C0D08;
    (s32&)sPukupukuFromGeneratorNrvHipDropDown = (s32)data_003C0D18;
    (s32&)sPukupukuFromGeneratorNrvBlowDown = (s32)data_003C0D28;
}

void initPunpunStageDamageFireStatics()
{
    (s32&)sPunpunStageDamageFireNrvWait = (s32)data_003BA454;
}

void initPunpunStateDemoAppearStatics()
{
    (s32&)sPunpunStateDemoAppearNrvWaitPuppet = (s32)data_003C0504;
    (s32&)sPunpunStateDemoAppearNrvDemo = (s32)data_003C0514;
}
