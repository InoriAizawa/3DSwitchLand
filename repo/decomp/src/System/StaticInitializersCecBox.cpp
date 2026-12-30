#include "System/StaticInitializersCecBox.hpp"

#include "Boss/BunbunStateBattleVs2Parts.hpp"
#include "Boss/KoopaStatePunch.hpp"
#include "Boss/KoopaStateThrowGorori.hpp"
#include "Boss/PunpunBoomerangCatchable.hpp"
#include "Boss/PunpunBoomerangParts.hpp"
#include "Boss/PunpunMovePoint.hpp"
#include "Boss/PunpunStateBattleVs1.hpp"
#include "Boss/PunpunStateBattleVs2Parts.hpp"
#include "Boss/PunpunStateBattleVs4.hpp"
#include "Boss/PunpunStateMoveJumpStart.hpp"
#include "Demo/DemoSwitch.hpp"
#include "Demo/DemoSwitchCut.hpp"
#include "Demo/StartEventDoor.hpp"
#include "Enemy/BlockDragonBody.hpp"
#include "Enemy/BlockDragonHead.hpp"
#include "Enemy/BlockDragonTail.hpp"
#include "Enemy/BrosStateAppear.hpp"
#include "Enemy/GororiGeneratorParts.hpp"
#include "Enemy/KillerGeneratorParts.hpp"
#include "Enemy/PackunInk.hpp"
#include "Enemy/StereoCamera.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/WalkerStateFall.hpp"
#include "Item/BoomerangFlower.hpp"
#include "Item/ItemStateAppearOnSpot.hpp"
#include "Item/ItemStockDirectorDraw.hpp"
#include "Layout/ButtonItemStockParts.hpp"
#include "Layout/CameraMenu.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/WindowSave.hpp"
#include "Library/Collision/SphereMoveCheck.hpp"
#include "Library/Collision/SphereMoveTriangleFilter.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Eft/S_0042487C.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BrosStateAppearNrvJump.hpp"
#include "Library/Nerve/CourseSelectMapNrvUnused.hpp"
#include "Library/Nerve/EffectObjSwitchNrvOn.hpp"
#include "Library/Nerve/FloaterMapPartsNrvBack.hpp"
#include "Library/Nerve/FloaterMapPartsNrvWait.hpp"
#include "Library/Nerve/ItemStockDirectorNrvStartWarp.hpp"
#include "Library/Nerve/KeyMoveMapPartsNrvActivate.hpp"
#include "Library/Nerve/KeyMoveMapPartsNrvMove.hpp"
#include "Library/Nerve/KeyMoveMapPartsNrvMoveSign.hpp"
#include "Library/Nerve/KeyMoveMapPartsNrvStop.hpp"
#include "Library/Nerve/KeyMoveMapPartsNrvStopSign.hpp"
#include "Library/Nerve/KeyMoveMapPartsNrvWait.hpp"
#include "Library/Nerve/NerveAction.hpp"
#include "Library/Nerve/al__SwingMovementNrvMove.hpp"
#include "Library/Nerve/al__SwingMovementNrvStop.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nw/AnimBlender.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/ParticleSet.hpp"
#include "Library/Nw/ResVertexLight.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SoundPlayer.hpp"
#include "Library/Sead/NullStreamSrc.hpp"
#include "Library/Sound/SoundEmitter3D.hpp"
#include "Library/Sound/SoundEmitterAmbient.hpp"
#include "MapObj/CandlestandFire.hpp"
#include "MapObj/EffectObjSensor.hpp"
#include "MapObj/EffectObjStream.hpp"
#include "MapObj/FloaterMapPartsParts.hpp"
#include "MapObj/FrameOutChecker.hpp"
#include "MapObj/GeneratorBoxHop.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerFireBallAttack.hpp"
#include "Player/PlayerThrowAttackInfo.hpp"
#include "Raw.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductSequenceMysteryBox.hpp"
#include "Sound/LuigiSoundReplacer.hpp"
#include "Sound/PlayerSoundReplacer.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

