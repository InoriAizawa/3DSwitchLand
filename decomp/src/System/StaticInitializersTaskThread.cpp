#include "System/StaticInitializersTaskThread.hpp"

#include "Boss/BunbunMysteryBox.hpp"
#include "Boss/KoopaBattleVibration.hpp"
#include "Boss/KoopaSequenceLv1.hpp"
#include "Boss/KoopaSequenceLv2.hpp"
#include "Boss/KoopaSequenceLv3Parts.hpp"
#include "Boss/KoopaStateHipDrop.hpp"
#include "Boss/KoopaStateTailAttack.hpp"
#include "Boss/KoopaStateTailAttackNrvUnused.hpp"
#include "Boss/KoopaStateThrowBarrel.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Demo/DemoOpening.hpp"
#include "Enemy/BombHeiGenerator.hpp"
#include "Enemy/HammerBrosHammerParts.hpp"
#include "Enemy/KuriboTailSearch.hpp"
#include "Enemy/KuriboTowerStack.hpp"
#include "Enemy/PukupukuLoopRail.hpp"
#include "Enemy/RailPointList.hpp"
#include "Enemy/WalkerStateAttack.hpp"
#include "Enemy/WalkerStateChase.hpp"
#include "Enemy/WalkerStateFind.hpp"
#include "Item/ItemStateAppearTakeOutParts.hpp"
#include "Item/ItemStateMove.hpp"
#include "Item/ItemStateScale.hpp"
#include "Item/SuperLeafSpecial.hpp"
#include "Layout/ButtonLuigiParts.hpp"
#include "Layout/CounterMarioInfo.hpp"
#include "Layout/CourseSelectFrameCourse.hpp"
#include "Layout/CourseSelectMarioParts.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Collision/CollisionPartsKeeperOctree.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ButtonLuigiNrvEnd.hpp"
#include "Library/Nerve/CollapseMapPartsNrvFall.hpp"
#include "Library/Nerve/CourseSelectMarioNrvEnd.hpp"
#include "Library/Nerve/DemoEndRollNrvCloseWipe.hpp"
#include "Library/Nerve/DemoEndRollNrvCompletePhoto.hpp"
#include "Library/Nerve/DemoEndRollNrvFadeOut.hpp"
#include "Library/Nerve/DemoEndRollNrvFin.hpp"
#include "Library/Nerve/DemoEndRollNrvLetter.hpp"
#include "Library/Nerve/GoAndReturnPartsNrvActivate.hpp"
#include "Library/Nerve/GoAndReturnPartsNrvGo.hpp"
#include "Library/Nerve/GoAndReturnPartsNrvGoEnd.hpp"
#include "Library/Nerve/GoAndReturnPartsNrvReturn.hpp"
#include "Library/Nerve/GoAndReturnPartsNrvReturnEnd.hpp"
#include "Library/Nerve/KoopaCollapseStepNrvFallWait.hpp"
#include "Library/Nerve/KoopaCollapseStepNrvSign.hpp"
#include "Library/Nerve/KoopaCollapseStepNrvSignWait.hpp"
#include "Library/Nerve/KoopaCollapseStepNrvSink.hpp"
#include "Library/Nerve/NerveAction.hpp"
#include "Library/Nerve/PatapataWingWarperNrvStart.hpp"
#include "Library/Nerve/RailMoveMapPartsNrvMoveSign.hpp"
#include "Library/Nerve/StageSceneNrvPause.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvClimb.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvLand.hpp"
#include "Library/Nerve/WalkerStateChaseNrvChase.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/GxlowCommands.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/S_0041D1B8.hpp"
#include "Library/Nn/SndVoiceImpl.hpp"
#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SoundInstanceManager.hpp"
#include "Library/Nw/SoundPlayer.hpp"
#include "Library/Sead/AssertEventTypes.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/CopyString.hpp"
#include "MapObj/BlockQuestionFlying.hpp"
#include "MapObj/BlockQuestionLong.hpp"
#include "MapObj/BlockStateCoin10.hpp"
#include "MapObj/BlockStateCoin10ReceiveMsg.hpp"
#include "MapObj/BlockTransparent.hpp"
#include "MapObj/BoneRollerCoaster.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/CollapseMapPartsFallSign.hpp"
#include "MapObj/CourseRoad.hpp"
#include "MapObj/CourseSelectWorldOpenRoad.hpp"
#include "MapObj/CourseSelectWorldParts.hpp"
#include "MapObj/GeneratorBox.hpp"
#include "MapObj/GeneratorEnemy.hpp"
#include "MapObj/GoAndReturnPartsParts.hpp"
#include "MapObj/KoopaPillarBreakModel.hpp"
#include "MapObj/NoteObjGeneratorNrvDisappearTypes.hpp"
#include "MapObj/NoteObjGeneratorNrvMoveTypes.hpp"
#include "MapObj/NoteObjGeneratorNrvSuccessTypes.hpp"
#include "MapObj/TreeAParts.hpp"
#include "Npc/KinopioTelescope.hpp"
#include "Npc/KinopioTelescopeThrowItem.hpp"
#include "Player/PatapataWingWarperWarp.hpp"
#include "Player/PlayerBindEndParam.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "Raw.hpp"
#include "Scene/KinopioHouseSceneParts.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDatabaseLoad.hpp"
#include "System/S_0042AB04.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "Types.hpp"

