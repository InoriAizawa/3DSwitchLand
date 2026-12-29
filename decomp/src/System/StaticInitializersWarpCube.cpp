#include "System/StaticInitializersWarpCube.hpp"

#include "Boss/KoopaFireParts.hpp"
#include "Enemy/DossunTailParts.hpp"
#include "Enemy/Fugumannen.hpp"
#include "Enemy/HammerBrosParts.hpp"
#include "Enemy/KillerTail.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/MagicBall.hpp"
#include "Enemy/PackunInk.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/SamboHeadAppear.hpp"
#include "Enemy/SamboHeadParts.hpp"
#include "Enemy/TogeMetbo.hpp"
#include "Enemy/WooGanSand.hpp"
#include "Item/AssistItem.hpp"
#include "Item/CoinPopUpParts.hpp"
#include "Item/FireFlower.hpp"
#include "Item/FireFlowerAppear.hpp"
#include "Item/KickKouraParts.hpp"
#include "Item/SuperLeaf.hpp"
#include "Item/SuperStar.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/PauseMenuParts.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Layout/TitleLogoParts.hpp"
#include "Library/Audio/BgmLineParts.hpp"
#include "Library/Audio/BgmLineStop.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Crt/String.hpp"
#include "Library/Crt/WideString.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BlindCloudNrvMove.hpp"
#include "Library/Nerve/BlindCloudNrvStop.hpp"
#include "Library/Nerve/BlindCloudNrvWait.hpp"
#include "Library/Nerve/NerveAction.hpp"
#include "Library/Nerve/ProductStateKinopioHouseNrvLoadPhotoAlbum.hpp"
#include "Library/Nerve/SamboHeadNrvBrake.hpp"
#include "Library/Nerve/SuperLeafNrvAppearOnSpot.hpp"
#include "Library/Nerve/SuperLeafNrvFallLeaf.hpp"
#include "Library/Nerve/SuperLeafNrvPopUpAbove.hpp"
#include "Library/Nerve/SuperStarNrvAppearOnSpot.hpp"
#include "Library/Nerve/WarpLiftNrvMove.hpp"
#include "Library/Nerve/WipeBookNrvUnused.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Sead/FrameHeap.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "MapObj/BeatBlock.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/BlockBrick.hpp"
#include "MapObj/GrassMike.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/KoopaDoor.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "MapObj/LiftGeyser.hpp"
#include "MapObj/MarioFlagParts.hpp"
#include "MapObj/NeedleTrap.hpp"
#include "MapObj/PoleGoal.hpp"
#include "MapObj/SwingLift.hpp"
#include "MapObj/Telescope.hpp"
#include "MapObj/TelescopeTarget.hpp"
#include "MapObj/WarpCube.hpp"
#include "MapObj/WarpCubeExeIn.hpp"
#include "MapObj/WarpDoor.hpp"
#include "MapObj/WarpLiftWait.hpp"
#include "Math/Vector.hpp"
#include "Npc/KinopioTelescopeStateWaitFound.hpp"
#include "Player/PlayerBindEndParam.hpp"
#include "Raw.hpp"
#include "Sequence/ProductStateKinopioHouseParts.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/S_003E23CC.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern nn::Handle cCurrentThread_003A2100;
extern u8 data_003A2990[];
extern u8 data_003AEA74[];
extern u8 data_003AEA84[];
extern u8 data_003AEA94[];
extern u8 data_003AEAA4[];
extern u8 data_003AEAB4[];
extern u8 data_003B13F4[];
extern u8 data_003B1404[];
extern u8 data_003B1414[];
extern u8 data_003B1424[];
extern u8 data_003B192C[];
extern u8 data_003B193C[];
extern u8 data_003B2464[];
extern u8 data_003B2474[];
extern u8 data_003B2484[];
extern u8 data_003B2494[];
extern u8 data_003B2564[];
extern u8 data_003B2574[];
extern u8 data_003B2584[];
extern u8 data_003B2594[];
extern u8 data_003B25A4[];
extern u8 data_003B25B4[];
extern u8 data_003B2850[];
extern u8 data_003B2860[];
extern u8 data_003B2870[];
extern u8 data_003B2880[];
extern u8 data_003B2890[];
extern u8 data_003B28A0[];
extern u8 data_003B28B0[];
extern u8 data_003B6BE0[];
extern u8 data_003B6BF0[];
extern u8 data_003B6C00[];
extern u8 data_003B6C10[];
extern u8 data_003B6C20[];
extern u8 data_003B6CFC[];
extern u8 data_003B6D0C[];
extern u8 data_003B6D1C[];
extern u8 data_003B6D2C[];
extern u8 data_003B6D3C[];
extern u8 data_003B6D4C[];
extern u8 data_003B6DDC[];
extern u8 data_003B6DEC[];
extern u8 data_003B6DFC[];
extern u8 data_003B6E0C[];
extern u8 data_003B73AC[];
extern u8 data_003B73BC[];
extern u8 data_003B73CC[];
extern u8 data_003B73DC[];
extern u8 data_003B73EC[];
extern u8 data_003B73FC[];
extern u8 data_003B740C[];
extern u8 data_003B74B0[];
extern u8 data_003B74C0[];
extern u8 data_003B74D0[];
extern u8 data_003B74E0[];
extern u8 data_003B74F0[];
extern u8 data_003B7974[];
extern u8 data_003B7984[];
extern u8 data_003B7994[];
extern u8 data_003B8150[];
extern u8 data_003B8160[];
extern u8 data_003B81B4[];
extern u8 data_003B81C4[];
extern u8 data_003B81D4[];
extern u8 data_003B81E4[];
extern u8 data_003B81F4[];
extern u8 data_003B8204[];
extern u8 data_003B8214[];
extern u8 data_003B93D8[];
extern u8 data_003B93E8[];
extern u8 data_003B93F8[];
extern u8 data_003B9650[];
extern u8 data_003B9660[];
extern u8 data_003B9670[];
extern u8 data_003B9694[];
extern u8 data_003B96A4[];
extern u8 data_003B96B4[];
extern u8 data_003B99B8[];
extern u8 data_003B99E8[];
extern u8 data_003BA33C[];
extern u8 data_003BA34C[];
extern u8 data_003BA35C[];
extern u8 data_003BA36C[];
extern u8 data_003BA37C[];
extern u8 data_003BACC8[];
extern u8 data_003BACD8[];
extern u8 data_003BACE8[];
extern u8 data_003BACF8[];
extern u8 data_003BAD08[];
extern u8 data_003BAD18[];
extern u8 data_003BAD28[];
extern u8 data_003BAD48[];
extern u8 data_003BAD58[];
extern u8 data_003BAD68[];
extern u8 data_003BB264[];
extern u8 data_003BB274[];
extern u8 data_003BB284[];
extern u8 data_003BB294[];
extern u8 data_003BB2A4[];
extern u8 data_003BB2B4[];
extern u8 data_003BB2C4[];
extern u8 data_003BB2D4[];
extern u8 data_003BB2E4[];
extern u8 data_003BB2F4[];
extern u8 data_003BB304[];
extern u8 data_003BBBAC[];
extern u8 data_003BBBBC[];
extern u8 data_003BBBCC[];
extern u8 data_003BBBDC[];
extern u8 data_003BBBEC[];
extern u8 data_003BBBFC[];
extern u8 data_003BBC0C[];
extern u8 data_003BBC1C[];
extern u8 data_003BBC2C[];
extern u8 data_003BBC3C[];
extern u8 data_003BBC4C[];
extern u8 data_003BBC5C[];
extern u8 data_003BC0B8[];
extern u8 data_003BC0C8[];
extern u8 data_003BC0D8[];
extern u8 data_003BC0E8[];
extern u8 data_003BC0F8[];
extern u8 data_003BC108[];
extern u8 data_003BC3CC[];
extern u8 data_003BC3DC[];
extern u8 data_003BC3EC[];
extern u8 data_003BC3FC[];
extern u8 data_003BC40C[];
extern u8 data_003BC44C[];
extern u8 data_003BC45C[];
extern u8 data_003BC46C[];
extern u8 data_003BC47C[];
extern u8 data_003BC48C[];
extern u8 data_003BC49C[];
extern u8 data_003BC4AC[];
extern u8 data_003BC4BC[];
extern u8 data_003BC4CC[];
extern u8 data_003BC4DC[];
extern u8 data_003BC848[];
extern u8 data_003BC858[];
extern u8 data_003BC868[];
extern u8 data_003BC878[];
extern u8 data_003BC888[];
extern u8 data_003BC898[];
extern u8 data_003BC8A8[];
extern u8 data_003BC8B8[];
extern u8 data_003BC8C8[];
extern u8 data_003BC8D8[];
extern u8 data_003BC8E8[];
extern u8 data_003BC8F8[];
extern u8 data_003BC908[];
extern u8 data_003BC918[];
extern u8 data_003BC928[];
extern u8 data_003BC938[];
extern u8 data_003BC948[];
extern u8 data_003BCDC4[];
extern u8 data_003BCDD4[];
extern u8 data_003BCDE4[];
extern u8 data_003BCDF4[];
extern u8 data_003BCE90[];
extern u8 data_003BCEA0[];
extern u8 data_003BCEB0[];
extern u8 data_003BCEC0[];
extern u8 data_003BCFC4[];
extern u8 data_003BCFD8[];
extern u8 data_003BCFEC[];
extern u8 data_003BD000[];
extern u8 data_003BD014[];
extern u8 data_003BD024[];
extern u8 data_003BD034[];
extern u8 data_003BD054[];
extern u8 data_003BD064[];
extern u8 data_003BDA88[];
extern u8 data_003BDA98[];
extern u8 data_003BDF00[];
extern u8 data_003BDF10[];
extern u8 data_003BE408[];
extern u8 data_003BE41C[];
extern u8 data_003BE430[];
extern u8 data_003BE444[];
extern u8 data_003BE458[];
extern u8 data_003BE698[];
extern u8 data_003BE6A8[];
extern u8 data_003BE6B8[];
extern u8 data_003BE6C8[];
extern u8 data_003BE6D8[];
extern u8 data_003BE6E8[];
extern u8 data_003BE6F8[];
extern u8 data_003BE738[];
extern u8 data_003BE748[];
extern u8 data_003BE758[];
extern u8 data_003BE768[];
extern u8 data_003BE778[];
extern u8 data_003BEA5C[];
extern u8 data_003BEA6C[];
extern u8 data_003BEA7C[];
extern u8 data_003BEA8C[];
extern u8 data_003BEA9C[];
extern u8 data_003BEAAC[];
extern u8 data_003BF464[];
extern u8 data_003BF474[];
extern u8 data_003BF6D0[];
extern u8 data_003BF6E0[];
extern u8 data_003BF6F0[];
extern u8 data_003BF700[];
extern u8 data_003BF710[];
extern u8 data_003BF720[];
extern u8 data_003BF730[];
extern u8 data_003BF740[];
extern u8 data_003BF750[];
extern u8 data_003BF760[];
extern u8 data_003BF770[];
extern u8 data_003BF780[];
extern u8 data_003BF790[];
extern u8 data_003BF7A0[];
extern u8 data_003BFB1C[];
extern u8 data_003BFB2C[];
extern u8 data_003BFB3C[];
extern u8 data_003BFB4C[];
extern u8 data_003BFB5C[];
extern u8 data_003BFB6C[];
extern u8 data_003BFB7C[];
extern u8 data_003BFBB4[];
extern u8 data_003BFBC4[];
extern u8 data_003BFBD4[];
extern u8 data_003BFBE4[];
extern u8 data_003BFBF4[];
extern u8 data_003BFC04[];
extern u8 data_003BFC34[];
extern u8 data_003BFC48[];
extern u8 data_003C04A4[];
extern u8 data_003C09D8[];
extern u8 data_003C09E8[];
extern u8 data_003C09F8[];
extern u8 data_003C0A08[];
extern u8 data_003C0A18[];
extern u8 data_003C0A28[];
extern u8 data_003C0A38[];
extern u8 data_003C0A48[];
extern u8 data_003C0C00[];
extern u8 data_003C0C10[];
extern u8 data_003C1034[];
extern u8 data_003C10DC[];
extern u8 data_003E25BD;
extern s32 data_003E25E0;
extern s32 data_003E25E4;
extern s32 data_003E25E8;
extern s32 data_003E25EC;
extern s32 data_003E25F0;
extern s32 data_003E25F4;
extern s32 data_003E25F8;
extern s32 data_003E25FC;
extern s32 data_003E2600;
extern S_003E23CC* data_003E2A78;
extern s32 data_003E2A84;
extern s32 data_003E2A88;
extern s32 data_003E2A8C;
extern s32 data_003E2A90;
extern S_003E23CC* data_003EF218;
extern s32 data_003EF21C;
extern s32 data_003EF220;
extern s32 data_003EF228;
extern s32 data_003EF22C;
extern s32 data_003EF230;
extern WipeBookNrvUnused sWipeBookNrvUnused;
extern BlindCloudNrvWait sBlindCloudNrvWait;
extern BlindCloudNrvMove sBlindCloudNrvMove;
extern BlindCloudNrvStop sBlindCloudNrvStop;
extern WarpLiftNrvWait sWarpLiftNrvWait;
extern WarpLiftNrvMove sWarpLiftNrvMove;
extern sead::Color4f sColorGray;
extern sead::Color4f sColorRed;
extern sead::Color4f sColorGreen;
extern sead::Color4f sColorMagenta;
extern sead::Color4f sColorCyan;
extern u8 data_00425F40[];
extern s32 data_00425FE0;
extern s32 data_00425FE4;
extern s32 data_00425FE8;
extern sead::Color4f sPackunInkUnusedColor;
extern f32 data_004304E0;
extern f32 data_004304E4;
extern f32 data_004304E8;
extern f32 data_004304EC;
extern f64 data_004304F0;
extern f64 data_004304F8;