extern u8 data_003A27E6[];
extern f32 data_003A2A8C;
extern u8 data_003A8B18[];
extern u8 data_003A8B28[];
extern u8 data_003A8B38[];
extern u8 data_003A8B48[];
extern u8 data_003A8B58[];
extern u8 data_003A8B68[];
extern u8 data_003A8B78[];
extern u8 data_003A8B88[];
extern u8 data_003A8B98[];
extern u8 data_003A8BA8[];
extern u8 data_003A8BB8[];
extern u8 data_003A8BC8[];
extern u8 data_003A8E90[];
extern u8 data_003A8EA0[];
extern u8 data_003A8EB0[];
extern u8 data_003A8EC0[];
extern u8 data_003A8ED0[];
extern u8 data_003A8EE0[];
extern u8 data_003A8EF0[];
extern u8 data_003A8F00[];
extern u8 data_003A8F10[];
extern u8 data_003A8F20[];
extern u8 data_003A8F30[];
extern u8 data_003A8FA0[];
extern u8 data_003AC7CC[];
extern u8 data_003B1BE4[];
extern u8 data_003B1BF4[];
extern u8 data_003B1C04[];
extern u8 data_003B1C14[];
extern u8 data_003B1C24[];
extern u8 data_003B1C34[];
extern u8 data_003B2158[];
extern u8 data_003B2168[];
extern u8 data_003B2178[];
extern u8 data_003B2188[];
extern u8 data_003B2198[];
extern u8 data_003B21A8[];
extern u8 data_003B21B8[];
extern u8 data_003B21C8[];
extern u8 data_003B6C38[];
extern u8 data_003B6C48[];
extern u8 data_003B6C58[];
extern u8 data_003B6C68[];
extern u8 data_003B6C78[];
extern u8 data_003B6C88[];
extern u8 data_003B7DB8[];
extern u8 data_003B7DC8[];
extern u8 data_003B7DD8[];
extern u8 data_003B8114[];
extern u8 data_003B8124[];
extern u8 data_003B8BD4[];
extern u8 data_003B8BE4[];
extern u8 data_003B8BF4[];
extern u8 data_003B8C04[];
extern u8 data_003B8C14[];
extern u8 data_003B9254[];
extern u8 data_003B9264[];
extern u8 data_003B9274[];
extern u8 data_003BB1EC[];
extern u8 data_003BB1FC[];
extern u8 data_003BB20C[];
extern u8 data_003BB21C[];
extern u8 data_003BB22C[];
extern u8 data_003BB23C[];
extern u8 data_003BB9BC[];
extern u8 data_003BB9CC[];
extern u8 data_003BC5B8[];
extern u8 data_003BC5C8[];
extern u8 data_003BCEFC[];
extern u8 data_003BCF0C[];
extern u8 data_003BCF1C[];
extern u8 data_003BD390[];
extern u8 data_003BD97C[];
extern u8 data_003BD98C[];
extern u8 data_003BD9AC[];
extern u8 data_003BD9C4[];
extern u8 data_003BD9D4[];
extern u8 data_003BDAC0[];
extern u8 data_003BDAD4[];
extern u8 data_003BDAE8[];
extern u8 data_003BDB0C[];
extern u8 data_003BDB1C[];
extern u8 data_003BDB2C[];
extern u8 data_003BDC74[];
extern u8 data_003BDC84[];
extern u8 data_003BDC94[];
extern u8 data_003BDCA4[];
extern u8 data_003BDCB4[];
extern u8 data_003BE330[];
extern u8 data_003BE344[];
extern u8 data_003BE358[];
extern u8 data_003BE36C[];
extern u8 data_003BE380[];
extern u8 data_003BE394[];
extern u8 data_003BE3A8[];
extern u8 data_003C01A8[];
extern u8 data_003C01B8[];
extern u8 data_003C0338[];
extern u8 data_003C0348[];
extern u8 data_003C0358[];
extern u8 data_003C0368[];
extern u8 data_003C0378[];
extern u8 data_003C0388[];
extern u8 data_003C0398[];
extern u8 data_003C03A8[];
extern u8 data_003C03B8[];
extern u8 data_003C03C8[];
extern u8 data_003C03D8[];
extern u8 data_003C056C[];
extern u8 data_003C057C[];
extern u8 data_003C058C[];
extern u8 data_003C05BC[];
extern u8 data_003C05CC[];
extern u8 data_003C05DC[];
extern u8 data_003C0654[];
extern u8 data_003C0664[];
extern u8 data_003C0674[];
extern u8 data_003C0790[];
extern u8 data_003C07A0[];
extern u8 data_003C0C5C[];
extern u8 data_003C0C6C[];
extern u8 data_003C0C7C[];
extern u8 data_003C0C8C[];
extern u8 data_003C0E24[];
extern u8 data_003C0E34[];
extern u8 data_003C126C[];
extern u8 data_003C127C[];
extern u8 data_003C1654[];
extern u8 data_003C1E20[];
extern u8 data_003C1E30[];
extern u8 data_003C1E40[];
extern u8 data_003C1E50[];
extern u8 data_003C1E60[];
extern u8 data_003C1E70[];
extern u8 data_003C1E80[];
extern u8 data_003C1E90[];
extern u8 data_003C1EA0[];
extern u8 data_003C1EB0[];
extern u8 data_003C1EC0[];
extern u8 data_003C1ED0[];
extern u8 data_003C1EE0[];
extern u8 data_003C1EF0[];
extern u8 data_003C1F10[];
extern u8 data_003C1F20[];
extern u8 data_003C1F30[];
extern u8 data_003C1F40[];
extern u8 data_003C1F50[];
extern u8 data_003C1F60[];
extern u8 data_003C1F70[];
extern u8 data_003C1F80[];
extern u8 data_003C1F90[];
extern u8 data_003C1FA0[];
extern u8 data_003C1FB0[];
extern u8 data_003C1FC0[];
extern u8 data_003C1FD0[];
extern u8 data_003C1FE0[];
extern u8 data_003C1FF0[];
extern u8 data_003C2000[];
extern u8 data_003C2010[];
extern u8 data_003C2020[];
extern u8 data_003C2030[];
extern u8 data_003C2040[];
extern u8 data_003C2050[];
extern u8 data_003C2060[];
extern u8 data_003C2070[];
extern u8 data_003C2080[];
extern u8 data_003C2090[];
extern u8 data_003C20A0[];
extern u8 data_003C20B0[];
extern u8 data_003C20C0[];
extern u8 data_003C20D0[];
extern u8 data_003C2100[];
extern u8 data_003C2110[];
extern u8 data_003C2120[];
extern u8 data_003C2130[];
extern u8 data_003C2140[];
extern u8 data_003C2150[];
extern u8 data_003C2840[];
extern u8 data_003C2850[];
extern u8 data_003C28B4[];
extern u8 data_003C28C4[];
extern u8 data_003C28D4[];
extern u8 data_003C28E4[];
extern u8 data_003C28F4[];
extern u8 data_003D583C[];
extern u8 data_003D584C[];
extern u8 data_003D585C[];
extern u8 data_003D586C[];
extern u8 data_003D587C[];
extern u8 data_003D6378[];
extern u8 data_003D9BEC[];
extern s32 data_003E2AE8;
extern sead::NullStreamSrc sNullStreamSrc;
extern s32 data_003EF8B8;
extern f32 data_003F035C;
extern f32 data_003F0360;
extern f32 data_003F0364;
extern f32 data_003F0368;
extern f32 data_003F09A4;
extern f32 data_003F09A8;
extern CourseSelectMapNrvUnused sCourseSelectMapNrvUnused;
extern FloaterMapPartsNrvWait sFloaterMapPartsNrvWait;
extern FloaterMapPartsNrvBack sFloaterMapPartsNrvBack;
extern KeyMoveMapPartsNrvActivate sKeyMoveMapPartsNrvActivate;
extern KeyMoveMapPartsNrvWait sKeyMoveMapPartsNrvWait;
extern KeyMoveMapPartsNrvMoveSign sKeyMoveMapPartsNrvMoveSign;
extern KeyMoveMapPartsNrvMove sKeyMoveMapPartsNrvMove;
extern KeyMoveMapPartsNrvStopSign sKeyMoveMapPartsNrvStopSign;
extern KeyMoveMapPartsNrvStop sKeyMoveMapPartsNrvStop;
extern s32 data_003F3608;
extern s32 sNdmLockCount;
extern s32 data_00424878;
extern f32 data_00430010;
extern f32 data_00430014;
extern f32 data_00430018;
extern f32 data_00430028;
extern f32 data_0043002C;
extern f32 data_00430030;