extern s32 data_003A2780;
extern u8 data_003AE0D8[];
extern u8 data_003AE0E8[];
extern u8 data_003AE0F8[];
extern u8 data_003AE108[];
extern u8 data_003AE118[];
extern u8 data_003B1894[];
extern u8 data_003B18A4[];
extern u8 data_003B18B4[];
extern u8 data_003B18C4[];
extern u8 data_003B18D4[];
extern u8 data_003B18E4[];
extern u8 data_003B18F4[];
extern u8 data_003B1904[];
extern u8 data_003B1914[];
extern u8 data_003B1B0C[];
extern u8 data_003B1B1C[];
extern u8 data_003B1B2C[];
extern u8 data_003B1B3C[];
extern u8 data_003B1B4C[];
extern u8 data_003B1B5C[];
extern u8 data_003B1B6C[];
extern u8 data_003B1B7C[];
extern u8 data_003B1B8C[];
extern u8 data_003B1B9C[];
extern u8 data_003B1BAC[];
extern u8 data_003B1BBC[];
extern u8 data_003B1BCC[];
extern u8 data_003B2210[];
extern u8 data_003B2220[];
extern u8 data_003B2230[];
extern u8 data_003B2240[];
extern u8 data_003B2250[];
extern u8 data_003B24EC[];
extern u8 data_003B24FC[];
extern u8 data_003B250C[];
extern u8 data_003B251C[];
extern u8 data_003B6B40[];
extern u8 data_003B6B50[];
extern u8 data_003B6B60[];
extern u8 data_003B7424[];
extern u8 data_003B7434[];
extern u8 data_003B7444[];
extern u8 data_003B7454[];
extern u8 data_003B7464[];
extern u8 data_003B7474[];
extern u8 data_003B7D1C[];
extern u8 data_003B7D2C[];
extern u8 data_003B7D3C[];
extern u8 data_003B7D4C[];
extern u8 data_003B7D5C[];
extern u8 data_003B7D78[];
extern u8 data_003B7D88[];
extern u8 data_003B7D98[];
extern u8 data_003B7DA8[];
extern u8 data_003B7E08[];
extern u8 data_003B7E18[];
extern u8 data_003B7E28[];
extern u8 data_003B7E38[];
extern u8 data_003B8B30[];
extern u8 data_003B8B40[];
extern u8 data_003B8B50[];
extern u8 data_003B8B9C[];
extern u8 data_003B8C90[];
extern u8 data_003B8CA0[];
extern u8 data_003B8CB0[];
extern u8 data_003B8CC0[];
extern u8 data_003B8CD0[];
extern u8 data_003B8CE0[];
extern u8 data_003B8CF0[];
extern u8 data_003B8D00[];
extern u8 data_003B8D10[];
extern u8 data_003B8D20[];
extern u8 data_003B8D30[];
extern u8 data_003B8E1C[];
extern u8 data_003B8E2C[];
extern u8 data_003B8E3C[];
extern u8 data_003B8E4C[];
extern u8 data_003B8E5C[];
extern u8 data_003B8E6C[];
extern u8 data_003B8E7C[];
extern u8 data_003B9380[];
extern u8 data_003B9390[];
extern u8 data_003B93A0[];
extern u8 data_003B93C0[];
extern u8 data_003BA2D4[];
extern u8 data_003BA2E4[];
extern u8 data_003BA2F4[];
extern u8 data_003BA304[];
extern u8 data_003BA314[];
extern u8 data_003BA324[];
extern u8 data_003BA464[];
extern u8 data_003BA474[];
extern u8 data_003BA750[];
extern u8 data_003BBCD4[];
extern u8 data_003BBCE4[];
extern u8 data_003BBCF4[];
extern u8 data_003BBD04[];
extern u8 data_003BBD14[];
extern u8 data_003BBD24[];
extern u8 data_003BBD34[];
extern u8 data_003BBD44[];
extern u8 data_003BBD54[];
extern u8 data_003BBD64[];
extern u8 data_003BBD74[];
extern u8 data_003BBD84[];
extern u8 data_003BBD94[];
extern u8 data_003BC338[];
extern u8 data_003BC348[];
extern u8 data_003BC358[];
extern u8 data_003BC368[];
extern u8 data_003BC378[];
extern u8 data_003BC388[];
extern u8 data_003BC398[];
extern u8 data_003BC3A8[];
extern u8 data_003BD184[];
extern u8 data_003BD194[];
extern u8 data_003BD1CC[];
extern u8 data_003BD1DC[];
extern u8 data_003BD218[];
extern u8 data_003BD228[];
extern u8 data_003BD238[];
extern u8 data_003BD248[];
extern u8 data_003BD258[];
extern u8 data_003BD5CC[];
extern u8 data_003BD5DC[];
extern u8 data_003BD5EC[];
extern u8 data_003BD854[];
extern u8 data_003BD868[];
extern u8 data_003BD87C[];
extern u8 data_003BD890[];
extern u8 data_003BD8A4[];
extern u8 data_003BDDB4[];
extern u8 data_003BDDC8[];
extern u8 data_003BDDDC[];
extern u8 data_003BDDF0[];
extern u8 data_003BDE04[];
extern u8 data_003BDE18[];
extern u8 data_003BE49C[];
extern u8 data_003BE4B0[];
extern u8 data_003BE4C4[];
extern u8 data_003BE4D8[];
extern u8 data_003BE4EC[];
extern u8 data_003BE500[];
extern u8 data_003BEB44[];
extern u8 data_003BEB58[];
extern u8 data_003BEB6C[];
extern u8 data_003BEB80[];
extern u8 data_003BF068[];
extern u8 data_003BF07C[];
extern u8 data_003BF090[];
extern u8 data_003C0400[];
extern u8 data_003C08B8[];
extern u8 data_003C08C8[];
extern u8 data_003C0B00[];
extern u8 data_003C0B10[];
extern u8 data_003C0B20[];
extern u8 data_003C0B30[];
extern u8 data_003C0B40[];
extern u8 data_003C0B50[];
extern u8 data_003C0B60[];
extern u8 data_003C0B70[];
extern u8 data_003C0B80[];
extern u8 data_003C0B90[];
extern u8 data_003C0BA0[];
extern u8 data_003C0BB0[];
extern u8 data_003C1108[];
extern u8 data_003C1118[];
extern u8 data_003C1128[];
extern u8 data_003C1138[];
extern u8 data_003C1148[];
extern u8 data_003C1188[];
extern u8 data_003C1198[];
extern u8 data_003C1344[];
extern u8 data_003C1354[];
extern u8 data_003C1364[];
extern u8 data_003C1374[];
extern u8 data_003C1384[];
extern u8 data_003C1394[];
extern u8 data_003C13A4[];
extern u8 data_003C13B4[];
extern u8 data_003C13C4[];
extern u8 data_003C13D4[];
extern u8 data_003C13E4[];
extern u8 data_003C13F4[];
extern u8 data_003C1404[];
extern u8 data_003C1414[];
extern u8 data_003C154C[];
extern u8 data_003C155C[];
extern u8 data_003C156C[];
extern u8 data_003C157C[];
extern u8 data_003C158C[];
extern u8 data_003C159C[];
extern u8 data_003C15AC[];
extern u8 data_003C15BC[];
extern u8 data_003C15CC[];
extern u8 data_003C15DC[];
extern u8 data_003C15EC[];
extern u8 data_003C15FC[];
extern u8 data_003C160C[];
extern u8 data_003C161C[];
extern u8 data_003C162C[];
extern u8 data_003C1840[];
extern u8 data_003C1850[];
extern u8 data_003C1860[];
extern u8 data_003C1870[];
extern u8 data_003C1880[];
extern u8 data_003C1890[];
extern u8 data_003C18A0[];
extern u8 data_003C18B0[];
extern u8 data_003C18C0[];
extern u8 data_003C18D0[];
extern u8 data_003C18E0[];
extern u8 data_003C18F0[];
extern u8 data_003C1900[];
extern u8 data_003C1910[];
extern u8 data_003C1920[];
extern u8 data_003C1930[];
extern u8 data_003C1940[];
extern u8 data_003C1950[];
extern u8 data_003C196C[];
extern u8 data_003C197C[];
extern u8 data_003C198C[];
extern u8 data_003C199C[];
extern u8 data_003C19AC[];
extern u8 data_003C19BC[];
extern u8 data_003C19CC[];
extern u8 data_003C19DC[];
extern u8 data_003C19F8[];
extern u8 data_003C1A08[];
extern u8 data_003C1A18[];
extern u8 data_003C1A28[];
extern u8 data_003C1A38[];
extern u8 data_003C1A48[];
extern u8 data_003C1A58[];
extern u8 data_003C1A68[];
extern u8 data_003C1A78[];
extern u8 data_003C1A94[];
extern u8 data_003C1AA4[];
extern u8 data_003C1AB4[];
extern u8 data_003C1AC4[];
extern u8 data_003C1AD4[];
extern u8 data_003C1AE4[];
extern u8 data_003C1AF4[];
extern u8 data_003C1B04[];
extern u8 data_003C1B14[];
extern u8 data_003C1B24[];
extern u8 data_003C1B48[];
extern u8 data_003C1B58[];
extern u8 data_003C1D28[];
extern u8 data_003C1D38[];
extern u8 data_003C1D48[];
extern u8 data_003C23A8[];
extern u8 data_003C23B8[];
extern u8 data_003C23C8[];
extern u8 data_003C240C[];
extern u8 data_003C241C[];
extern u8 data_003C242C[];
extern u8 data_003D0D5C[];
extern u8 data_003D588C[];
extern u8 data_003D589C[];
extern u8 data_003DA24C[];
extern s32 data_003E26AC;
extern s32 sMonths[12];
extern ButtonLuigiNrvEnd sButtonLuigiNrvEnd;
extern CourseSelectMarioNrvEnd sCourseSelectMarioNrvEnd;
extern nw::ut::internal::RuntimeTypeInfo sTypeInfo_003F1AC4;
extern CollapseMapPartsNrvFall sCollapseMapPartsNrvFall;
extern GoAndReturnPartsNrvActivate sGoAndReturnPartsNrvActivate;
extern GoAndReturnPartsNrvGo sGoAndReturnPartsNrvGo;
extern GoAndReturnPartsNrvGoEnd sGoAndReturnPartsNrvGoEnd;
extern GoAndReturnPartsNrvReturn sGoAndReturnPartsNrvReturn;
extern GoAndReturnPartsNrvReturnEnd sGoAndReturnPartsNrvReturnEnd;
extern KoopaCollapseStepNrvSignWait sKoopaCollapseStepNrvSignWait;
extern KoopaCollapseStepNrvSign sKoopaCollapseStepNrvSign;
extern KoopaCollapseStepNrvFallWait sKoopaCollapseStepNrvFallWait;
extern KoopaCollapseStepNrvSink sKoopaCollapseStepNrvSink;
extern NrvNoteObjGenerator::NoteObjGeneratorNrvMove sNoteObjGeneratorNrvMove;
extern NrvNoteObjGenerator::NoteObjGeneratorNrvDisappear sNoteObjGeneratorNrvDisappear;
extern NrvNoteObjGenerator::NoteObjGeneratorNrvSuccess sNoteObjGeneratorNrvSuccess;
extern RailMoveMapPartsNrvMoveSign sRailMoveMapPartsNrvMoveSign;
extern C_003C1B58 data_003F3364;
extern s32 data_0041D1A4;
extern s32 data_0041D1A8;
extern s32 data_0041D1AC;
extern s32 data_0041D1DC;
extern s32 data_0041D1E0;
extern s32 data_0041D1E4;
extern s32 data_0041D1E8;
extern s32 data_0041D1EC;
extern s32 data_0041D1F0;
extern s32 data_0041D1F4;
extern u8 data_0041D1F8;
extern s32 data_0041D1FC;
extern u8 data_0041D200;
extern s32 data_0041D20C;
extern s32 data_0041D218;
extern s32 data_0041D21C;
extern u8 data_0041D220;
extern sead::AssertEvent sAssertEvent;
extern al::KCHitInfo sKCHitInfos[128];
extern u8 data_00428EE8[];
extern s32 data_0042AB00;
extern S_0042AB04* data_0042AB04;
extern s32 data_0042AB08;
extern u8 data_0042AB0C[];
extern u8 data_00430284[];
extern u8 data_004302B0[];
extern f32 data_00430440;
extern f32 data_00430444;
extern f32 data_00430448;