void initWarpCubeStatics()
{
    sWarpCubeBindEndParam.mAnimName = NULL;
    sWarpCubeBindEndParam.mFallAnimName = NULL;
    sWarpCubeBindEndParam.mSwimAnimName = NULL;
    sWarpCubeBindEndParam.mIsUseInput = false;
    sWarpCubeBindEndParam.mIgnoreInputFrame = 0;
    sWarpCubeBindEndParam.mIsValidSideMove = true;
    sWarpCubeBindEndParam.mIsValidTurn = true;
    sWarpCubeBindEndParam.mIsValidBackMove = true;
    sWarpCubeBindEndParam.mGravityAccel = -1.0f;
    (s32&)sWarpCubeNrvWait = (s32)data_003BFB1C;
    (s32&)sWarpCubeNrvIn = (s32)data_003BFB2C;
    (s32&)sWarpCubeNrvWarp = (s32)data_003BFB3C;
    (s32&)sWarpCubeNrvOutSign = (s32)data_003BFB4C;
    (s32&)sWarpCubeNrvOut = (s32)data_003BFB5C;
    (s32&)sWarpCubeNrvCoolDown = (s32)data_003BFB6C;
    (s32&)sWarpCubeNrvWaitArrive = (s32)data_003BFB7C;
}

void initWarpDoorStatics()
{
    (s32&)sWarpDoorNrvWait = (s32)data_003BFBB4;
    (s32&)sWarpDoorNrvBindStart = (s32)data_003BFBC4;
    (s32&)sWarpDoorNrvIn = (s32)data_003BFBD4;
    (s32&)sWarpDoorNrvWarp = (s32)data_003BFBE4;
    (s32&)sWarpDoorNrvOut = (s32)data_003BFBF4;
    (s32&)sWarpDoorNrvWaitArrive = (s32)data_003BFC04;
}