void initCecBoxStatics()
{
    s32 isBufferFailed;
    s32 isBoxFailed;
    sCecBoxLock.mLock = 0;
    do {
        s32 oldBoxValue = ldrex((s32)&sCecBoxLock);
        isBoxFailed = strex(1, (s32)&sCecBoxLock);
    } while (isBoxFailed != 0);
    sCecBoxLock.mOwner = 0;
    sCecBoxLock.mLockCount = 0;
    sCecBufferLock.mLock = 0;
    do {
        s32 oldBufferValue = ldrex((s32)&sCecBufferLock);
        isBufferFailed = strex(1, (s32)&sCecBufferLock);
    } while (isBufferFailed != 0);
    sCecBufferLock.mOwner = 0;
    sCecBufferLock.mLockCount = 0;
    __aeabi_atexit();
}

void initAnimObjectTypeInfo()
{
    sAnimObjectTypeInfo.mParent = NULL;
}

void initWarningStatics()
{
    data_00424878 = (s32)data_003D9868;
    data_00424880 = (S_0042487C*)&sWarningSlots;
    data_00424884 = 0;
    sWarningSlots.mStartEnd.mPrev = &sWarningSlots.mStartEnd;
    __aeabi_atexit();
}

void initSafeStringStatics()
{
    new ((void*)&sEmptyString) sead::SafeString("");
    (s32&)sEmptyWideString = (s32)data_003D9C60;
    sEmptyWideString.mStringTop = (const char16*)data_003A27E6;
    __aeabi_atexit();
}

// The numbers 76.8 and 46.08; nothing uses them.
void func_00386EF0()
{
    data_003F09A4 = 76.8f;
    data_003F09A8 = 46.08f;
}

void func_00386F10()
{
    data_003EF8B8 = (s32)data_003AC7CC;
    __aeabi_atexit();
}

void initBasicSoundTypeInfo()
{
    sBasicSoundTypeInfo.mParent = NULL;
}

void initBeatBlockHolderStatics()
{
    (s32&)sBeatBlockHolderNrvAppear = (s32)data_003BCEFC;
    (s32&)sBeatBlockHolderNrvAppearDisappear = (s32)data_003BCF0C;
    (s32&)sBeatBlockHolderNrvSwitch = (s32)data_003BCF1C;
}