void initTaskThreadStatics()
{
    sTaskThreadStack.mAddress = 0;
    sTaskThreadStack.mSize = 0;
    __aeabi_atexit();
}

void initStreamSoundTypeInfo()
{
    sStreamSoundTypeInfo.mParent = &sBasicSoundTypeInfo;
}

void initBlockTransparentStatics()
{
    (s32&)sBlockTransparentNrvWait = (s32)data_003BD1CC;
    (s32&)sBlockTransparentNrvBlockItem = (s32)data_003BD1DC;
}

void initBombHeiGeneratorStatics()
{
    (s32&)sBombHeiGeneratorNrvGenerate = (s32)data_003BA750;
}

void initBunbunMysteryBoxStatics()
{
    (s32&)sBunbunMysteryBoxNrvWait = (s32)data_003BA2D4;
    (s32&)sBunbunMysteryBoxNrvSpinAttack = (s32)data_003BA2E4;
    (s32&)sBunbunMysteryBoxNrvTired = (s32)data_003BA2F4;
    (s32&)sBunbunMysteryBoxNrvPressDown = (s32)data_003BA304;
    (s32&)sBunbunMysteryBoxNrvFireBallDown = (s32)data_003BA314;
    (s32&)sBunbunMysteryBoxNrvTailDown = (s32)data_003BA324;
}

void initCollapseMapPartsStatics()
{
    new ((void*)&sCollapseMapPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sCollapseMapPartsNrvWait) al::NerveAction();
    (s32&)sCollapseMapPartsNrvWait = (s32)data_003BD854;
    new ((void*)&sCollapseMapPartsNrvTouch) al::NerveAction();
    (s32&)sCollapseMapPartsNrvTouch = (s32)data_003BD868;
    new ((void*)&sCollapseMapPartsNrvFallSign) al::NerveAction();
    (s32&)sCollapseMapPartsNrvFallSign = (s32)data_003BD87C;
    new ((void*)&sCollapseMapPartsNrvFall) al::NerveAction();
    (s32&)sCollapseMapPartsNrvFall = (s32)data_003BD890;
    new ((void*)&sCollapseMapPartsNrvBreak) al::NerveAction();
    (s32&)sCollapseMapPartsNrvBreak = (s32)data_003BD8A4;
}

void initCounterMarioInfoStatics()
{
    (s32&)sCounterMarioInfoNrvHide = (s32)data_003B2210;
    (s32&)sCounterMarioInfoNrvAppear = (s32)data_003B2220;
    (s32&)sCounterMarioInfoNrvWait = (s32)data_003B2230;
    (s32&)sCounterMarioInfoNrvFlash = (s32)data_003B2240;
    (s32&)sCounterMarioInfoNrvEnd = (s32)data_003B2250;
}

void initCourseRoadStatics()
{
    (s32&)sCourseRoadNrvHide = (s32)data_003B8B30;
    (s32&)sCourseRoadNrvWait = (s32)data_003B8B40;
    (s32&)sCourseRoadNrvOpen = (s32)data_003B8B50;
}

void initDemoEndRollStatics()
{
    (s32&)sDemoEndRollNrvPrepare = (s32)data_003B8C90;
    (s32&)sDemoEndRollNrvDemoA = (s32)data_003B8CA0;
    (s32&)sDemoEndRollNrvDemoB = (s32)data_003B8CB0;
    (s32&)sDemoEndRollNrvWaitFlyEnd = (s32)data_003B8CC0;
    (s32&)sDemoEndRollNrvDemoC = (s32)data_003B8CD0;
    (s32&)sDemoEndRollNrvFin = (s32)data_003B8CE0;
    (s32&)sDemoEndRollNrvFadeOut = (s32)data_003B8CF0;
    (s32&)sDemoEndRollNrvLetter = (s32)data_003B8D00;
    (s32&)sDemoEndRollNrvCloseWipe = (s32)data_003B8D10;
    (s32&)sDemoEndRollNrvCompletePhoto = (s32)data_003B8D20;
    (s32&)sDemoEndRollNrvEnd = (s32)data_003B8D30;
}

void initDemoOpeningStatics()
{
    (s32&)sDemoOpeningNrvCut1 = (s32)data_003B8E1C;
    (s32&)sDemoOpeningNrvWipeClose = (s32)data_003B8E2C;
    (s32&)sDemoOpeningNrvCut2 = (s32)data_003B8E3C;
    (s32&)sDemoOpeningNrvPhoto = (s32)data_003B8E4C;
    (s32&)sDemoOpeningNrvPhotoEnd = (s32)data_003B8E5C;
    (s32&)sDemoOpeningNrvCut3 = (s32)data_003B8E6C;
    (s32&)sDemoOpeningNrvEnd = (s32)data_003B8E7C;
}