void initWarpLiftStatics()
{
    new ((void*)&sWarpLiftNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sWarpLiftNrvWait) al::NerveAction();
    (s32&)sWarpLiftNrvWait = (s32)data_003BFC34;
    new ((void*)&sWarpLiftNrvMove) al::NerveAction();
    (s32&)sWarpLiftNrvMove = (s32)data_003BFC48;
}

void initWipeBookStatics()
{
    (s32&)sWipeBookNrvHide = (s32)data_003B2850;
    (s32&)sWipeBookNrvIn = (s32)data_003B2860;
    (s32&)sWipeBookNrvOpen = (s32)data_003B2870;
    (s32&)sWipeBookNrvUnused = (s32)data_003B2880;
    (s32&)sWipeBookNrvClose = (s32)data_003B2890;
    (s32&)sWipeBookNrvNeverSet = (s32)data_003B28A0;
    (s32&)sWipeBookNrvOut = (s32)data_003B28B0;
}

void initPaneTypeInfo()
{
    sPaneTypeInfo.mParent = NULL;
}

void initQuatStatics()
{
    sead::Quatf::unit.x = 0.0f;
    (f32&)data_00430504 = 0.0f;
    data_00430508 = 0.0f;
    (f32&)data_0043050C = 1.0f;
    data_004304F8 = 1.0;
    data_004304E0 = 0.0f;
    data_004304E4 = 0.0f;
    data_004304E8 = 0.0f;
    data_004304EC = 0.0f;
    data_004304F0 = 0.0;
}