void initBlockDragonBodyStatics()
{
    (s32&)sBlockDragonBodyNrvBefore = (s32)data_003C056C;
    (s32&)sBlockDragonBodyNrvAfter = (s32)data_003C057C;
    (s32&)sBlockDragonBodyNrvDown = (s32)data_003C058C;
}

void initBlockDragonHeadStatics()
{
    (s32&)sBlockDragonHeadNrvWait = (s32)data_003C05BC;
    (s32&)sBlockDragonHeadNrvDamage = (s32)data_003C05CC;
    (s32&)sBlockDragonHeadNrvDown = (s32)data_003C05DC;
    data_00430010 = 0.0f;
    data_00430014 = 150.0f;
    data_00430018 = 0.0f;
}

void initBlockDragonTailStatics()
{
    (s32&)sBlockDragonTailNrvWait = (s32)data_003C0654;
    (s32&)sBlockDragonTailNrvDamage = (s32)data_003C0664;
    (s32&)sBlockDragonTailNrvDown = (s32)data_003C0674;
    data_00430028 = 0.0f;
    data_0043002C = 150.0f;
    data_00430030 = 0.0f;
}

void initBoomerangFlowerStatics()
{
    (s32&)sBoomerangFlowerNrvWait = (s32)data_003B6C38;
    (s32&)sBoomerangFlowerNrvAppearOnSpot = (s32)data_003B6C48;
    (s32&)sBoomerangFlowerNrvPopUpAbove = (s32)data_003B6C58;
    (s32&)sBoomerangFlowerNrvPopUpFront = (s32)data_003B6C68;
    (s32&)sBoomerangFlowerNrvTakeOut = (s32)data_003B6C78;
    (s32&)sBoomerangFlowerNrvOnGround = (s32)data_003B6C88;
}

void initBrosStateAppearStatics()
{
    (s32&)sBrosStateAppearNrvJump = (s32)data_003C0790;
    (s32&)sBrosStateAppearNrvJumpEnd = (s32)data_003C07A0;
}

void initBunbunStateBattleVs2Statics()
{
    (s32&)sBunbunStateBattleVs2NrvWait = (s32)data_003C0338;
    (s32&)sBunbunStateBattleVs2NrvSpinAttack = (s32)data_003C0348;
    (s32&)sBunbunStateBattleVs2NrvTired = (s32)data_003C0358;
    (s32&)sBunbunStateBattleVs2NrvRecoverSign = (s32)data_003C0368;
    (s32&)sBunbunStateBattleVs2NrvRecover = (s32)data_003C0378;
    (s32&)sBunbunStateBattleVs2NrvPressDown = (s32)data_003C0388;
    (s32&)sBunbunStateBattleVs2NrvFireBallDown = (s32)data_003C0398;
    (s32&)sBunbunStateBattleVs2NrvTailDown = (s32)data_003C03A8;
    (s32&)sBunbunStateBattleVs2NrvKouraAttack = (s32)data_003C03B8;
    (s32&)sBunbunStateBattleVs2NrvDie = (s32)data_003C03C8;
    (s32&)sBunbunStateBattleVs2NrvDiePressDown = (s32)data_003C03D8;
}

void initButtonItemStockStatics()
{
    (s32&)sButtonItemStockNrvNoItem = (s32)data_003B2158;
    (s32&)sButtonItemStockNrvGetWait = (s32)data_003B2168;
    (s32&)sButtonItemStockNrvGet = (s32)data_003B2178;
    (s32&)sButtonItemStockNrvWait = (s32)data_003B2188;
    (s32&)sButtonItemStockNrvUse = (s32)data_003B2198;
    (s32&)sButtonItemStockNrvConfirm = (s32)data_003B21A8;
    (s32&)sButtonItemStockNrvInvalid = (s32)data_003B21B8;
    (s32&)sButtonItemStockNrvOff = (s32)data_003B21C8;
}

void initCandlestandFireStatics()
{
    (s32&)sCandlestandFireNrvWait = (s32)data_003BD390;
}

void initCourseSelectMapStatics()
{
    (s32&)sCourseSelectMapNrvAppear = (s32)data_003B7DB8;
    (s32&)sCourseSelectMapNrvWait = (s32)data_003B7DC8;
    (s32&)sCourseSelectMapNrvUnused = (s32)data_003B7DD8;
}

void initDemoSwitchStatics()
{
    (s32&)sDemoSwitchNrvWait = (s32)data_003B8BD4;
    (s32&)sDemoSwitchNrvOnDelay = (s32)data_003B8BE4;
    (s32&)sDemoSwitchNrvOn = (s32)data_003B8BF4;
    (s32&)sDemoSwitchNrvOffDelay = (s32)data_003B8C04;
    (s32&)sDemoSwitchNrvOff = (s32)data_003B8C14;
}