void initGoAndReturnPartsStatics()
{
    new ((void*)&sGoAndReturnPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sGoAndReturnPartsNrvStandBy) al::NerveAction();
    (s32&)sGoAndReturnPartsNrvStandBy = (s32)data_003BDDB4;
    new ((void*)&sGoAndReturnPartsNrvActivate) al::NerveAction();
    (s32&)sGoAndReturnPartsNrvActivate = (s32)data_003BDDC8;
    new ((void*)&sGoAndReturnPartsNrvGo) al::NerveAction();
    (s32&)sGoAndReturnPartsNrvGo = (s32)data_003BDDDC;
    new ((void*)&sGoAndReturnPartsNrvGoEnd) al::NerveAction();
    (s32&)sGoAndReturnPartsNrvGoEnd = (s32)data_003BDDF0;
    new ((void*)&sGoAndReturnPartsNrvReturn) al::NerveAction();
    (s32&)sGoAndReturnPartsNrvReturn = (s32)data_003BDE04;
    new ((void*)&sGoAndReturnPartsNrvReturnEnd) al::NerveAction();
    (s32&)sGoAndReturnPartsNrvReturnEnd = (s32)data_003BDE18;
}

void initHammerBrosHammerStatics()
{
    (s32&)sHammerBrosHammerNrvHold = (s32)data_003C08B8;
    (s32&)sHammerBrosHammerNrvMove = (s32)data_003C08C8;
    sHammerBrosHammerHandOffset.x = 0.0f;
    sHammerBrosHammerHandOffset.y = 40.0f;
    sHammerBrosHammerHandOffset.z = 0.0f;
}

void initPhotoAllocatorsStatics()
{
    sPhotoAllocator = NULL;
    sPhotoFileAllocator = NULL;
    __aeabi_atexit();
}

void initItemStateMoveStatics()
{
    (s32&)sItemStateMoveNrvMove = (s32)data_003B9380;
    (s32&)sItemStateMoveNrvLand = (s32)data_003B9390;
    (s32&)sItemStateMoveNrvFall = (s32)data_003B93A0;
}

void initItemStateAppearTakeOutStatics()
{
    (s32&)sItemStateAppearTakeOutNrvAppear = (s32)data_003B93C0;
}

void initKinopioTelescopeStatics()
{
    (s32&)sKinopioTelescopeNrvWaitFound = (s32)data_003C154C;
    (s32&)sKinopioTelescopeNrvHelp = (s32)data_003C155C;
    (s32&)sKinopioTelescopeNrvTakeOutOneUp = (s32)data_003C156C;
    (s32&)sKinopioTelescopeNrvTakeOutCoinCollect = (s32)data_003C157C;
    (s32&)sKinopioTelescopeNrvTakeOutKinokoSuper = (s32)data_003C158C;
    (s32&)sKinopioTelescopeNrvTakeOutSuperStar = (s32)data_003C159C;
    (s32&)sKinopioTelescopeNrvAppeal = (s32)data_003C15AC;
    (s32&)sKinopioTelescopeNrvWalk = (s32)data_003C15BC;
    (s32&)sKinopioTelescopeNrvJump = (s32)data_003C15CC;
    (s32&)sKinopioTelescopeNrvLand = (s32)data_003C15DC;
    (s32&)sKinopioTelescopeNrvRailAppeal = (s32)data_003C15EC;
    (s32&)sKinopioTelescopeNrvRailWait = (s32)data_003C15FC;
    (s32&)sKinopioTelescopeNrvDisappear = (s32)data_003C160C;
    (s32&)sKinopioTelescopeNrvPropellerFly = (s32)data_003C161C;
    (s32&)sKinopioTelescopeNrvEnd = (s32)data_003C162C;
}

void initKoopaPillarBreakModelStatics()
{
    (s32&)sKoopaPillarBreakModelNrvWait = (s32)data_003C1188;
    (s32&)sKoopaPillarBreakModelNrvBreak = (s32)data_003C1198;
}

void initKoopaSequenceLv1Statics()
{
    (s32&)sKoopaSequenceLv1NrvWait = (s32)data_003C196C;
    (s32&)sKoopaSequenceLv1NrvDemoBattleStart = (s32)data_003C197C;
    (s32&)sKoopaSequenceLv1NrvDemoBattleMiddle = (s32)data_003C198C;
    (s32&)sKoopaSequenceLv1NrvDemoBattleEnd = (s32)data_003C199C;
    (s32&)sKoopaSequenceLv1NrvFireNear = (s32)data_003C19AC;
    (s32&)sKoopaSequenceLv1NrvFireLong = (s32)data_003C19BC;
    (s32&)sKoopaSequenceLv1NrvJump = (s32)data_003C19CC;
    (s32&)sKoopaSequenceLv1NrvTurn = (s32)data_003C19DC;
}

void initKoopaSequenceLv2Statics()
{
    (s32&)sKoopaSequenceLv2NrvWait = (s32)data_003C19F8;
    (s32&)sKoopaSequenceLv2NrvDemoBattleStart = (s32)data_003C1A08;
    (s32&)sKoopaSequenceLv2NrvDemoBattleMiddle = (s32)data_003C1A18;
    (s32&)sKoopaSequenceLv2NrvDemoBattleEnd = (s32)data_003C1A28;
    (s32&)sKoopaSequenceLv2NrvTailAttack = (s32)data_003C1A38;
    (s32&)sKoopaSequenceLv2NrvFireNear = (s32)data_003C1A48;
    (s32&)sKoopaSequenceLv2NrvFireLong = (s32)data_003C1A58;
    (s32&)sKoopaSequenceLv2NrvJump = (s32)data_003C1A68;
    (s32&)sKoopaSequenceLv2NrvTurn = (s32)data_003C1A78;
}

void initKoopaSequenceLv3Statics()
{
    (s32&)sKoopaSequenceLv3NrvWait = (s32)data_003C1A94;
    (s32&)sKoopaSequenceLv3NrvDemoBattleStart = (s32)data_003C1AA4;
    (s32&)sKoopaSequenceLv3NrvDemoBattleMiddle = (s32)data_003C1AB4;
    (s32&)sKoopaSequenceLv3NrvDemoBattleEnd = (s32)data_003C1AC4;
    (s32&)sKoopaSequenceLv3NrvTailAttack = (s32)data_003C1AD4;
    (s32&)sKoopaSequenceLv3NrvHipDrop = (s32)data_003C1AE4;
    (s32&)sKoopaSequenceLv3NrvFireNear = (s32)data_003C1AF4;
    (s32&)sKoopaSequenceLv3NrvFireLong = (s32)data_003C1B04;
    (s32&)sKoopaSequenceLv3NrvJump = (s32)data_003C1B14;
    (s32&)sKoopaSequenceLv3NrvTurn = (s32)data_003C1B24;
}

void initKoopaStateTailAttackStatics()
{
    (s32&)sKoopaStateTailAttackNrvAttack = (s32)data_003C1B48;
    (s32&)data_003F3364 = (s32)data_003C1B58;
}