void func_003813B0()
{
    constructArray((void*)data_00425F40, (void*)&func_0010CAC0, 8, 0x14);
    data_00425FE0 = 0;
    data_00425FE4 = 0;
    data_00425FE8 = 0;
}

void initBeatBlockStatics()
{
    (s32&)sBeatBlockNrvHide = (s32)data_003BCE90;
    (s32&)sBeatBlockNrvAppear = (s32)data_003BCEA0;
    (s32&)sBeatBlockNrvWait = (s32)data_003BCEB0;
    (s32&)sBeatBlockNrvDisappear = (s32)data_003BCEC0;
}

void initBlockHelpStatics()
{
    (s32&)sBlockHelpNrvWait = (s32)data_003BD054;
}

void initBlockNoteStatics()
{
    (s32&)sBlockNoteNrvNote = (s32)data_003BD064;
}

void initChildStepStatics()
{
    (s32&)sChildStepNrvWait = (s32)data_003C1034;
}

void initCoinPopUpStatics()
{
    (s32&)sCoinPopUpNrvPopUp = (s32)data_003B13F4;
    (s32&)sCoinPopUpNrvOnSpot = (s32)data_003B1404;
    (s32&)sCoinPopUpNrvGot = (s32)data_003B1414;
    (s32&)sCoinPopUpNrvDisappear = (s32)data_003B1424;
}

void initDemoSceneStatics()
{
    (s32&)sDemoSceneNrvStart = (s32)data_003B192C;
    (s32&)sDemoSceneNrvPlay = (s32)data_003B193C;
}

void initFallStoneStatics()
{
    (s32&)sFallStoneNrvWait = (s32)data_003BDA88;
    (s32&)sFallStoneNrvFall = (s32)data_003BDA98;
}

void initFlowerPotStatics()
{
    (s32&)sFlowerPotNrvWait = (s32)data_003C10DC;
}

void initGrassMikeStatics()
{
    (s32&)sGrassMikeNrvWait = (s32)data_003BDF00;
    (s32&)sGrassMikeNrvReaction = (s32)data_003BDF10;
}

void initKickKouraStatics()
{
    (s32&)sKickKouraNrvWait = (s32)data_003B6DDC;
    (s32&)sKickKouraNrvAppear = (s32)data_003B6DEC;
    (s32&)sKickKouraNrvMove = (s32)data_003B6DFC;
    (s32&)sKickKouraNrvBlow = (s32)data_003B6E0C;
}

void initKickStoneStatics()
{
    sKickStoneUpDir.x = 0.0f;
    sKickStoneUpDir.y = 1.0f;
    sKickStoneUpDir.z = 0.0f;
    new ((void*)&sKickStoneNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sKickStoneNrvBury) al::NerveAction();
    (s32&)sKickStoneNrvBury = (s32)data_003BE408;
    new ((void*)&sKickStoneNrvKick) al::NerveAction();
    (s32&)sKickStoneNrvKick = (s32)data_003BE41C;
    new ((void*)&sKickStoneNrvWait) al::NerveAction();
    (s32&)sKickStoneNrvWait = (s32)data_003BE430;
    new ((void*)&sKickStoneNrvHole) al::NerveAction();
    (s32&)sKickStoneNrvHole = (s32)data_003BE444;
    new ((void*)&sKickStoneNrvSink) al::NerveAction();
    (s32&)sKickStoneNrvSink = (s32)data_003BE458;
}

void initKoopaDoorStatics()
{
    (s32&)sKoopaDoorNrvWait = (s32)data_003BA33C;
    (s32&)sKoopaDoorNrvEnter = (s32)data_003BA34C;
    (s32&)sKoopaDoorNrvOpen = (s32)data_003BA35C;
    (s32&)sKoopaDoorNrvStartDemo = (s32)data_003BA36C;
    (s32&)sKoopaDoorNrvRestart = (s32)data_003BA37C;
}

void initKoopaFireStatics()
{
    (s32&)sKoopaFireNrvFly = (s32)data_003C04A4;
    sKoopaFireCheckOffset.x = 0.0f;
    sKoopaFireCheckOffset.y = 15.0f;
    sKoopaFireCheckOffset.z = 0.0f;
}

void initMagicBallStatics()
{
    (s32&)sMagicBallNrvFly = (s32)data_003C0C00;
    (s32&)sMagicBallNrvDisappear = (s32)data_003C0C10;
}

void initMarioFlagStatics()
{
    (s32&)sMarioFlagNrvWait = (s32)data_003B93D8;
    (s32&)sMarioFlagNrvUp = (s32)data_003B93E8;
    (s32&)sMarioFlagNrvStop = (s32)data_003B93F8;
}

void initGameOneUpStatics()
{
    (s32&)sGameOneUpNrvWait = (s32)data_003B8150;
    (s32&)sGameOneUpNrvAppear = (s32)data_003B8160;
}

void initPackunInkStatics()
{
    (s32&)sPackunInkNrvStandBy = (s32)data_003BC0B8;
    (s32&)sPackunInkNrvWait = (s32)data_003BC0C8;
    (s32&)sPackunInkNrvAttackSign = (s32)data_003BC0D8;
    (s32&)sPackunInkNrvAttack = (s32)data_003BC0E8;
    (s32&)sPackunInkNrvPressDown = (s32)data_003BC0F8;
    (s32&)sPackunInkNrvBlowDown = (s32)data_003BC108;
    sPackunInkShootOffset.x = 0.0f;
    sPackunInkShootOffset.y = 140.0f;
    sPackunInkShootOffset.z = 120.0f;
    sPackunInkUnusedColor.r = 1.0f;
    sPackunInkUnusedColor.g = 0.0f;
    sPackunInkUnusedColor.b = 0.0f;
    sPackunInkUnusedColor.a = 1.0f;
    sPackunInkUnusedColor.clamp();
}