void initEffectObjSensorStatics()
{
    (s32&)sEffectObjSensorNrvWait = (s32)data_003BD97C;
    (s32&)sEffectObjSensorNrvEmit = (s32)data_003BD98C;
}

void initEffectObjStreamStatics()
{
    (s32&)sEffectObjStreamNrvWait = (s32)data_003BD9AC;
}

void initEffectObjSwitchStatics()
{
    (s32&)sEffectObjSwitchNrvOff = (s32)data_003BD9C4;
    (s32&)sEffectObjSwitchNrvOn = (s32)data_003BD9D4;
}

void initFloaterMapPartsStatics()
{
    new ((void*)&sFloaterMapPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sFloaterMapPartsNrvWait) al::NerveAction();
    (s32&)sFloaterMapPartsNrvWait = (s32)data_003BDAC0;
    new ((void*)&sFloaterMapPartsNrvAdvance) al::NerveAction();
    (s32&)sFloaterMapPartsNrvAdvance = (s32)data_003BDAD4;
    new ((void*)&sFloaterMapPartsNrvBack) al::NerveAction();
    (s32&)sFloaterMapPartsNrvBack = (s32)data_003BDAE8;
}

void initFrameOutCheckerStatics()
{
    (s32&)sFrameOutCheckerNrvStart = (s32)data_003BDB0C;
    (s32&)sFrameOutCheckerNrvCheck = (s32)data_003BDB1C;
    (s32&)sFrameOutCheckerNrvEnd = (s32)data_003BDB2C;
}

void initPlayerSoundReplacerStatics()
{
    new ((void*)&sPlayerSoundReplacer) PlayerSoundReplacer();
    new ((void*)&sLuigiSoundReplacer) LuigiSoundReplacer();
    __aeabi_atexit();
}

void initGeneratorBoxHopStatics()
{
    (s32&)sGeneratorBoxHopNrvWait = (s32)data_003BDC74;
    (s32&)sGeneratorBoxHopNrvReaction = (s32)data_003BDC84;
    (s32&)sGeneratorBoxHopNrvTimeUp = (s32)data_003BDC94;
    (s32&)sGeneratorBoxHopNrvEmpty = (s32)data_003BDCA4;
    (s32&)sGeneratorBoxHopNrvRecover = (s32)data_003BDCB4;
}

void initGororiGeneratorStatics()
{
    (s32&)sGororiGeneratorNrvStandBy = (s32)data_003BB1EC;
    (s32&)sGororiGeneratorNrvStop = (s32)data_003BB1FC;
    (s32&)sGororiGeneratorNrvReload = (s32)data_003BB20C;
    (s32&)sGororiGeneratorNrvWait = (s32)data_003BB21C;
    (s32&)sGororiGeneratorNrvLoad = (s32)data_003BB22C;
    (s32&)sGororiGeneratorNrvSearch = (s32)data_003BB23C;
}

void initGuideMiiPresentStatics()
{
    (s32&)sGuideMiiPresentNrvWait = (s32)data_003C1654;
    sGuideMiiPresentBackOffset.x = 5.0f;
    sGuideMiiPresentBackOffset.y = 0.0f;
    sGuideMiiPresentBackOffset.z = -30.0f;
}

void initItemStateAppearOnSpotStatics()
{
    (s32&)sItemStateAppearOnSpotNrvAppear = (s32)data_003B9274;
}

void initKeyMoveMapPartsStatics()
{
    new ((void*)&sKeyMoveMapPartsNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sKeyMoveMapPartsNrvStandBy) al::NerveAction();
    (s32&)sKeyMoveMapPartsNrvStandBy = (s32)data_003BE330;
    new ((void*)&sKeyMoveMapPartsNrvActivate) al::NerveAction();
    (s32&)sKeyMoveMapPartsNrvActivate = (s32)data_003BE344;
    new ((void*)&sKeyMoveMapPartsNrvWait) al::NerveAction();
    (s32&)sKeyMoveMapPartsNrvWait = (s32)data_003BE358;
    new ((void*)&sKeyMoveMapPartsNrvMoveSign) al::NerveAction();
    (s32&)sKeyMoveMapPartsNrvMoveSign = (s32)data_003BE36C;
    new ((void*)&sKeyMoveMapPartsNrvMove) al::NerveAction();
    (s32&)sKeyMoveMapPartsNrvMove = (s32)data_003BE380;
    new ((void*)&sKeyMoveMapPartsNrvStopSign) al::NerveAction();
    (s32&)sKeyMoveMapPartsNrvStopSign = (s32)data_003BE394;
    new ((void*)&sKeyMoveMapPartsNrvStop) al::NerveAction();
    (s32&)sKeyMoveMapPartsNrvStop = (s32)data_003BE3A8;
}

void initKillerGeneratorStatics()
{
    (s32&)sKillerGeneratorNrvFirstGenerate = (s32)data_003BB9BC;
    (s32&)sKillerGeneratorNrvGenerate = (s32)data_003BB9CC;
}