void initKoopaStateThrowBarrelStatics()
{
    (s32&)sKoopaStateThrowBarrelNrvSideStep = (s32)data_003C240C;
    (s32&)sKoopaStateThrowBarrelNrvThrowStart = (s32)data_003C241C;
    (s32&)sKoopaStateThrowBarrelNrvThrow = (s32)data_003C242C;
    sKoopaBarrelOffsetStart.z = 0.0f;
    sKoopaBarrelOffsetStart.x = -100.0f;
    sKoopaBarrelOffsetStart.y = 1820.0f;
    sKoopaBarrelOffsetEnd.z = 0.0f;
    sKoopaBarrelOffsetEnd.x = -100.0f;
    sKoopaBarrelOffsetEnd.y = 320.0f;
    data_00430440 = 0.0f;
    data_00430444 = 300.0f;
    data_00430448 = 0.0f;
}

void initKuriboTailSearchStatics()
{
    (s32&)sKuriboTailSearchNrvFall = (s32)data_003BBCD4;
    (s32&)sKuriboTailSearchNrvSwitchWait = (s32)data_003BBCE4;
    (s32&)sKuriboTailSearchNrvWalk = (s32)data_003BBCF4;
    (s32&)sKuriboTailSearchNrvWaitSpin = (s32)data_003BBD04;
    (s32&)sKuriboTailSearchNrvTurn = (s32)data_003BBD14;
    (s32&)sKuriboTailSearchNrvJumpSign = (s32)data_003BBD24;
    (s32&)sKuriboTailSearchNrvJump = (s32)data_003BBD34;
    (s32&)sKuriboTailSearchNrvJumpWait = (s32)data_003BBD44;
    (s32&)sKuriboTailSearchNrvLand = (s32)data_003BBD54;
    (s32&)sKuriboTailSearchNrvAttack = (s32)data_003BBD64;
    (s32&)sKuriboTailSearchNrvPressDown = (s32)data_003BBD74;
    (s32&)sKuriboTailSearchNrvHipDropDown = (s32)data_003BBD84;
    (s32&)sKuriboTailSearchNrvBlowDown = (s32)data_003BBD94;
}

void initKuriboTowerChildStatics()
{
    (s32&)sKuriboTowerChildNrvWalkRail = (s32)data_003C0B00;
    (s32&)sKuriboTowerChildNrvWander = (s32)data_003C0B10;
    (s32&)sKuriboTowerChildNrvStacked = (s32)data_003C0B20;
    (s32&)sKuriboTowerChildNrvFindPlayer = (s32)data_003C0B30;
    (s32&)sKuriboTowerChildNrvChase = (s32)data_003C0B40;
    (s32&)sKuriboTowerChildNrvAttack = (s32)data_003C0B50;
    (s32&)sKuriboTowerChildNrvFall = (s32)data_003C0B60;
    (s32&)sKuriboTowerChildNrvLand = (s32)data_003C0B70;
    (s32&)sKuriboTowerChildNrvSurprise = (s32)data_003C0B80;
    (s32&)sKuriboTowerChildNrvPressDown = (s32)data_003C0B90;
    (s32&)sKuriboTowerChildNrvHipDropPressDown = (s32)data_003C0BA0;
    (s32&)sKuriboTowerChildNrvBlowDown = (s32)data_003C0BB0;
    new ((void*)&sKuriboTowerChildWalkerStateParam) WalkerStateParam();
    new ((void*)&sKuriboTowerChildWalkerStateFindParam) WalkerStateFindParam();
    new ((void*)&sKuriboTowerChildWalkerStateChaseParam) WalkerStateChaseParam();
    new ((void*)&sKuriboTowerChildWalkerStateWanderParam) WalkerStateWanderParam();
    new ((void*)&sKuriboTowerChildWalkerStateAttackParam) WalkerStateAttackParam();
    sKuriboTowerChildWalkerStateWanderParam.mWalkAccel = 0.4f;
    sKuriboTowerChildWalkerStateParam.mGravity = 2.25f;
    sKuriboTowerChildWalkerStateParam.mAirFriction = 0.98f;
    sKuriboTowerChildWalkerStateParam.mGroundFriction = 0.87f;
    sKuriboTowerChildWalkerStateParam.mSightDistance = 1000.0f;
    sKuriboTowerChildWalkerStateParam.mSightDegreeH = 70.0f;
    sKuriboTowerChildWalkerStateParam.mSightDegreeV = 80.0f;
    sKuriboTowerChildWalkerStateWanderParam.mWaitTime = 0x3C;
    sKuriboTowerChildWalkerStateWanderParam.mWalkTime = 0x3C;
    sKuriboTowerChildWalkerStateWanderParam.mTurnSpeedDegree = 6.0f;
    sKuriboTowerChildWalkerStateWanderParam.mWalkActionName.format("WalkBottom");
    sKuriboTowerChildWalkerStateWanderParam.mWaitActionName.format("WaitBottom");
    sKuriboTowerChildWalkerStateChaseParam.mChaseAccel = 1.2f;
    sKuriboTowerChildWalkerStateChaseParam.mChaseActionName.format("RunBottom");
    sKuriboTowerChildWalkerStateChaseParam.mEndActionName.format("WaitBottom");
    sKuriboTowerChildWalkerStateChaseParam.mIsEndByStatue = true;
    sKuriboTowerChildWalkerStateFindParam.mTurnSpeedDegree = 10.0f;
    sKuriboTowerChildWalkerStateFindParam.mJumpPower = 17.5f;
    sKuriboTowerChildWalkerStateFindParam.mFindActionName.format("WalkBottom");
    sKuriboTowerChildWalkerStateAttackParam.mJumpPower = 17.5f;
    sKuriboTowerChildWalkerStateAttackParam.mEndStep = 0x1E;
    sKuriboTowerChildWalkerStateAttackParam.mEndActionName.format("WaitBottom");
    __aeabi_atexit();
}

void initNoteObjGeneratorStatics()
{
    new ((void*)&sNoteObjGeneratorNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sNoteObjGeneratorNrvWait) al::NerveAction();
    (s32&)sNoteObjGeneratorNrvWait = (s32)data_003BEB44;
    new ((void*)&sNoteObjGeneratorNrvMove) al::NerveAction();
    (s32&)sNoteObjGeneratorNrvMove = (s32)data_003BEB58;
    new ((void*)&sNoteObjGeneratorNrvDisappear) al::NerveAction();
    (s32&)sNoteObjGeneratorNrvDisappear = (s32)data_003BEB6C;
    new ((void*)&sNoteObjGeneratorNrvSuccess) al::NerveAction();
    (s32&)sNoteObjGeneratorNrvSuccess = (s32)data_003BEB80;
}

void initPatapataWingWarperStatics()
{
    (s32&)sPatapataWingWarperNrvWait = (s32)data_003AE0D8;
    (s32&)sPatapataWingWarperNrvStart = (s32)data_003AE0E8;
    (s32&)sPatapataWingWarperNrvJump = (s32)data_003AE0F8;
    (s32&)sPatapataWingWarperNrvWarp = (s32)data_003AE108;
    (s32&)sPatapataWingWarperNrvEnd = (s32)data_003AE118;
}

void initPukupukuLoopRailStatics()
{
    (s32&)sPukupukuLoopRailNrvSwitchWait = (s32)data_003BC338;
    (s32&)sPukupukuLoopRailNrvSwimWait = (s32)data_003BC348;
    (s32&)sPukupukuLoopRailNrvFlySign = (s32)data_003BC358;
    (s32&)sPukupukuLoopRailNrvFlyWait = (s32)data_003BC368;
    (s32&)sPukupukuLoopRailNrvFlyEnd = (s32)data_003BC378;
    (s32&)sPukupukuLoopRailNrvPressDown = (s32)data_003BC388;
    (s32&)sPukupukuLoopRailNrvHipDropDown = (s32)data_003BC398;
    (s32&)sPukupukuLoopRailNrvBlowDown = (s32)data_003BC3A8;
}