void initPaneMovementBoundStatics()
{
    (s32&)sPaneMovementBoundNrvBound = (s32)data_003B99B8;
}

void initPaneMovementSwingStatics()
{
    (s32&)sPaneMovementSwingNrvSwing = (s32)data_003B99E8;
}

void initPauseMenuStatics()
{
    (s32&)sPauseMenuNrvAppear = (s32)data_003B81B4;
    (s32&)sPauseMenuNrvSelect = (s32)data_003B81C4;
    (s32&)sPauseMenuNrvConfirmCourseSelect = (s32)data_003B81D4;
    (s32&)sPauseMenuNrvConfirmTitle = (s32)data_003B81E4;
    (s32&)sPauseMenuNrvEnd = (s32)data_003B81F4;
    (s32&)sPauseMenuNrvEndCourseSelect = (s32)data_003B8204;
    (s32&)sPauseMenuNrvEndTitle = (s32)data_003B8214;
}

void initSamboBodyStatics()
{
    (s32&)sSamboBodyNrvAppear = (s32)data_003BC3CC;
    (s32&)sSamboBodyNrvMove = (s32)data_003BC3DC;
    (s32&)sSamboBodyNrvBlowDown = (s32)data_003BC3EC;
    (s32&)sSamboBodyNrvBlowDownByHead = (s32)data_003BC3FC;
    (s32&)sSamboBodyNrvLand = (s32)data_003BC40C;
}

void initSamboHeadStatics()
{
    (s32&)sSamboHeadNrvSwitchWait = (s32)data_003BC44C;
    (s32&)sSamboHeadNrvRise = (s32)data_003BC45C;
    (s32&)sSamboHeadNrvAppear = (s32)data_003BC46C;
    (s32&)sSamboHeadNrvStand = (s32)data_003BC47C;
    (s32&)sSamboHeadNrvTurnWait = (s32)data_003BC48C;
    (s32&)sSamboHeadNrvMoveRail = (s32)data_003BC49C;
    (s32&)sSamboHeadNrvBrake = (s32)data_003BC4AC;
    (s32&)sSamboHeadNrvBlowDown = (s32)data_003BC4BC;
    (s32&)sSamboHeadNrvFall = (s32)data_003BC4CC;
    (s32&)sSamboHeadNrvLand = (s32)data_003BC4DC;
}

void initSpotlightStatics()
{
    (s32&)sSpotlightNrvAppear = (s32)data_003B2464;
    (s32&)sSpotlightNrvEnd = (s32)data_003B2474;
    (s32&)sSpotlightNrvWait = (s32)data_003B2484;
    (s32&)sSpotlightNrvHide = (s32)data_003B2494;
}

void initSuperLeafStatics()
{
    (s32&)sSuperLeafNrvWait = (s32)data_003B73AC;
    (s32&)sSuperLeafNrvAppearOnSpot = (s32)data_003B73BC;
    (s32&)sSuperLeafNrvPopUpAbove = (s32)data_003B73CC;
    (s32&)sSuperLeafNrvPopUpFront = (s32)data_003B73DC;
    (s32&)sSuperLeafNrvTakeOut = (s32)data_003B73EC;
    (s32&)sSuperLeafNrvFallLeaf = (s32)data_003B73FC;
    (s32&)sSuperLeafNrvOnGround = (s32)data_003B740C;
}

void initSuperStarStatics()
{
    (s32&)sSuperStarNrvWait = (s32)data_003B74B0;
    (s32&)sSuperStarNrvAppearOnSpot = (s32)data_003B74C0;
    (s32&)sSuperStarNrvAppearPopUpAbove = (s32)data_003B74D0;
    (s32&)sSuperStarNrvAppearPopUpForward = (s32)data_003B74E0;
    (s32&)sSuperStarNrvBound = (s32)data_003B74F0;
}

void initSwingLiftStatics()
{
    (s32&)sSwingLiftNrvStandBy = (s32)data_003BF464;
    (s32&)sSwingLiftNrvSwing = (s32)data_003BF474;
}

void initTelescopeStatics()
{
    (s32&)sTelescopeNrvWait = (s32)data_003BF6D0;
    (s32&)sTelescopeNrvBindStart = (s32)data_003BF6E0;
    (s32&)sTelescopeNrvLookStart = (s32)data_003BF6F0;
    (s32&)sTelescopeNrvLook = (s32)data_003BF700;
    (s32&)sTelescopeNrvLookEnd = (s32)data_003BF710;
    (s32&)sTelescopeNrvReaction = (s32)data_003BF720;
    (s32&)sTelescopeNrvReactionTail = (s32)data_003BF730;
    (s32&)sTelescopeNrvReactionTailEnd = (s32)data_003BF740;
    (s32&)sTelescopeNrvStepOnto = (s32)data_003BF750;
    (s32&)sTelescopeNrvStepOff = (s32)data_003BF760;
    (s32&)sKinopioTelescopeStateWaitFoundNrvWait = (s32)data_003BF770;
    (s32&)sKinopioTelescopeStateWaitFoundNrvFound = (s32)data_003BF780;
    (s32&)sTelescopeTargetNrvWait = (s32)data_003BF790;
    (s32&)sTelescopeTargetNrvEnd = (s32)data_003BF7A0;
}