void initKoopaStatePunchStatics()
{
    (s32&)sKoopaStatePunchNrvPunchStart = (s32)data_003C2840;
    (s32&)sKoopaStatePunchNrvPunch = (s32)data_003C2850;
}

void initKoopaStateThrowGororiStatics()
{
    (s32&)sKoopaStateThrowGororiNrvWait = (s32)data_003C28B4;
    (s32&)sKoopaStateThrowGororiNrvThrowStart = (s32)data_003C28C4;
    (s32&)sKoopaStateThrowGororiNrvThrow = (s32)data_003C28D4;
    (s32&)sKoopaStateThrowGororiNrvThrowStartBig = (s32)data_003C28E4;
    (s32&)sKoopaStateThrowGororiNrvThrowBig = (s32)data_003C28F4;
    sGororiThrowOffset[0] = -180.0f;
    sGororiThrowOffset[1] = 540.0f;
    sGororiThrowOffset[2] = 240.0f;
    sGororiThrowTargetOffset.x = 0.0f;
    sGororiThrowTargetOffset.y = 300.0f;
    sGororiThrowTargetOffset.z = 0.0f;
    sGororiBigHoldOffsetStart.z = 0.0f;
    sGororiBigHoldOffsetStart.x = -100.0f;
    sGororiBigHoldOffsetStart.y = 850.0f;
    sGororiBigHoldOffsetEnd.z = 0.0f;
    sGororiBigHoldOffsetEnd.x = -100.0f;
    sGororiBigHoldOffsetEnd.y = 250.0f;
}

void initButtonGroupStatics()
{
    (s32&)sButtonGroupNrvActive = (s32)data_003B8114;
    (s32&)sButtonGroupNrvPause = (s32)data_003B8124;
}

void initPackunInkBulletStatics()
{
    (s32&)sPackunInkBulletNrvDisappear = (s32)data_003C0C5C;
    (s32&)sPackunInkBulletNrvFly = (s32)data_003C0C6C;
    (s32&)sPackunInkBulletNrvFlyToTarget = (s32)data_003C0C7C;
    (s32&)sPackunInkBulletNrvHitScreen = (s32)data_003C0C8C;
}

void initPhotoAlbumSceneStatics()
{
    (s32&)sPhotoAlbumSceneNrvAppear = (s32)data_003B1BE4;
    (s32&)sPhotoAlbumSceneNrvSelect = (s32)data_003B1BF4;
    (s32&)sPhotoAlbumSceneNrvSave = (s32)data_003B1C04;
    (s32&)sPhotoAlbumSceneNrvSaveEnd = (s32)data_003B1C14;
    (s32&)sPhotoAlbumSceneNrvSaveFail = (s32)data_003B1C24;
    (s32&)sPhotoAlbumSceneNrvEnd = (s32)data_003B1C34;
}

void initPlayerBoomerangStatics()
{
    (s32&)sPlayerBoomerangNrvWait = (s32)data_003A8B18;
    (s32&)sPlayerBoomerangNrvSpin = (s32)data_003A8B28;
    (s32&)sPlayerBoomerangNrvBrake = (s32)data_003A8B38;
    (s32&)sPlayerBoomerangNrvStop = (s32)data_003A8B48;
    (s32&)sPlayerBoomerangNrvReturn = (s32)data_003A8B58;
    (s32&)sPlayerBoomerangNrvLoseSight = (s32)data_003A8B68;
    (s32&)sPlayerBoomerangNrvBrakeAbovePlayer = (s32)data_003A8B78;
    (s32&)sPlayerBoomerangNrvStopAbovePlayer = (s32)data_003A8B88;
    (s32&)sPlayerBoomerangNrvReturnAbovePlayer = (s32)data_003A8B98;
    (s32&)sPlayerBoomerangNrvLoseSightAbovePlayer = (s32)data_003A8BA8;
    (s32&)sPlayerBoomerangNrvBurn = (s32)data_003A8BB8;
    (s32&)sPlayerBoomerangNrvBreak = (s32)data_003A8BC8;
}

void initPlayerFireBallAttackInfoStatics()
{
    sPlayerFireBallAttackInfo.mFigure = cPlayerFigure_Fire;
}

void initProductSequenceStatics()
{
    s32 mainPriority = sMainThreadPriority;
    sProductSequenceThreadPriorities[2] = mainPriority + 1;
    sProductSequenceThreadPriorities[3] = mainPriority + 1;
    sProductSequenceThreadPriorities[4] = mainPriority + 2;
    sProductSequenceThreadPriorities[0] = mainPriority;
    sProductSequenceThreadPriorities[1] = mainPriority - 1;
    sProductSequenceThreadPriorities[5] = mainPriority + 2;
    sProductSequenceThreadPriorities[6] = mainPriority + 3;
    (s32&)sProductSequenceNrvTitle = (s32)data_003A8E90;
    (s32&)sProductSequenceNrvOpening = (s32)data_003A8EA0;
    (s32&)sProductSequenceNrvCourseSelect = (s32)data_003A8EB0;
    (s32&)sProductSequenceNrvStage = (s32)data_003A8EC0;
    (s32&)sProductSequenceNrvKinopioHouse = (s32)data_003A8ED0;
    (s32&)sProductSequenceNrvMysteryBox = (s32)data_003A8EE0;
    (s32&)sProductSequenceNrvEnding = (s32)data_003A8EF0;
    (s32&)sProductSequenceNrvSave = (s32)data_003A8F00;
    (s32&)sProductSequenceNrvGameOverRoom = (s32)data_003A8F10;
    (s32&)sProductSequenceNrvLoadPlayer = (s32)data_003A8F20;
    (s32&)sProductSequenceNrvSoftReset = (s32)data_003A8F30;
}