void initRailMoveMapPartsStatics()
{
    new ((void*)&sRailMoveMapPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sRailMoveMapPartsNrvStandBy) al::NerveAction();
    (s32&)sRailMoveMapPartsNrvStandBy = (s32)data_003BF068;
    new ((void*)&sRailMoveMapPartsNrvMoveSign) al::NerveAction();
    (s32&)sRailMoveMapPartsNrvMoveSign = (s32)data_003BF07C;
    new ((void*)&sRailMoveMapPartsNrvMove) al::NerveAction();
    (s32&)sRailMoveMapPartsNrvMove = (s32)data_003BF090;
}

void initCounterTimeLimitStatics()
{
    (s32&)sCounterTimeLimitNrvCount = (s32)data_003B24EC;
    (s32&)sCounterTimeLimitNrvCountEnd = (s32)data_003B24FC;
    (s32&)sCounterTimeLimitNrvTimeUp = (s32)data_003B250C;
    (s32&)sCounterTimeLimitNrvStop = (s32)data_003B251C;
}

void initSuperLeafSpecialStatics()
{
    (s32&)sSuperLeafSpecialNrvWait = (s32)data_003B7424;
    (s32&)sSuperLeafSpecialNrvAppearOnSpot = (s32)data_003B7434;
    (s32&)sSuperLeafSpecialNrvPopUpAbove = (s32)data_003B7444;
    (s32&)sSuperLeafSpecialNrvPopUpFront = (s32)data_003B7454;
    (s32&)sSuperLeafSpecialNrvTakeOut = (s32)data_003B7464;
    (s32&)sSuperLeafSpecialNrvOnGround = (s32)data_003B7474;
}

void initTreeAPlayerBinderStatics()
{
    (s32&)sTreeAPlayerBinderNrvWait = (s32)data_003C1344;
    (s32&)sTreeAPlayerBinderNrvCatch = (s32)data_003C1354;
    (s32&)sTreeAPlayerBinderNrvHang = (s32)data_003C1364;
    (s32&)sTreeAPlayerBinderNrvClimb = (s32)data_003C1374;
    (s32&)sTreeAPlayerBinderNrvSlideDown = (s32)data_003C1384;
    (s32&)sTreeAPlayerBinderNrvTurn = (s32)data_003C1394;
    (s32&)sTreeAPlayerBinderNrvJump = (s32)data_003C13A4;
    (s32&)sTreeAPlayerBinderNrvLand = (s32)data_003C13B4;
    (s32&)sTreeAPlayerBinderNrvHandStandStart = (s32)data_003C13C4;
    (s32&)sTreeAPlayerBinderNrvHandStandWait = (s32)data_003C13D4;
    (s32&)sTreeAPlayerBinderNrvHandStandTurn = (s32)data_003C13E4;
    (s32&)sTreeAPlayerBinderNrvHandStandEnd = (s32)data_003C13F4;
    (s32&)sTreeAPlayerBinderNrvHandStandJump = (s32)data_003C1404;
    (s32&)sTreeAPlayerBinderNrvEnd = (s32)data_003C1414;
    sTreeAJumpBindEndParam.mAnimName = "JumpPole";
    sTreeAJumpBindEndParam.mFallAnimName = NULL;
    sTreeAJumpBindEndParam.mSwimAnimName = NULL;
    sTreeAJumpBindEndParam.mIsUseInput = true;
    sTreeAJumpBindEndParam.mIgnoreInputFrame = 0xA;
    sTreeAJumpBindEndParam.mIsValidSideMove = true;
    sTreeAJumpBindEndParam.mIsValidTurn = true;
    sTreeAJumpBindEndParam.mIsValidBackMove = true;
    sTreeAJumpBindEndParam.mGravityAccel = -1.0f;
    sTreeAHandStandJumpBindEndParam.mAnimName = "TreeHandStandJump";
    sTreeAHandStandJumpBindEndParam.mFallAnimName = NULL;
    sTreeAHandStandJumpBindEndParam.mSwimAnimName = NULL;
    sTreeAHandStandJumpBindEndParam.mIsUseInput = true;
    sTreeAHandStandJumpBindEndParam.mIgnoreInputFrame = 0xF;
    sTreeAHandStandJumpBindEndParam.mIsValidSideMove = true;
    sTreeAHandStandJumpBindEndParam.mIsValidTurn = false;
    sTreeAHandStandJumpBindEndParam.mIsValidBackMove = true;
    sTreeAHandStandJumpBindEndParam.mGravityAccel = -1.0f;
    sTreeALandBindEndParam.mAnimName = "Wait";
    sTreeALandBindEndParam.mFallAnimName = NULL;
    sTreeALandBindEndParam.mSwimAnimName = NULL;
    sTreeALandBindEndParam.mIsUseInput = true;
    sTreeALandBindEndParam.mIgnoreInputFrame = 0xA;
    sTreeALandBindEndParam.mIsValidSideMove = true;
    sTreeALandBindEndParam.mIsValidTurn = true;
    sTreeALandBindEndParam.mIsValidBackMove = true;
    sTreeALandBindEndParam.mGravityAccel = -1.0f;
}

void initWalkerStateChaseStatics()
{
    sWalkerStateChaseParam.mChaseAccel = 2.0f;
    sWalkerStateChaseParam.mChaseTimeOutOfSight = 0x41;
    sWalkerStateChaseParam.mChaseTimeMax = 0x96;
    sWalkerStateChaseParam.mTurnSpeedDegree = 4.0f;
    sWalkerStateChaseParam.mEndTime = 0xF;
    sWalkerStateChaseParam.mIsEndless = false;
    sWalkerStateChaseParam.mIsEndByStatue = false;
    new ((void*)data_00430284) sead::FixedSafeString<32>("Run");
    new ((void*)data_004302B0) sead::FixedSafeString<32>("Wait");
    (s32&)sWalkerStateChaseNrvChase = (s32)data_003D589C;
    (s32&)sWalkerStateChaseNrvEnd = (s32)data_003D588C;
}

void initKCHitInfoBufferStatics()
{
    sKCHitInfoBuffer.mHead = 0;
    sKCHitInfoBuffer.mCount = 0;
    sKCHitInfoBuffer.mBuffer = &sKCHitInfos[0];
    sKCHitInfoBuffer.mCapacity = 128;
}

void initShadowVolumeColorStatics()
{
    sDefaultShadowVolumeColor.x = 0.45f;
    sDefaultShadowVolumeColor.y = 0.45f;
    sDefaultShadowVolumeColor.z = 0.4f;
}

void initAmbientLightTypeInfo()
{
    sAmbientLightTypeInfo.mParent = &sLightTypeInfo;
}