void initTitleLogoStatics()
{
    (s32&)sTitleLogoNrvAppear = (s32)data_003B2564;
    (s32&)sTitleLogoNrvWait = (s32)data_003B2574;
    (s32&)sTitleLogoNrvEnd = (s32)data_003B2584;
    (s32&)sTitleLogoNrvFileAppear = (s32)data_003B2594;
    (s32&)sTitleLogoNrvFileWait = (s32)data_003B25A4;
    (s32&)sTitleLogoNrvBegin = (s32)data_003B25B4;
}

void initTogeMetboStatics()
{
    (s32&)sTogeMetboNrvWander = (s32)data_003BC848;
    (s32&)sTogeMetboNrvTurn = (s32)data_003BC858;
    (s32&)sTogeMetboNrvSearch = (s32)data_003BC868;
    (s32&)sTogeMetboNrvChase = (s32)data_003BC878;
    (s32&)sTogeMetboNrvFall = (s32)data_003BC888;
    (s32&)sTogeMetboNrvLand = (s32)data_003BC898;
    (s32&)sTogeMetboNrvAttackSign = (s32)data_003BC8A8;
    (s32&)sTogeMetboNrvAttackJump = (s32)data_003BC8B8;
    (s32&)sTogeMetboNrvAttackFall = (s32)data_003BC8C8;
    (s32&)sTogeMetboNrvAttackEnd = (s32)data_003BC8D8;
    (s32&)sTogeMetboNrvSwoon = (s32)data_003BC8E8;
    (s32&)sTogeMetboNrvRecoverSign = (s32)data_003BC8F8;
    (s32&)sTogeMetboNrvRecover = (s32)data_003BC908;
    (s32&)sTogeMetboNrvPressDown = (s32)data_003BC918;
    (s32&)sTogeMetboNrvBlowDown = (s32)data_003BC928;
    (s32&)sTogeMetboNrvTailDown = (s32)data_003BC938;
    (s32&)sTogeMetboNrvReactionFireBall = (s32)data_003BC948;
    sTogeMetboShadowSizeRate.x = 1.0f;
    sTogeMetboShadowSizeRate.y = 0.6f;
    sTogeMetboShadowSizeRate.z = 1.0f;
    sTogeMetboWalkerStateParam.mGravity = 4.0f;
    sTogeMetboWalkerStateParam.mAirFriction = 0.98f;
    sTogeMetboWalkerStateParam.mGroundFriction = 0.85f;
    sTogeMetboWalkerStateParam.mFindDistance = 250.0f;
    sTogeMetboWalkerStateParam.mSightDistance = 800.0f;
    sTogeMetboWalkerStateParam.mSightDegreeH = 180.0f;
    sTogeMetboWalkerStateParam.mSightDegreeV = 70.0f;
    sTogeMetboWalkerStateParam.mFallCheckDistance = 500.0f;
    new ((void*)&sTogeMetboWalkerStateWanderParam) WalkerStateWanderParam(0x1E, 0x5A, "Walk", 0.7f, 3.0f, 10.0f, "Wait");
    new ((void*)&sTogeMetboWalkerStateChaseParam) WalkerStateChaseParam(false, true, "Run", 1.8f, 60.0f, 150.0f, 6.0f, 15.0f, "Wait");
    __aeabi_atexit();
}

void initBgmLineStatics()
{
    (s32&)sBgmLineNrvStartPaused = (s32)data_003AEA74;
    (s32&)sBgmLineNrvStartDelayed = (s32)data_003AEA84;
    (s32&)sBgmLineNrvWait = (s32)data_003AEA94;
    (s32&)sBgmLineNrvStartAfterStop = (s32)data_003AEAA4;
    (s32&)sBgmLineNrvStop = (s32)data_003AEAB4;
}

void initLightTypeInfo()
{
    sLightTypeInfo.mParent = &sTransformNodeTypeInfo;
}

void initModelTypeInfo()
{
    sModelTypeInfo.mParent = &sTransformNodeTypeInfo;
}

void initVramBaseStatics()
{
    sVertexBufferBase = (u32)nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000)) >> 3;
}

void initMainThreadStatics()
{
    nn::Handle handle;
    sMainThread.mHandle = 0;
    handle.mValue = 0;
    s32 result = nn::svc::DuplicateHandle(&handle, cCurrentThread_003A2100);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailedResult(result);
    sMainThread.mHandle = handle.mValue;
    sMainThread.mCanFinalize = false;
    data_003E25BD = 0;
    __aeabi_atexit();
}

void initializeStaticColors()
{
    data_003E25E0 = 0xFF;
    data_003E25E4 = (s32)(s32)0x808080FF;
    data_003E25E8 = -1;
    data_003E25EC = (s32)(s32)0xFF0000FF;
    data_003E25F0 = (s32)0xFF0000FF ^ (s32)0xFF0000FF >> 8;
    data_003E25F4 = 0xFFFF;
    data_003E25F8 = -0xFF01;
    data_003E25FC = (s32)(s32)0xFF00FFFF;
    data_003E2600 = 0xFFFFFF;
    sColorBlack.r = 0.0f;
    sColorBlack.g = 0.0f;
    sColorBlack.b = 0.0f;
    sColorBlack.a = 1.0f;
    sColorBlack.clamp();
    sColorGray.r = 0.5f;
    sColorGray.g = 0.5f;
    sColorGray.b = 0.5f;
    sColorGray.a = 1.0f;
    sColorGray.clamp();
    sColorWhite.r = 1.0f;
    sColorWhite.g = 1.0f;
    sColorWhite.b = 1.0f;
    sColorWhite.a = 1.0f;
    sColorWhite.clamp();
    sColorRed.r = 1.0f;
    sColorRed.g = 0.0f;
    sColorRed.b = 0.0f;
    sColorRed.a = 1.0f;
    sColorRed.clamp();
    sColorGreen.r = 0.0f;
    sColorGreen.g = 1.0f;
    sColorGreen.b = 0.0f;
    sColorGreen.a = 1.0f;
    sColorGreen.clamp();
    cDefaultClearColor.r = 0.0f;
    cDefaultClearColor.g = 0.0f;
    cDefaultClearColor.b = 1.0f;
    cDefaultClearColor.a = 1.0f;
    cDefaultClearColor.clamp();
    sColorYellow.r = 1.0f;
    sColorYellow.g = 1.0f;
    sColorYellow.b = 0.0f;
    sColorYellow.a = 1.0f;
    sColorYellow.clamp();
    sColorMagenta.r = 1.0f;
    sColorMagenta.g = 0.0f;
    sColorMagenta.b = 1.0f;
    sColorMagenta.a = 1.0f;
    sColorMagenta.clamp();
    sColorCyan.r = 0.0f;
    sColorCyan.g = 1.0f;
    sColorCyan.b = 1.0f;
    sColorCyan.a = 1.0f;
    sColorCyan.clamp();
}