void initPunpunStateBattleVs1Statics()
{
    (s32&)sPunpunStateBattleVs1NrvPressDown = (s32)data_003C1E20;
    (s32&)sPunpunStateBattleVs1NrvHipDropDown = (s32)data_003C1E30;
    (s32&)sPunpunStateBattleVs1NrvFireBallDown = (s32)data_003C1E40;
    (s32&)sPunpunStateBattleVs1NrvTailDown = (s32)data_003C1E50;
    (s32&)sPunpunStateBattleVs1NrvAirDown = (s32)data_003C1E60;
    (s32&)sPunpunStateBattleVs1NrvAirPressDown = (s32)data_003C1E70;
    (s32&)sPunpunStateBattleVs1NrvAirDie = (s32)data_003C1E80;
    (s32&)sPunpunStateBattleVs1NrvAirDiePressDown = (s32)data_003C1E90;
    (s32&)sPunpunStateBattleVs1NrvDiePressDown = (s32)data_003C1EA0;
    (s32&)sPunpunStateBattleVs1NrvDieHipDrop = (s32)data_003C1EB0;
    (s32&)sPunpunStateBattleVs1NrvDie = (s32)data_003C1EC0;
    (s32&)sPunpunStateBattleVs1NrvShellAttack = (s32)data_003C1ED0;
    (s32&)sPunpunStateBattleVs1NrvAttack = (s32)data_003C1EE0;
    (s32&)sPunpunStateBattleVs1NrvMove = (s32)data_003C1EF0;
}

void initPunpunStateBattleVs2Statics()
{
    (s32&)sPunpunStateBattleVs2NrvPressDown = (s32)data_003C1F10;
    (s32&)sPunpunStateBattleVs2NrvHipDropDown = (s32)data_003C1F20;
    (s32&)sPunpunStateBattleVs2NrvFireBallDown = (s32)data_003C1F30;
    (s32&)sPunpunStateBattleVs2NrvTailDown = (s32)data_003C1F40;
    (s32&)sPunpunStateBattleVs2NrvAirDown = (s32)data_003C1F50;
    (s32&)sPunpunStateBattleVs2NrvAirPressDown = (s32)data_003C1F60;
    (s32&)sPunpunStateBattleVs2NrvAirDie = (s32)data_003C1F70;
    (s32&)sPunpunStateBattleVs2NrvAirDiePressDown = (s32)data_003C1F80;
    (s32&)sPunpunStateBattleVs2NrvDiePressDown = (s32)data_003C1F90;
    (s32&)sPunpunStateBattleVs2NrvDieHipDrop = (s32)data_003C1FA0;
    (s32&)sPunpunStateBattleVs2NrvDie = (s32)data_003C1FB0;
    (s32&)sPunpunStateBattleVs2NrvDieDeathArea = (s32)data_003C1FC0;
    (s32&)sPunpunStateBattleVs2NrvShellAttack = (s32)data_003C1FD0;
    (s32&)sPunpunStateBattleVs2NrvAttack = (s32)data_003C1FE0;
    (s32&)sPunpunStateBattleVs2NrvMove = (s32)data_003C1FF0;
}

void initPunpunStateBattleVs4Statics()
{
    (s32&)sPunpunStateBattleVs4NrvPressDown = (s32)data_003C2000;
    (s32&)sPunpunStateBattleVs4NrvHipDropDown = (s32)data_003C2010;
    (s32&)sPunpunStateBattleVs4NrvFireBallDown = (s32)data_003C2020;
    (s32&)sPunpunStateBattleVs4NrvTailDown = (s32)data_003C2030;
    (s32&)sPunpunStateBattleVs4NrvAirDown = (s32)data_003C2040;
    (s32&)sPunpunStateBattleVs4NrvAirPressDown = (s32)data_003C2050;
    (s32&)sPunpunStateBattleVs4NrvAirDie = (s32)data_003C2060;
    (s32&)sPunpunStateBattleVs4NrvAirDiePressDown = (s32)data_003C2070;
    (s32&)sPunpunStateBattleVs4NrvDiePressDown = (s32)data_003C2080;
    (s32&)sPunpunStateBattleVs4NrvDieHipDrop = (s32)data_003C2090;
    (s32&)sPunpunStateBattleVs4NrvDie = (s32)data_003C20A0;
    (s32&)sPunpunStateBattleVs4NrvShellAttack = (s32)data_003C20B0;
    (s32&)sPunpunStateBattleVs4NrvAttack = (s32)data_003C20C0;
    (s32&)sPunpunStateBattleVs4NrvMove = (s32)data_003C20D0;
}