void initGxlowStatics()
{
    s32 isFailed2;
    s32 isFailed;
    sGxlowLock.mLock = 0;
    do {
        s32 oldValue = ldrex((s32)&sGxlowLock);
        isFailed = strex(1, (s32)&sGxlowLock);
    } while (isFailed != 0);
    sGxlowLock.mOwner = 0;
    sGxlowLockCount = 0;
    data_0041D1A4 = 0;
    do {
        s32 oldValue2 = ldrex((s32)&data_0041D1A4);
        isFailed2 = strex(1, (s32)&data_0041D1A4);
    } while (isFailed2 != 0);
    data_0041D1A8 = 0;
    data_0041D1AC = 0;
    sGxlowHandle = data_003A2780;
    sGspSession = data_003A2780;
    sInterruptReceiver.mLock.mLock = 0;
    data_0041D1B8 = (S_0041D1B8*)-1;
    sInterruptReceiver.mLock.mOwner = 0;
    data_0041D1DC = 0;
    data_0041D1E0 = 0;
    data_0041D1E4 = 0;
    data_0041D1E8 = 0;
    data_0041D1EC = 0;
    data_0041D1F0 = 0;
    data_0041D1F4 = 0;
    data_0041D1F8 = 0;
    data_0041D1FC = 0;
    data_0041D200 = 0;
    data_0041D208 = 0;
    data_0041D20C = 0;
    data_0041D218 = 0;
    data_0041D21C = 0;
    data_0041D220 = 1;
    data_003E26AC = data_003A2780;
}

void initTypeInfo_00389168()
{
    sTypeInfo_003F1AC4.mParent = &sTypeInfo_003F1AC0;
}

void initAssertEventStatics()
{
    (s32&)sAssertEvent = (s32)data_003D9868;
    sAssertEvent.mSlots.mStartEnd.mNext = &sAssertEvent.mSlots.mStartEnd;
    sAssertEvent.mSlots.mCount = 0;
    sAssertEvent.mSlots.mStartEnd.mPrev = &sAssertEvent.mSlots.mStartEnd;
    __aeabi_atexit();
}

void initCalendarTimeStatics()
{
    sMonths[0] = 1;
    sMonths[1] = 2;
    sMonths[2] = 3;
    sMonths[3] = 4;
    sMonths[4] = 5;
    sMonths[5] = 6;
    sMonths[6] = 7;
    sMonths[7] = 8;
    sMonths[8] = 9;
    sMonths[9] = 0xA;
    sMonths[10] = 0xB;
    sMonths[11] = 0xC;
    sDefaultYear = 0x7B2;
    sDefaultMonth = sMonths[0];
    sDefaultDay = 1;
    sDefaultHour = 0;
    sDefaultMinute = 0;
    sDefaultSecond = 0;
}

// An empty string with room for 256 characters; nothing uses it.
sead::BufferedSafeString* func_00389298()
{
    data_0042AB04 = (S_0042AB04*)data_0042AB0C;
    data_0042AB08 = 0x100;
    data_0042AB04->unkFF = 0;
    data_0042AB00 = (s32)data_003DA24C;
    copyString((sead::BufferedSafeString*)&data_0042AB00, "", -1);
    data_0042AB00 = (s32)data_003D9CD0;
    return (sead::BufferedSafeString*)&data_0042AB00;
}

void initVoiceManagerStatics()
{
    nn::snd::Voice* newVoice;
    nn::snd::VoiceImpl* newVoiceImpl;
    sVoiceManager.mLock.mLock = 0;
    sVoiceManager.mLock.mOwner = 0;
    nn::snd::Voice* voice = &sVoiceManager.mVoiceObjects[0];
    nn::snd::VoiceImpl* voiceImpl = &sVoiceManager.mVoiceImpls[0];
    s32 i = 0;
    sVoiceManager.mLock.mLockCount = -1;
    do {
        if (!voice) {
            newVoice = NULL;
        } else {
            newVoice = voice;
            new (newVoice) nn::snd::Voice(i);
        }
        s32 voiceSlot = (i << 2) + (s32)data_00428EE8;
        field<s32>(voiceSlot, 0x840) = (s32)newVoice;
        voice = (nn::snd::Voice*)((u8*)voice + 0x6C);
        if (!voiceImpl) {
            newVoiceImpl = NULL;
        } else {
            newVoiceImpl = voiceImpl;
            new (newVoiceImpl) nn::snd::VoiceImpl(i);
        }
        i++;
        voiceImpl = (nn::snd::VoiceImpl*)((u8*)voiceImpl + 0x7C);
        field<s32>(field<s32>(voiceSlot, 0x840), 0x68) = (s32)newVoiceImpl;
    } while (i < 0x18);
    sVoiceManager.mCycleLimit = 0x97FC7;
    __aeabi_atexit();
}

void initHeadphoneFilterStatics()
{
    (s32&)sHeadphoneBiquadFilterCallback = (s32)data_003D0D5C;
    __aeabi_atexit();
}

void initBlockStateCoin10Statics()
{
    (s32&)sBlockStateCoin10NrvWait = (s32)data_003C23A8;
    (s32&)sBlockStateCoin10NrvReaction = (s32)data_003C23B8;
    (s32&)sBlockStateCoin10NrvWaitNextHit = (s32)data_003C23C8;
}

void initBlockQuestionLongStatics()
{
    (s32&)sBlockQuestionLongNrvBlockItem = (s32)data_003BD184;
    (s32&)sBlockQuestionLongNrvFix = (s32)data_003BD194;
    sBlockQuestionLongCoinOffsets[0].x = 100.0f;
    sBlockQuestionLongCoinOffsets[0].y = 150.0f;
    sBlockQuestionLongCoinOffsets[0].z = 0.0f;
    sBlockQuestionLongCoinOffsets[1].x = -100.0f;
    sBlockQuestionLongCoinOffsets[1].y = 150.0f;
    sBlockQuestionLongCoinOffsets[1].z = 0.0f;
}

void initBoneRollerCoasterStatics()
{
    (s32&)sBoneRollerCoasterNrvWait = (s32)data_003BD218;
    (s32&)sBoneRollerCoasterNrvOnto = (s32)data_003BD228;
    (s32&)sBoneRollerCoasterNrvFall = (s32)data_003BD238;
    (s32&)sBoneRollerCoasterNrvRun = (s32)data_003BD248;
    (s32&)sBoneRollerCoasterNrvStop = (s32)data_003BD258;
}

void initBunbunDamageTrackStatics()
{
    (s32&)sBunbunDamageTrackNrvBurn = (s32)data_003C0400;
}

void initCoinRailGeneratorStatics()
{
    (s32&)sCoinRailGeneratorNrvGenerate = (s32)data_003BD5CC;
    (s32&)sCoinRailGeneratorNrvDisappear = (s32)data_003BD5DC;
    (s32&)sCoinRailGeneratorNrvEnd = (s32)data_003BD5EC;
}

void initCourseSelectFrameStatics()
{
    (s32&)sCourseSelectFrameNrvAppear = (s32)data_003B7D1C;
    (s32&)sCourseSelectFrameNrvAppearCourseFrame = (s32)data_003B7D2C;
    (s32&)sCourseSelectFrameNrvWait = (s32)data_003B7D3C;
    (s32&)sCourseSelectFrameNrvEnd = (s32)data_003B7D4C;
    (s32&)sCourseSelectFrameNrvEndCourseFrame = (s32)data_003B7D5C;
}

void initButtonLuigiStatics()
{
    (s32&)sButtonLuigiNrvAppear = (s32)data_003B7D78;
    (s32&)sButtonLuigiNrvWait = (s32)data_003B7D88;
    (s32&)sButtonLuigiNrvEnd = (s32)data_003B7D98;
    (s32&)sButtonLuigiNrvDecide = (s32)data_003B7DA8;
}