void initAppearStepStatics()
{
    (s32&)sAppearStepNrvAppear = (s32)data_003BCDC4;
    (s32&)sAppearStepNrvWait = (s32)data_003BCDD4;
    (s32&)sAppearStepNrvDisappear = (s32)data_003BCDE4;
    (s32&)sAppearStepNrvEnd = (s32)data_003BCDF4;
}

void initAssistItemStatics()
{
    (s32&)sAssistItemNrvAppear = (s32)data_003B6BE0;
    (s32&)sAssistItemNrvPopUpAbove = (s32)data_003B6BF0;
    (s32&)sAssistItemNrvPopUpFront = (s32)data_003B6C00;
    (s32&)sAssistItemNrvLeaf = (s32)data_003B6C10;
    (s32&)sAssistItemNrvWait = (s32)data_003B6C20;
}

void initBlindCloudStatics()
{
    new ((void*)&sBlindCloudNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sBlindCloudNrvStandBy) al::NerveAction();
    (s32&)sBlindCloudNrvStandBy = (s32)data_003BCFC4;
    new ((void*)&sBlindCloudNrvWait) al::NerveAction();
    (s32&)sBlindCloudNrvWait = (s32)data_003BCFD8;
    new ((void*)&sBlindCloudNrvMove) al::NerveAction();
    (s32&)sBlindCloudNrvMove = (s32)data_003BCFEC;
    new ((void*)&sBlindCloudNrvStop) al::NerveAction();
    (s32&)sBlindCloudNrvStop = (s32)data_003BD000;
}

void initBlockBrickStatics()
{
    (s32&)sBlockBrickNrvWait = (s32)data_003BD014;
    (s32&)sBlockBrickNrvPunch = (s32)data_003BD024;
    (s32&)sBlockBrickNrvBreak = (s32)data_003BD034;
}

void initButtonBackStatics()
{
    (s32&)sButtonBackNrvAppear = (s32)data_003B9650;
    (s32&)sButtonBackNrvWait = (s32)data_003B9660;
    (s32&)sButtonBackNrvEnd = (s32)data_003B9670;
}

void initCameraMenuStatics()
{
    (s32&)sCameraMenuNrvWait = (s32)data_003B7974;
    (s32&)sCameraMenuNrvRotateLeft = (s32)data_003B7984;
    (s32&)sCameraMenuNrvRotateRight = (s32)data_003B7994;
}

void initDokanGuideStatics()
{
    (s32&)sDokanGuideNrvAppear = (s32)data_003B9694;
    (s32&)sDokanGuideNrvWait = (s32)data_003B96A4;
    (s32&)sDokanGuideNrvEnd = (s32)data_003B96B4;
}

void initDossunTailStatics()
{
    (s32&)sDossunTailNrvWait = (s32)data_003BACC8;
    (s32&)sDossunTailNrvJumpSign = (s32)data_003BACD8;
    (s32&)sDossunTailNrvJump = (s32)data_003BACE8;
    (s32&)sDossunTailNrvFallSign = (s32)data_003BACF8;
    (s32&)sDossunTailNrvFall = (s32)data_003BAD08;
    (s32&)sDossunTailNrvLand = (s32)data_003BAD18;
    (s32&)sDossunTailNrvTurn = (s32)data_003BAD28;
    sDossunTailItemOffset.x = 0.0f;
    sDossunTailItemOffset.y = 50.0f;
    sDossunTailItemOffset.z = 0.0f;
}

void initFireFlowerStatics()
{
    (s32&)sFireFlowerNrvWait = (s32)data_003B6CFC;
    (s32&)sFireFlowerNrvAppearOnSpot = (s32)data_003B6D0C;
    (s32&)sFireFlowerNrvPopUpAbove = (s32)data_003B6D1C;
    (s32&)sFireFlowerNrvPopUpFront = (s32)data_003B6D2C;
    (s32&)sFireFlowerNrvTakeOut = (s32)data_003B6D3C;
    (s32&)sFireFlowerNrvOnGround = (s32)data_003B6D4C;
}

void initFugumannenStatics()
{
    (s32&)sFugumannenNrvMove = (s32)data_003BAD48;
    (s32&)sFugumannenNrvMove2 = (s32)data_003BAD58;
    (s32&)sFugumannenNrvBlowDown = (s32)data_003BAD68;
}