void initPunpunBoomerangStatics()
{
    (s32&)sPunpunBoomerangNrvHold = (s32)data_003C2100;
    (s32&)sPunpunBoomerangNrvSpin = (s32)data_003C2110;
    (s32&)sPunpunBoomerangNrvBrake = (s32)data_003C2120;
    (s32&)sPunpunBoomerangNrvStop = (s32)data_003C2130;
    (s32&)sPunpunBoomerangNrvReturn = (s32)data_003C2140;
    (s32&)sPunpunBoomerangNrvCatch = (s32)data_003C2150;
}

void initPunpunStateMoveStatics()
{
    (s32&)sPunpunStateMoveNrvJumpStart = (s32)data_003D586C;
    (s32&)sPunpunStateMoveNrvJumpStartRecoverShell = (s32)data_003D587C;
    (s32&)sPunpunStateMoveNrvJump = (s32)data_003D585C;
    (s32&)sPunpunStateMoveNrvFall = (s32)data_003D584C;
    (s32&)sPunpunStateMoveNrvLand = (s32)data_003D583C;
}

void initStartEventDoorStatics()
{
    (s32&)sStartEventDoorNrvStandBy = (s32)data_003B9254;
    (s32&)sStartEventDoorNrvStart = (s32)data_003B9264;
}

void initChainStatics()
{
    (s32&)sChainNrvWait = (s32)data_003C126C;
    (s32&)sChainNrvBreak = (s32)data_003C127C;
}

void initTentenGeneratorStatics()
{
    (s32&)sTentenGeneratorNrvStandBy = (s32)data_003BC5B8;
    (s32&)sTentenGeneratorNrvWalk = (s32)data_003BC5C8;
}

void initWalkerStateFallStatics()
{
    (s32&)sWalkerStateFallNrvFall = (s32)data_003C0E24;
    (s32&)sWalkerStateFallNrvLand = (s32)data_003C0E34;
}

void initSphereMoveTriangleFilterStatics()
{
    (s32&)sSphereMoveTriangleFilter = (s32)data_003A8FA0;
    sSphereMoveTriangleFilter.mFirstHitPrismIndex = 0;
    sSphereMoveTriangleFilter.mHitPrismNum = 0;
    sSphereMoveTriangleFilter.mHitPrisms = &sSphereMoveTriangleFilter.mHitPrismBuffer[0];
    sSphereMoveTriangleFilter.mMaxHitPrismNum = 0x100;
    sSphereMoveTriangleFilter.mFilter = NULL;
}

// The size 192 x 320 and twice a half; nothing uses them.
void func_00387E18()
{
    data_003F035C = 192.0f;
    data_003F0360 = 320.0f;
    data_003F0364 = 0.5f;
    data_003F0368 = 0.5f;
}

void initSoundArchiveAccessorStatics()
{
    data_003E2AE8 = (s32)data_003D6378;
    __aeabi_atexit();
}

// How far sounds are heard, squared, and how much of their priority they lose with the distance.
void initSoundEmitter3DStatics()
{
    f32 maxDistance = data_003A2A8C;
    sMaxEmitDistanceSq = maxDistance * maxDistance;
    sEmitPriorityRate = (f32)data_003A2A88 / (maxDistance * maxDistance);
}

void initSwingMovementStatics()
{
    (s32&)sSwingMovementNrvMove = (s32)data_003C01A8;
    (s32&)sSwingMovementNrvStop = (s32)data_003C01B8;
}

// Nothing uses the number that it sets.
void func_00387ED4()
{
    data_003F03E4 = 6;
}

void initAnimBlenderTypeInfo()
{
    sAnimBlenderTypeInfo.mParent = &sAnimObjectTypeInfo;
}

void initParticleSetTypeInfo()
{
    sParticleSetTypeInfo.mParent = &sSceneNodeTypeInfo;
}

// Nothing uses the word that it clears.
void func_00387F18()
{
    data_003F3608 = 0;
}

void initSceneObjectTypeInfo()
{
    sSceneObjectTypeInfo.mParent = NULL;
}

void initVertexLightTypeInfo()
{
    sVertexLightTypeInfo.mParent = &sLightTypeInfo;
}

void initNdmLockStatics()
{
    s32 isFailed;
    sNdmLock.mLock = 0;
    do {
        s32 oldValue = ldrex((s32)&sNdmLock);
        isFailed = strex(1, (s32)&sNdmLock);
    } while (isFailed != 0);
    sNdmLock.mOwner = 0;
    sNdmLockCount = 0;
    __aeabi_atexit();
}

void initStreamStatics()
{
    (s32&)sNullStreamSrc = (s32)data_003D9BEC;
}