void initCourseSelectMarioStatics()
{
    (s32&)sCourseSelectMarioNrvAppear = (s32)data_003B7E08;
    (s32&)sCourseSelectMarioNrvWait = (s32)data_003B7E18;
    (s32&)sCourseSelectMarioNrvRunIn = (s32)data_003B7E28;
    (s32&)sCourseSelectMarioNrvEnd = (s32)data_003B7E38;
}

void initCourseSelectSceneStatics()
{
    (s32&)sCourseSelectSceneNrvStart = (s32)data_003B1894;
    (s32&)sCourseSelectSceneNrvWait = (s32)data_003B18A4;
    (s32&)sCourseSelectSceneNrvPause = (s32)data_003B18B4;
    (s32&)sCourseSelectSceneNrvEndToTitle = (s32)data_003B18C4;
    (s32&)sCourseSelectSceneNrvStretchPath = (s32)data_003B18D4;
    (s32&)sCourseSelectSceneNrvOpenCourse = (s32)data_003B18E4;
    (s32&)sCourseSelectSceneNrvDemoEnd = (s32)data_003B18F4;
    (s32&)sCourseSelectSceneNrvChangePlayer = (s32)data_003B1904;
    (s32&)sCourseSelectSceneNrvExit = (s32)data_003B1914;
}

void initCourseSelectWorldStatics()
{
    (s32&)sCourseSelectWorldNrvWait = (s32)data_003B6B40;
    (s32&)sCourseSelectWorldNrvOpenRoad = (s32)data_003B6B50;
    (s32&)sCourseSelectWorldNrvOpenCourse = (s32)data_003B6B60;
}

void initDemoPoleGoalStatics()
{
    (s32&)sDemoPoleGoalNrvWait = (s32)data_003B8B9C;
}

void initEntranceCameraObjStatics()
{
    (s32&)sEntranceCameraObjNrvEndByPlayerMove = (s32)data_003BA464;
    (s32&)sEntranceCameraObjNrvEndByPlayerLand = (s32)data_003BA474;
}

void initGeneratorBoxChildStatics()
{
    (s32&)sGeneratorBoxChildNrvWait = (s32)data_003C1108;
    (s32&)sGeneratorBoxChildNrvAppear = (s32)data_003C1118;
    (s32&)sGeneratorBoxChildNrvBound = (s32)data_003C1128;
    (s32&)sGeneratorBoxChildNrvDisappear = (s32)data_003C1138;
    (s32&)sGeneratorBoxChildNrvTimeUp = (s32)data_003C1148;
}

void initItemScaleParamStatics()
{
    sItemCoinOffset.x = 0.0f;
    sItemCoinOffset.y = 200.0f;
    sItemCoinOffset.z = 0.0f;
    new ((void*)&sItemScaleParam) ItemStateScaleParam();
    sItemScaleParam.mReactionVelocity = -0.2f;
    sItemScaleParam.mReactionSpring = 0.85f;
    sItemScaleParam.mReactionDamping = 0.75f;
}

void initKinopioHouseSceneStatics()
{
    (s32&)sKinopioHouseSceneNrvGameOverStart = (s32)data_003B1B0C;
    (s32&)sKinopioHouseSceneNrvGameOverHint = (s32)data_003B1B1C;
    (s32&)sKinopioHouseSceneNrvFirstPresentMessage = (s32)data_003B1B2C;
    (s32&)sKinopioHouseSceneNrvFirstAlbumMessage = (s32)data_003B1B3C;
    (s32&)sKinopioHouseSceneNrvWait = (s32)data_003B1B4C;
    (s32&)sKinopioHouseSceneNrvStopPlay = (s32)data_003B1B5C;
    (s32&)sKinopioHouseSceneNrvPlayerDemo = (s32)data_003B1B6C;
    (s32&)sKinopioHouseSceneNrvPuppet = (s32)data_003B1B7C;
    (s32&)sKinopioHouseSceneNrvPause = (s32)data_003B1B8C;
    (s32&)sKinopioHouseSceneNrvExit = (s32)data_003B1B9C;
    (s32&)sKinopioHouseSceneNrvGoBackCourseSelect = (s32)data_003B1BAC;
    (s32&)sKinopioHouseSceneNrvGoBackTitle = (s32)data_003B1BBC;
    (s32&)sKinopioHouseSceneNrvPhotoAlbum = (s32)data_003B1BCC;
}

void initKoopaCollapseStepStatics()
{
    new ((void*)&sKoopaCollapseStepNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sKoopaCollapseStepNrvWait) al::NerveAction();
    (s32&)sKoopaCollapseStepNrvWait = (s32)data_003BE49C;
    new ((void*)&sKoopaCollapseStepNrvSignWait) al::NerveAction();
    (s32&)sKoopaCollapseStepNrvSignWait = (s32)data_003BE4B0;
    new ((void*)&sKoopaCollapseStepNrvSign) al::NerveAction();
    (s32&)sKoopaCollapseStepNrvSign = (s32)data_003BE4C4;
    new ((void*)&sKoopaCollapseStepNrvFallWait) al::NerveAction();
    (s32&)sKoopaCollapseStepNrvFallWait = (s32)data_003BE4D8;
    new ((void*)&sKoopaCollapseStepNrvFall) al::NerveAction();
    (s32&)sKoopaCollapseStepNrvFall = (s32)data_003BE4EC;
    new ((void*)&sKoopaCollapseStepNrvSink) al::NerveAction();
    (s32&)sKoopaCollapseStepNrvSink = (s32)data_003BE500;
}

void initKoopaSequenceLastStatics()
{
    (s32&)sKoopaSequenceLastNrvFall = (s32)data_003C1840;
    (s32&)sKoopaSequenceLastNrvDecide = (s32)data_003C1850;
    (s32&)sKoopaSequenceLastNrvTurn = (s32)data_003C1860;
    (s32&)sKoopaSequenceLastNrvJumpVertical = (s32)data_003C1870;
    (s32&)sKoopaSequenceLastNrvJumpHorizontal = (s32)data_003C1880;
    (s32&)sKoopaSequenceLastNrvJumpSuper = (s32)data_003C1890;
    (s32&)sKoopaSequenceLastNrvFirePlayer = (s32)data_003C18A0;
    (s32&)sKoopaSequenceLastNrvFireNear = (s32)data_003C18B0;
    (s32&)sKoopaSequenceLastNrvFireLong = (s32)data_003C18C0;
    (s32&)sKoopaSequenceLastNrvTailAttack = (s32)data_003C18D0;
    (s32&)sKoopaSequenceLastNrvPunch = (s32)data_003C18E0;
    (s32&)sKoopaSequenceLastNrvThrow = (s32)data_003C18F0;
    (s32&)sKoopaSequenceLastNrvThrowBarrel = (s32)data_003C1900;
    (s32&)sKoopaSequenceLastNrvDash = (s32)data_003C1910;
    (s32&)sKoopaSequenceLastNrvDashAttack = (s32)data_003C1920;
    (s32&)sKoopaSequenceLastNrvDemoBlowDamage = (s32)data_003C1930;
    (s32&)sKoopaSequenceLastNrvReappear = (s32)data_003C1940;
    (s32&)sKoopaSequenceLastNrvDemoEnd = (s32)data_003C1950;
}

void initKoopaStateHipDropStatics()
{
    (s32&)sKoopaStateHipDropNrvStart = (s32)data_003C1D28;
    (s32&)sKoopaStateHipDropNrvDrop = (s32)data_003C1D38;
    (s32&)sKoopaStateHipDropNrvLand = (s32)data_003C1D48;
}