void initGameSystemStatics()
{
    s32 sMainThreadPriority2 = sMainThreadPriority;
    data_003E2A78 = (S_003E23CC*)sMainThreadPriority2;
    cFileLoadPriorityPlay = sMainThreadPriority2 + 1;
    cFileLoadPriorityBoot = sMainThreadPriority2 - 1;
    data_003E2A88 = sMainThreadPriority2 + 2;
    data_003E2A84 = sMainThreadPriority2 + 1;
    data_003E2A8C = sMainThreadPriority2 + 2;
    data_003E2A90 = sMainThreadPriority2 + 3;
    (s32&)sGameSystemNrvRun = (s32)data_003A2990;
}

void initHammerBrosStatics()
{
    (s32&)sHammerBrosNrvSwitchWait = (s32)data_003BB264;
    (s32&)sHammerBrosNrvWait = (s32)data_003BB274;
    (s32&)sHammerBrosNrvAppear = (s32)data_003BB284;
    (s32&)sHammerBrosNrvMove = (s32)data_003BB294;
    (s32&)sHammerBrosNrvMoveFar = (s32)data_003BB2A4;
    (s32&)sHammerBrosNrvAttack = (s32)data_003BB2B4;
    (s32&)sHammerBrosNrvPressDown = (s32)data_003BB2C4;
    (s32&)sHammerBrosNrvPressDownBlow = (s32)data_003BB2D4;
    (s32&)sHammerBrosNrvBlowDown = (s32)data_003BB2E4;
    (s32&)sHammerBrosNrvHipDropDown = (s32)data_003BB2F4;
    (s32&)sHammerBrosNrvDead = (s32)data_003BB304;
}

void initPhotoWriterStatics()
{
    s32 sMainThreadPriority2 = sMainThreadPriority;
    data_003EF218 = (S_003E23CC*)sMainThreadPriority2;
    data_003EF220 = sMainThreadPriority2 + 1;
    data_003EF21C = sMainThreadPriority2 - 1;
    sPhotoWriterThreadPriority = sMainThreadPriority2 + 1;
    data_003EF228 = sMainThreadPriority2 + 2;
    data_003EF22C = sMainThreadPriority2 + 2;
    data_003EF230 = sMainThreadPriority2 + 3;
}

void initKillerTailStatics()
{
    (s32&)sKillerTailNrvAppear = (s32)data_003C09D8;
    (s32&)sKillerTailNrvFly = (s32)data_003C09E8;
    (s32&)sKillerTailNrvPressDown = (s32)data_003C09F8;
    (s32&)sKillerTailNrvExplosion = (s32)data_003C0A08;
    (s32&)sKillerTailNrvHipDropDown = (s32)data_003C0A18;
    (s32&)sKillerTailNrvBlowDown = (s32)data_003C0A28;
    (s32&)sKillerTailNrvSpin = (s32)data_003C0A38;
    (s32&)sKillerTailNrvReflect = (s32)data_003C0A48;
    new ((void*)&sKillerTailBlowDownParam) EnemyStateBlowDownParam();
    new ((void*)&sKillerTailHipDropDownParam) EnemyStatePressDownParam();
}

void initKuriboTailStatics()
{
    (s32&)sKuriboTailNrvSwitchWait = (s32)data_003BBBAC;
    (s32&)sKuriboTailNrvWalk = (s32)data_003BBBBC;
    (s32&)sKuriboTailNrvJumpSign = (s32)data_003BBBCC;
    (s32&)sKuriboTailNrvJump = (s32)data_003BBBDC;
    (s32&)sKuriboTailNrvJumpWait = (s32)data_003BBBEC;
    (s32&)sKuriboTailNrvLand = (s32)data_003BBBFC;
    (s32&)sKuriboTailNrvFall = (s32)data_003BBC0C;
    (s32&)sKuriboTailNrvAttack = (s32)data_003BBC1C;
    (s32&)sKuriboTailNrvTurn = (s32)data_003BBC2C;
    (s32&)sKuriboTailNrvPressDown = (s32)data_003BBC3C;
    (s32&)sKuriboTailNrvHipDropDown = (s32)data_003BBC4C;
    (s32&)sKuriboTailNrvBlowDown = (s32)data_003BBC5C;
}

void initLavaGeyserStatics()
{
    (s32&)sLavaGeyserNrvSwitchWait = (s32)data_003BE698;
    (s32&)sLavaGeyserNrvDelay = (s32)data_003BE6A8;
    (s32&)sLavaGeyserNrvUnderLava = (s32)data_003BE6B8;
    (s32&)sLavaGeyserNrvAppearSign = (s32)data_003BE6C8;
    (s32&)sLavaGeyserNrvAppear = (s32)data_003BE6D8;
    (s32&)sLavaGeyserNrvTopLava = (s32)data_003BE6E8;
    (s32&)sLavaGeyserNrvDisappear = (s32)data_003BE6F8;
}

void initLiftGeyserStatics()
{
    (s32&)sLiftGeyserNrvSwitchWait = (s32)data_003BE738;
    (s32&)sLiftGeyserNrvWait = (s32)data_003BE748;
    (s32&)sLiftGeyserNrvEmitSign = (s32)data_003BE758;
    (s32&)sLiftGeyserNrvEmit = (s32)data_003BE768;
    (s32&)sLiftGeyserNrvFall = (s32)data_003BE778;
}

void initNeedleTrapStatics()
{
    (s32&)sNeedleTrapNrvSwitchWait = (s32)data_003BEA5C;
    (s32&)sNeedleTrapNrvDelay = (s32)data_003BEA6C;
    (s32&)sNeedleTrapNrvWait = (s32)data_003BEA7C;
    (s32&)sNeedleTrapNrvAttackSign = (s32)data_003BEA8C;
    (s32&)sNeedleTrapNrvAttack = (s32)data_003BEA9C;
    (s32&)sNeedleTrapNrvAttackEnd = (s32)data_003BEAAC;
}
