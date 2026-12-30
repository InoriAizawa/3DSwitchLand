#include "System/StaticInitializersPoo.hpp"

#include "Enemy/Bug.hpp"
#include "Enemy/GessoParts.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/Karon.hpp"
#include "Enemy/KaronThrow.hpp"
#include "Enemy/Poo.hpp"
#include "Item/Collider.hpp"
#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ClockMapPartsNrvWait.hpp"
#include "Library/Nerve/LuigiNrvWaitSwitch.hpp"
#include "Library/Nerve/PlantNrvReaction.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHandStandJump.hpp"
#include "Library/Nn/BufferState.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxTextureCube.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nn/Texture.hpp"
#include "Library/Nn/VertexAttributeArray.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "MapObj/Bird.hpp"
#include "MapObj/Dokan.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/Plant.hpp"
#include "MapObj/Pole.hpp"
#include "MapObj/PoleFall.hpp"
#include "MapObj/Rope.hpp"
#include "MapObj/RopeTryJump.hpp"
#include "MapObj/RopeWait.hpp"
#include "MapObj/TreeAParts.hpp"
#include "Npc/Kinopio.hpp"
#include "Npc/Luigi.hpp"
#include "Npc/PeachNerves.hpp"
#include "Npc/PeachParts.hpp"
#include "Player/PlayerBindEndParam.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

extern u8 data_003B946C[];
extern u8 data_003B947C[];
extern u8 data_003B948C[];
extern u8 data_003B949C[];
extern u8 data_003B94AC[];
extern u8 data_003B94BC[];
extern u8 data_003BAA14[];
extern u8 data_003BAA24[];
extern u8 data_003BAA34[];
extern u8 data_003BAA44[];
extern u8 data_003BAA54[];
extern u8 data_003BAA64[];
extern u8 data_003BAA74[];
extern u8 data_003BAA84[];
extern u8 data_003BAA94[];
extern u8 data_003BAAA4[];
extern u8 data_003BAFDC[];
extern u8 data_003BAFEC[];
extern u8 data_003BAFFC[];
extern u8 data_003BB00C[];
extern u8 data_003BB01C[];
extern u8 data_003BB02C[];
extern u8 data_003BB03C[];
extern u8 data_003BB04C[];
extern u8 data_003BB05C[];
extern u8 data_003BB06C[];
extern u8 data_003BB498[];
extern u8 data_003BB4A8[];
extern u8 data_003BB4B8[];
extern u8 data_003BB4C8[];
extern u8 data_003BB4D8[];
extern u8 data_003BB4E8[];
extern u8 data_003BB4F8[];
extern u8 data_003BB508[];
extern u8 data_003BB518[];
extern u8 data_003BB528[];
extern u8 data_003BB538[];
extern u8 data_003BB7DC[];
extern u8 data_003BB7EC[];
extern u8 data_003BB7FC[];
extern u8 data_003BB80C[];
extern u8 data_003BB81C[];
extern u8 data_003BB82C[];
extern u8 data_003BB83C[];
extern u8 data_003BB84C[];
extern u8 data_003BB85C[];
extern u8 data_003BB86C[];
extern u8 data_003BB87C[];
extern u8 data_003BB88C[];
extern u8 data_003BC1B0[];
extern u8 data_003BC1C0[];
extern u8 data_003BC1D0[];
extern u8 data_003BC1E0[];
extern u8 data_003BC1F0[];
extern u8 data_003BC200[];
extern u8 data_003BC210[];
extern u8 data_003BC220[];
extern u8 data_003BC230[];
extern u8 data_003BCF64[];
extern u8 data_003BCF74[];
extern u8 data_003BCF84[];
extern u8 data_003BCF94[];
extern u8 data_003BD488[];
extern u8 data_003BD498[];
extern u8 data_003BD4A8[];
extern u8 data_003BD4B8[];
extern u8 data_003BD90C[];
extern u8 data_003BD91C[];
extern u8 data_003BD92C[];
extern u8 data_003BD93C[];
extern u8 data_003BD94C[];
extern u8 data_003BD95C[];
extern u8 data_003BD96C[];
extern u8 data_003BDE64[];
extern u8 data_003BDE74[];
extern u8 data_003BDE84[];
extern u8 data_003BEE04[];
extern u8 data_003BEE14[];
extern u8 data_003BEE24[];
extern u8 data_003BEE34[];
extern u8 data_003BEE44[];
extern u8 data_003BEE94[];
extern u8 data_003BEEA4[];
extern u8 data_003BEEB4[];
extern u8 data_003BEEC4[];
extern u8 data_003BEED4[];
extern u8 data_003BEEE4[];
extern u8 data_003BEEF4[];
extern u8 data_003BEF04[];
extern u8 data_003BF20C[];
extern u8 data_003BF21C[];
extern u8 data_003BF22C[];
extern u8 data_003BF23C[];
extern u8 data_003BF24C[];
extern u8 data_003BF25C[];
extern u8 data_003BF8B0[];
extern u8 data_003BF8C0[];
extern u8 data_003BF8D0[];
extern u8 data_003BF8E0[];
extern u8 data_003BF8F0[];
extern u8 data_003BFFC0[];
extern u8 data_003BFFD0[];
extern u8 data_003BFFE0[];
extern u8 data_003BFFF0[];
extern u8 data_003C0010[];
extern u8 data_003C0020[];
extern u8 data_003C0030[];
extern u8 data_003F0000[];
extern f32 data_003F1330;
extern f32 data_003F1334;
extern nw::ut::internal::RuntimeTypeInfo sParticleMaterialActivatorTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sPerspectiveProjectionUpdaterTypeInfo;
extern PlantNrvReaction sPlantNrvReaction;
extern f32 data_0042ADA8;
extern f32 data_0042ADAC;
extern f32 data_0042ADB0;
extern f32 data_0042ADB4;
extern f32 data_0042ADB8;
extern f32 data_0042ADBC;
extern f32 data_0042ADC0;
extern f32 data_0042ADC4;
extern f32 data_0042ADC8;
extern f32 data_0042ADCC;
extern f32 data_0042ADD0;
extern f32 data_0042ADD4;
extern f32 data_0042F9C0;
extern f32 data_0042F9C4;
extern f32 data_0042F9C8;
extern f32 data_0042F9D8;
extern f32 data_0042F9DC;
extern f32 data_0042F9E0;
extern f32 data_0042FCEC;
extern f32 data_0042FCF0;
extern f32 data_0042FCF4;
extern const char* data_0042FDD8;
extern s32 data_0042FDDC;
extern u8 data_0042FDE0;
extern s32 data_0042FDE4;
extern u8 data_0042FDE8;
extern u8 data_0042FDE9;
extern u8 data_0042FDEA;
extern f32 data_0042FDEC;
extern const char* data_0042FDF4;
extern s32 data_0042FDF8;
extern u8 data_0042FDFC;
extern s32 data_0042FE00;
extern u8 data_0042FE04;
extern u8 data_0042FE05;
extern u8 data_0042FE06;
extern f32 data_0042FE08;
extern const char* data_0042FE10;
extern s32 data_0042FE14;
extern u8 data_0042FE18;
extern s32 data_0042FE1C;
extern u8 data_0042FE20;
extern u8 data_0042FE21;
extern u8 data_0042FE22;
extern f32 data_0042FE24;
extern const char* data_0042FE2C;
extern s32 data_0042FE30;
extern u8 data_0042FE34;
extern s32 data_0042FE38;
extern u8 data_0042FE3C;
extern u8 data_0042FE3D;
extern u8 data_0042FE3E;
extern f32 data_0042FE40;
extern const char* data_0042FE48;
extern s32 data_0042FE4C;
extern u8 data_0042FE50;
extern s32 data_0042FE54;
extern u8 data_0042FE58;
extern u8 data_0042FE59;
extern u8 data_0042FE5A;
extern f32 data_0042FE5C;
extern const char* data_0042FE64;
extern s32 data_0042FE68;
extern u8 data_0042FE6C;
extern s32 data_0042FE70;
extern u8 data_0042FE74;
extern u8 data_0042FE75;
extern u8 data_0042FE76;
extern f32 data_0042FE78;
extern s32 data_0042FE80;
extern s32 data_0042FE84;
extern u8 data_0042FE88;
extern s32 data_0042FE8C;
extern u8 data_0042FE90;
extern u8 data_0042FE91;
extern u8 data_0042FE92;
extern f32 data_0042FE94;
extern s32 data_0042FE9C;
extern s32 data_0042FEA0;
extern u8 data_0042FEA4;
extern s32 data_0042FEA8;
extern u8 data_0042FEAC;
extern u8 data_0042FEAD;
extern u8 data_0042FEAE;
extern f32 data_0042FEB0;

// Unit vectors and points that nothing uses.
void func_0038D7D4()
{
    data_0042ADA8 = 0.0f;
    data_0042ADAC = 0.0f;
    data_0042ADB0 = 1.0f;
    data_0042ADB4 = 0.0f;
    data_0042ADB8 = 0.0f;
    data_0042ADBC = 0.0f;
    data_0042ADC0 = 1.0f;
    data_0042ADC4 = 0.0f;
    data_0042ADC8 = 0.0f;
    data_0042ADCC = 0.0f;
    data_0042ADD0 = 0.0f;
    data_0042ADD4 = -1.0f;
    data_003F1330 = 0.0f;
    data_003F1334 = 0.0f;
}

void initParticleMaterialActivatorTypeInfo()
{
    sParticleMaterialActivatorTypeInfo.mParent = &sIMaterialActivatorTypeInfo;
}

void initTransformAnimInterpolatorTypeInfo()
{
    sTransformAnimInterpolatorTypeInfo.mParent = &sAnimInterpolatorTypeInfo;
}

void initPerspectiveProjectionUpdaterTypeInfo()
{
    sPerspectiveProjectionUpdaterTypeInfo.mParent = &sCameraProjectionUpdaterTypeInfo;
}

void initDriverCommandLockStatics()
{
    s32 isFailed;
    sDriverCommandLock.mLock = 0;
    do {
        s32 oldValue = ldrex((s32)&sDriverCommandLock);
        isFailed = strex(1, (s32)&sDriverCommandLock);
    } while (isFailed != 0);
    sDriverCommandLock.mOwner = 0;
    data_00420008 = NULL;
    __aeabi_atexit();
}

void initBugStatics()
{
    (s32&)sBugNrvWait = (s32)data_003BAA14;
    (s32&)sBugNrvTurn = (s32)data_003BAA24;
    (s32&)sBugNrvFind = (s32)data_003BAA34;
    (s32&)sBugNrvMoveFar = (s32)data_003BAA44;
    (s32&)sBugNrvMoveNear = (s32)data_003BAA54;
    (s32&)sBugNrvMoveEnd = (s32)data_003BAA64;
    (s32&)sBugNrvAttackHit = (s32)data_003BAA74;
    (s32&)sBugNrvPressDown = (s32)data_003BAA84;
    (s32&)sBugNrvHipDropDown = (s32)data_003BAA94;
    (s32&)sBugNrvBlowDown = (s32)data_003BAAA4;
}

void initPooStatics()
{
    (s32&)sPooNrvWaitFirst = (s32)data_003BC1B0;
    (s32&)sPooNrvAppearFirst = (s32)data_003BC1C0;
    (s32&)sPooNrvHide = (s32)data_003BC1D0;
    (s32&)sPooNrvAppear = (s32)data_003BC1E0;
    (s32&)sPooNrvThrow = (s32)data_003BC1F0;
    (s32&)sPooNrvThrowWait = (s32)data_003BC200;
    (s32&)sPooNrvDisappear = (s32)data_003BC210;
    (s32&)sPooNrvPressDown = (s32)data_003BC220;
    (s32&)sPooNrvBlowDown = (s32)data_003BC230;
    sPooThrowOffset.x = -60.0f;
    sPooThrowOffset.y = 120.0f;
    sPooThrowOffset.z = 60.0f;
    sPooSpannerThrowVelocity.x = 0.0f;
    sPooSpannerThrowVelocity.y = 0.0f;
    sPooSpannerThrowVelocity.z = 15.0f;
    data_0042F9C0 = 0.0f;
    data_0042F9C4 = 30.0f;
    data_0042F9C8 = 15.0f;
    sPooCoinThrowVelocity.x = 0.0f;
    sPooCoinThrowVelocity.y = 40.0f;
    sPooCoinThrowVelocity.z = 20.0f;
    data_0042F9D8 = 0.0f;
    data_0042F9DC = 0.0f;
    data_0042F9E0 = 15.0f;
    sPooBombHeiThrowVelocity.x = 0.0f;
    sPooBombHeiThrowVelocity.y = 30.0f;
    sPooBombHeiThrowVelocity.z = 20.0f;
}

void initBirdStatics()
{
    (s32&)sBirdNrvGroundWait = (s32)data_003BCF64;
    (s32&)sBirdNrvGroundWaitAction = (s32)data_003BCF74;
    (s32&)sBirdNrvFlyStart = (s32)data_003BCF84;
    (s32&)sBirdNrvFlyWait = (s32)data_003BCF94;
}

void initCoinStatics()
{
    (s32&)sCoinNrvAppear = (s32)data_003BD488;
    (s32&)sCoinNrvWait = (s32)data_003BD498;
    (s32&)sCoinNrvGot = (s32)data_003BD4A8;
    (s32&)sCoinNrvTimeUp = (s32)data_003BD4B8;
}

void initIndyStatics()
{
    (s32&)sIndyNrvWalk = (s32)data_003BB498;
    (s32&)sIndyNrvWait = (s32)data_003BB4A8;
    (s32&)sIndyNrvTurn = (s32)data_003BB4B8;
    (s32&)sIndyNrvAttackSuccess = (s32)data_003BB4C8;
    (s32&)sIndyNrvPanicStart = (s32)data_003BB4D8;
    (s32&)sIndyNrvPanicStartReaction = (s32)data_003BB4E8;
    (s32&)sIndyNrvPanic = (s32)data_003BB4F8;
    (s32&)sIndyNrvPanicTurn = (s32)data_003BB508;
    (s32&)sIndyNrvPanicEnd = (s32)data_003BB518;
    (s32&)sIndyNrvPressDown = (s32)data_003BB528;
    (s32&)sIndyNrvBlowDown = (s32)data_003BB538;
}

void initPoleStatics()
{
    (s32&)sPoleNrvWait = (s32)data_003BEE94;
    (s32&)sPoleNrvBindStart = (s32)data_003BEEA4;
    (s32&)sPoleNrvBindWait = (s32)data_003BEEB4;
    (s32&)sPoleNrvClimb = (s32)data_003BEEC4;
    (s32&)sPoleNrvFall = (s32)data_003BEED4;
    (s32&)sPoleNrvTurnLeft = (s32)data_003BEEE4;
    (s32&)sPoleNrvTurnRight = (s32)data_003BEEF4;
    (s32&)sPoleNrvJump = (s32)data_003BEF04;
    sPoleBindEndParam.mAnimName = "JumpPole";
    sPoleBindEndParam.mFallAnimName = NULL;
    sPoleBindEndParam.mSwimAnimName = NULL;
    sPoleBindEndParam.mIsUseInput = true;
    sPoleBindEndParam.mIgnoreInputFrame = 0xA;
    sPoleBindEndParam.mIsValidSideMove = true;
    sPoleBindEndParam.mIsValidTurn = true;
    sPoleBindEndParam.mIsValidBackMove = true;
    sPoleBindEndParam.mGravityAccel = -1.0f;
}

void initRopeStatics()
{
    (s32&)sRopeNrvStandBy = (s32)data_003BF20C;
    (s32&)sRopeNrvStart = (s32)data_003BF21C;
    (s32&)sRopeNrvWalk = (s32)data_003BF22C;
    (s32&)sRopeNrvWait = (s32)data_003BF23C;
    (s32&)sRopeNrvJump = (s32)data_003BF24C;
    (s32&)sRopeNrvFall = (s32)data_003BF25C;
    sRopeBindEndParams[0].mAnimName = "Jump";
    data_0042FDD8 = "Fall";
    data_0042FDDC = 0;
    data_0042FDE0 = 1;
    data_0042FDE4 = 0;
    data_0042FDE8 = 1;
    data_0042FDE9 = 1;
    data_0042FDEA = 1;
    data_0042FDEC = -1.0f;
    data_0042FDF0 = "Jump";
    data_0042FDF4 = "Fall";
    data_0042FDF8 = 0;
    data_0042FDFC = 1;
    data_0042FE00 = 0;
    data_0042FE04 = 0;
    data_0042FE05 = 1;
    data_0042FE06 = 1;
    data_0042FE08 = -1.0f;
    data_0042FE0C = "RopeJump";
    data_0042FE10 = "Fall";
    data_0042FE14 = 0;
    data_0042FE18 = 1;
    data_0042FE1C = 0;
    data_0042FE20 = 1;
    data_0042FE21 = 1;
    data_0042FE22 = 1;
    data_0042FE24 = -1.0f;
    data_0042FE28 = "RopeJump";
    data_0042FE2C = "Fall";
    data_0042FE30 = 0;
    data_0042FE34 = 1;
    data_0042FE38 = 0;
    data_0042FE3C = 0;
    data_0042FE3D = 1;
    data_0042FE3E = 1;
    data_0042FE40 = -1.0f;
    data_0042FE44 = "RopeJumpHigh";
    data_0042FE48 = "Fall";
    data_0042FE4C = 0;
    data_0042FE50 = 1;
    data_0042FE54 = 0;
    data_0042FE58 = 1;
    data_0042FE59 = 1;
    data_0042FE5A = 1;
    data_0042FE5C = -1.0f;
    data_0042FE60 = "RopeJumpHigh";
    data_0042FE64 = "Fall";
    data_0042FE68 = 0;
    data_0042FE6C = 1;
    data_0042FE70 = 0;
    data_0042FE74 = 0;
    data_0042FE75 = 1;
    data_0042FE76 = 1;
    data_0042FE78 = -1.0f;
    data_0042FE7C = 0;
    data_0042FE80 = 0;
    data_0042FE84 = 0;
    data_0042FE88 = 1;
    data_0042FE8C = 0;
    data_0042FE90 = 1;
    data_0042FE91 = 1;
    data_0042FE92 = 1;
    data_0042FE94 = -1.0f;
    data_0042FE98 = 0;
    data_0042FE9C = 0;
    data_0042FEA0 = 0;
    data_0042FEA4 = 1;
    data_0042FEA8 = 0;
    data_0042FEAC = 0;
    data_0042FEAD = 1;
    data_0042FEAE = 1;
    data_0042FEB0 = -1.0f;
}

void initDokanStatics()
{
    (s32&)sDokanNrvWait = (s32)data_003BD90C;
    (s32&)sDokanNrvReady = (s32)data_003BD91C;
    (s32&)sDokanNrvIn = (s32)data_003BD92C;
    (s32&)sDokanNrvMoveToExit = (s32)data_003BD93C;
    (s32&)sDokanNrvOut = (s32)data_003BD94C;
    (s32&)sDokanNrvAppear = (s32)data_003BD95C;
    (s32&)sDokanNrvDisappear = (s32)data_003BD96C;
    sDokanBindEndParam.mAnimName = NULL;
    sDokanBindEndParam.mFallAnimName = NULL;
    sDokanBindEndParam.mSwimAnimName = NULL;
    sDokanBindEndParam.mIsUseInput = false;
    sDokanBindEndParam.mIgnoreInputFrame = 0xF;
    sDokanBindEndParam.mIsValidSideMove = true;
    sDokanBindEndParam.mIsValidTurn = true;
    sDokanBindEndParam.mIsValidBackMove = true;
    sDokanBindEndParam.mGravityAccel = -1.0f;
}

void initGessoStatics()
{
    (s32&)sGessoNrvWait = (s32)data_003BAFDC;
    (s32&)sGessoNrvChase = (s32)data_003BAFEC;
    (s32&)sGessoNrvAttackSign = (s32)data_003BAFFC;
    (s32&)sGessoNrvAttack = (s32)data_003BB00C;
    (s32&)sGessoNrvAttackHitCeiling = (s32)data_003BB01C;
    (s32&)sGessoNrvAttackEnd = (s32)data_003BB02C;
    (s32&)sGessoNrvRecover = (s32)data_003BB03C;
    (s32&)sGessoNrvReaction = (s32)data_003BB04C;
    (s32&)sGessoNrvPressDown = (s32)data_003BB05C;
    (s32&)sGessoNrvBlowDown = (s32)data_003BB06C;
    new ((void*)&sGessoBlowDownParam) EnemyStateBlowDownParam();
}

void initGrassStatics()
{
    (s32&)sGrassNrvWait = (s32)data_003BDE64;
    (s32&)sGrassNrvReaction = (s32)data_003BDE74;
    (s32&)sGrassNrvFireReaction = (s32)data_003BDE84;
    data_0042FCEC = 0.0f;
    data_0042FCF0 = 150.0f;
    data_0042FCF4 = 0.0f;
}

void initKaronStatics()
{
    (s32&)sKaronNrvWander = (s32)data_003BB7DC;
    (s32&)sKaronNrvWait = (s32)data_003BB7EC;
    (s32&)sKaronNrvTurn = (s32)data_003BB7FC;
    (s32&)sKaronNrvSearch = (s32)data_003BB80C;
    (s32&)sKaronNrvChase = (s32)data_003BB81C;
    (s32&)sKaronNrvAttackHit = (s32)data_003BB82C;
    (s32&)sKaronNrvReaction = (s32)data_003BB83C;
    (s32&)sKaronNrvBreak = (s32)data_003BB84C;
    (s32&)sKaronNrvLava = (s32)data_003BB85C;
    (s32&)sKaronNrvRecovery = (s32)data_003BB86C;
    (s32&)sKaronNrvDown = (s32)data_003BB87C;
    (s32&)sKaronNrvJumpOut = (s32)data_003BB88C;
    sKaronCoinOffset.x = 0.0f;
    sKaronCoinOffset.y = 150.0f;
    sKaronCoinOffset.z = 0.0f;
    new ((void*)&sKaronWalkerParam) WalkerStateParam();
    new ((void*)&sKaronWanderParam) WalkerStateWanderParam();
    new ((void*)&sKaronChaseParam) WalkerStateChaseParam();
    sKaronWanderParam.mWalkAccel = 1.0f;
    sKaronWalkerParam.mGravity = 2.4f;
    sKaronWalkerParam.mAirFriction = 0.96f;
    sKaronWalkerParam.mGroundFriction = 0.8f;
    sKaronWalkerParam.mSightDistance = 500.0f;
    sKaronWalkerParam.mSightDegreeH = 70.0f;
    sKaronWalkerParam.mSightDegreeV = 80.0f;
    sKaronWalkerParam.mFallCheckDistance = 125.0f;
    sKaronWanderParam.mWaitTime = 0x3C;
    sKaronWanderParam.mWalkTime = 0x3C;
    sKaronWanderParam.mTurnSpeedDegree = 6.0f;
    sKaronChaseParam.mChaseAccel = 1.5f;
    sKaronChaseParam.mEndTime = 5;
    sKaronChaseParam.mTurnSpeedDegree = 6.0f;
    sKaronChaseParam.mChaseTimeOutOfSight = 0x78;
    sKaronChaseParam.mChaseTimeMax = 0x3E8;
    sKaronChaseParam.mIsEndByStatue = true;
    __aeabi_atexit();
}

void initLuigiStatics()
{
    (s32&)sLuigiNrvWait = (s32)data_003BFFC0;
    (s32&)sLuigiNrvWaitSwitch = (s32)data_003BFFD0;
    (s32&)sLuigiNrvJoy = (s32)data_003BFFE0;
    (s32&)sLuigiNrvHelp = (s32)data_003BFFF0;
    (s32&)sLuigiNrvTurn = (s32)data_003C0000;
    (s32&)sLuigiNrvTrampled = (s32)data_003C0010;
    (s32&)sLuigiNrvReaction = (s32)data_003C0020;
    (s32&)sLuigiNrvSpin = (s32)data_003C0030;
}

void initPeachStatics()
{
    (s32&)sPeachNrvCaptivityWait = (s32)data_003B946C;
    (s32&)sPeachNrvCaptivityWaitL = (s32)data_003B947C;
    (s32&)sPeachNrvCaptivityWaitR = (s32)data_003B948C;
    (s32&)sPeachNrvCaptivityReaction = (s32)data_003B949C;
    (s32&)sPeachNrvCaptivityJump = (s32)data_003B94AC;
    (s32&)sPeachNrvCaptivityWalk = (s32)data_003B94BC;
}

void initPlantStatics()
{
    (s32&)sPlantNrvWait = (s32)data_003BEE04;
    (s32&)sPlantNrvTrampled = (s32)data_003BEE14;
    (s32&)sPlantNrvReaction = (s32)data_003BEE24;
    (s32&)sPlantNrvBlowDown = (s32)data_003BEE34;
    (s32&)sPlantNrvBreak = (s32)data_003BEE44;
}

void initTreeAStatics()
{
    (s32&)sTreeANrvWait = (s32)data_003BF8B0;
    (s32&)sTreeANrvRollingAttack = (s32)data_003BF8C0;
    (s32&)sTreeANrvJump = (s32)data_003BF8D0;
    (s32&)sTreeANrvShake = (s32)data_003BF8E0;
    (s32&)sTreeANrvRollingAttackCoin = (s32)data_003BF8F0;
}

// Splits the bound command list so that the draw commands so far are flushed, whatever the list is set to.
void nngx::flushDrawCmdlist()
{
    nngx::CommandList* commandList = sBoundCommandList;
    if (commandList) {
        bool flushesOnDraw = commandList->mFlushesOnDraw;
        commandList->mFlushesOnDraw = true;
        nngxSplitDrawCmdlist();
        if (!flushesOnDraw) sBoundCommandList->mFlushesOnDraw = false;
    }
}

void nngx::addBlockImageCopyRequest(u32 dstAddress, u32 srcAddress, s32 size, s32 srcInterval, s32 srcWidth, s32 dstInterval, s32 dstWidth)
{
    nngx::CommandList* commandList = sBoundCommandList;
    nngx::CommandRequest* request = &commandList->mRequests[commandList->mRequestNum];
    request->mType = cCommandRequestType_TextureCopy;
    request->mArgs[1] = dstAddress;
    request->mArgs[2] = size;
    request->mArgs[0] = srcAddress;
    field<u16>(request, 0x10) = srcInterval;
    field<u16>(request, 0x12) = srcWidth;
    field<u16>(request, 0x14) = dstInterval;
    field<u16>(request, 0x16) = dstWidth;
    nn::gxlow::disableInterrupts();
    commandList->mRequestNum++;
    if (sRunningCommandList == commandList && sIsCommandListRunning && !sIsCommandListBusy) {
        sIsCommandListBusy = true;
        nngx::runNextRequest();
    }
    nn::gxlow::enableInterrupts();
}

// Writes the registers of everything that changed since the last draw.
void nngx::updateDirtyStates()
{
    nngx::ContextState* state = sContextState;
    if ((state->mInvalidStateMask & 0x2000) != 0) nngx::updateOtherStates();
    if ((state->mDirtyFlags & sDirtyFlags->mLightingFlags) != 0) nngx::updateTextureUnits(&state->mDirtyFlags);
    if ((state->mDirtyFlags & sDirtyFlags->mFrameBufferFlags) != 0) nngx::updateFrameBuffer();
    if ((state->mDirtyFlags & sDirtyFlags->mVertexFlags) != 0) nngx::updateVertexSources();
    s32 registerFlags = sDirtyFlags->mRegisterFlags;
    if ((state->mDirtyFlags & registerFlags) != 0) nngx::updateDrawState(state, registerFlags);
    state->mDirtyFlags = 0;
}

// Draws without a vertex buffer: every vertex goes attribute by attribute into the registers for immediate vertices, as numbers of 24 bits.
u32* nngx::drawVertices(s32 num, s32 indexSize, s32 first, bool isUseIndex)
{
    s32 registerValues[3];
    s32 sourceBuffer[4];
    s32 values[4];
    s32 packedValues[3];
    s32 ba0[2];
    s32 types[12];
    s32 componentNums[13];
    s32 k;
    s32 source;
    f32 lastValue;
    s32 isNext;
    nngx::ContextState* state = sContextState;
    field<s32>(ba0, 0x4) = (s32)state;
    u32* command = sCommandPointer;
    if (command < sCommandBufferEnd) {
        *command = 0xF;
        command[1] = 0xF0232;
        command = &command[2];
        sCommandPointer = command;
    }
    if (command < sCommandBufferEnd) {
        *command = 1;
        command[1] = 0x10253;
        sCommandPointer = &command[2];
    }
    u32* beginCommand = sCommandPointer;
    if (beginCommand < sCommandBufferEnd) {
        *beginCommand = 0;
        beginCommand[1] = 0x10245;
        sCommandPointer = &beginCommand[2];
    }
    for (s32 i = 0; state->mUsedAttributeNum > (u32)i; i++) {
        s32 attribute = state->mUsedAttributes[i];
        nngx::VertexAttributeArray* array = &state->mAttributeArrays[attribute];
        if (!array->mIsEnabled) {
            componentNums[i] = 4;
            types[i] = 0x1406;
        } else {
            componentNums[i] = array->mComponentNum;
            types[i] = array->mType;
        }
    }
    s32 j = 0;
    if (1 != 0) {
        componentNums[12] = num - 1;
        do {
            s32 index = 0;
            if (!isUseIndex) {
                index = j + first;
            } else if (indexSize == 1) {
                if (field<s32>(field<s32>(ba0, 0x4), 0x508) == 0) {
                    index = field<u8>(state->mElementArraySource, first + j);
                } else {
                    nngx::copyMemory((void*)(state->mElementArrayAddress + (first + j)), ba0, 1);
                    index = field<u8>(ba0, 0x0);
                }
            } else if (indexSize == 2) {
                if (field<s32>(field<s32>(ba0, 0x4), 0x508) == 0) {
                    index = field<u16>(state->mElementArraySource, first + j * 2);
                } else {
                    nngx::copyMemory((void*)(state->mElementArrayAddress + (first + (j << 1))), ba0, 2);
                    index = field<u16>(ba0, 0x0);
                }
            }
            for (k = 0; state->mUsedAttributeNum > (u32)k; k++) {
                s32 drawnAttribute = state->mUsedAttributes[k];
                s32 attributeState = (s32)((u8*)state + drawnAttribute * 4 + 0x5D0);
                nngx::VertexAttributeArray* drawnArray = &state->mAttributeArrays[drawnAttribute];
                if (drawnArray->mBuffer == 0 || !drawnArray->mIsEnabled) {
                    source = field<s32>(attributeState, 0x6C) * index + field<s32>(attributeState, 0x3C);
                } else {
                    nngx::copyMemory((void*)(field<s32>(attributeState, 0x6C) * index + field<s32>(attributeState, 0x4)), sourceBuffer, 16);
                    source = (s32)sourceBuffer;
                }
                s32 type = types[k];
                if (type == 0x1400) {
                    field<f32>(values, 0x0) = (f32)field<s8>(source, 0x0);
                    field<f32>(values, 0x4) = (f32)field<s8>(source, 0x1);
                    field<f32>(values, 0x8) = (f32)field<s8>(source, 0x2);
                    lastValue = (f32)field<s8>(source, 0x3);
                } else if (type - 0x1400 == 1) {
                    field<f32>(values, 0x0) = (f32)(u32)field<u8>(source, 0x0);
                    field<f32>(values, 0x4) = (f32)(u32)field<u8>(source, 0x1);
                    field<f32>(values, 0x8) = (f32)(u32)field<u8>(source, 0x2);
                    lastValue = (f32)(u32)field<u8>(source, 0x3);
                } else if (type - 0x1401 == 1) {
                    field<f32>(values, 0x0) = (f32)field<s16>(source, 0x0);
                    field<f32>(values, 0x4) = (f32)field<s16>(source, 0x2);
                    field<f32>(values, 0x8) = (f32)field<s16>(source, 0x4);
                    lastValue = (f32)field<s16>(source, 0x6);
                } else {
                    if (type - 0x1401 != 5) goto LCE;
                    field<f32>(values, 0x0) = field<f32>(source, 0x0);
                    field<f32>(values, 0x4) = field<f32>(source, 0x4);
                    field<f32>(values, 0x8) = field<f32>(source, 0x8);
                    lastValue = field<f32>(source, 0xC);
                }
                field<f32>(values, 0xC) = lastValue;
            LCE:;
                s32 componentNum = componentNums[k];
                if (componentNum == 1) {
                    field<s32>(packedValues, 0x4) = 0;
                } else if (componentNum != 2) {
                    if (componentNum != 3) goto LDB;
                    goto LD9;
                }
                field<s32>(packedValues, 0x8) = 0;
            LD9:;
                field<s32>(ba0, 0x0) = (s32)data_003F0000;
            LDB:;
                if (componentNum > 0) {
                    s32 valuePtr = (s32)values;
                    s32 packedPtr = (s32)packedValues;
                    do {
                        s32 valueBits = field<s32>(valuePtr, 0x0);
                        valuePtr += 4;
                        s32 exponent = valueBits & 0x7FFFFFFF;
                        if (exponent != 0) exponent = (s32)((u32)(valueBits << 1) >> 0x18) - 64;
                        componentNum--;
                        field<s32>(packedPtr, 0x0) = exponent < 0 ? (s32)((u32)valueBits >> 0x1F << 0x17) : (s32)((u32)(valueBits << 9) >> 16 | exponent << 16 | (u32)valueBits >> 0x1F << 0x17);
                        packedPtr += 4;
                    } while (componentNum != 0);
                }
                field<s32>(registerValues, 0x0) = (u32)field<s32>(packedValues, 0x8) >> 16 | field<s32>(ba0, 0x0) << 8;
                field<s32>(registerValues, 0x4) = (u32)(field<s32>(packedValues, 0x4) << 8) >> 16 | field<s32>(packedValues, 0x8) << 16;
                field<s32>(registerValues, 0x8) = field<s32>(packedValues, 0x0) | field<s32>(packedValues, 0x4) << 0x18;
                nngx::writeRegisters(0x233, 3, registerValues);
            }
            isNext = (u32)j >= (u32)componentNums[12] ? 0 : 1;
            j++;
        } while (isNext != 0);
    }
    u32* endCommand = sCommandPointer;
    if (endCommand < sCommandBufferEnd) {
        *endCommand = 1;
        endCommand[1] = 0x10245;
        endCommand = &endCommand[2];
        sCommandPointer = endCommand;
    }
    if (endCommand < sCommandBufferEnd) {
        *endCommand = 1;
        endCommand[1] = 0xF0231;
        endCommand = &endCommand[2];
        sCommandPointer = endCommand;
    }
    if (endCommand < sCommandBufferEnd) {
        *endCommand = 0;
        endCommand[1] = 0x10253;
        endCommand = &endCommand[2];
        sCommandPointer = endCommand;
    }
    if (endCommand < sCommandBufferEnd) {
        *endCommand = 1;
        endCommand[1] = 0xF0111;
        endCommand = &endCommand[2];
        sCommandPointer = endCommand;
    }
    return endCommand;
}

void glEnable(s32 capability)
{
    u32* p5;
    u32* p3;
    u32* p2;
    u32* isUpdateForced;
    u32* p;
    s32 dirtyFlags;
    u32* p4;
    u32* command = sCommandPointer;
    nngx::ContextState* state = sContextState;
    u32* commandEnd = sCommandBufferEnd;
    if (capability != 0xC11) {
        if (capability > 0xC11) {
            if (capability - 0x6411 == 0xF1) {
                state->unk1A = 1;
                return;
            }
            if (capability - 0x6702 == 0x7E) {
                if (state->mIsEarlyDepthTestEnabled == 1) {
                    isUpdateForced = (u32*)state->mIsUpdateForced;
                    if (!isUpdateForced) return;
                }
                if (command >= commandEnd) {
                    p = command;
                } else {
                    *command = 1 != 0 ? 1 : 1;
                    command[1] = 0x10062;
                    p = &command[2];
                    sCommandPointer = p;
                }
                if (p < sCommandBufferEnd) {
                    *p = 1 != 0 ? 1 : 1;
                    p[1] = 0x10118;
                    sCommandPointer = &p[2];
                }
                state->mIsEarlyDepthTestEnabled = true;
                dirtyFlags = state->mDirtyFlags | 0x100;
                goto L5A;
            }
            if (capability - 0x6780 == 32) {
                state->mIsDepthStencilCopyEnabled = true;
                return;
            }
            isUpdateForced = (u32*)(capability - 0x8037);
            if ((s32)isUpdateForced == 0) {
                isUpdateForced = (u32*)state->mIsPolygonOffsetFillEnabled;
                if ((u32)(s32)isUpdateForced != (u32)1) {
                    state->mIsPolygonOffsetFillEnabled = true;
                    dirtyFlags = state->mDirtyFlags | 4;
                    goto L5A;
                }
            }
        } else {
            if (capability == 0xB90) {
                if (state->mIsStencilTestEnabled == 1) {
                    isUpdateForced = (u32*)state->mIsUpdateForced;
                    if (!isUpdateForced) return;
                }
                s32 stencilTestRegister = sStencilTestRegister;
                s32 nextStencilTestRegister = 1 == 0 ? stencilTestRegister & ~1 : stencilTestRegister | 1;
                sStencilTestRegister = nextStencilTestRegister;
                if (command < commandEnd) {
                    *command = nextStencilTestRegister;
                    command[1] = 0x10105;
                    sCommandPointer = &command[2];
                }
                state->mIsStencilTestEnabled = true;
                dirtyFlags = state->mDirtyFlags | 0x100;
                goto L5A;
            }
            if (capability > 0xB90) {
                isUpdateForced = (u32*)sBlendFuncRegister;
                if (capability - 0xB00 == 0xE2) {
                    if (state->mIsBlendEnabled != 1 || state->mIsUpdateForced) {
                        if (!state->mIsColorLogicOpEnabled) {
                            if (command >= commandEnd) {
                                p2 = command;
                            } else {
                                if (1 == 0) isUpdateForced = (u32*)0x1010000;
                                *command = (s32)isUpdateForced;
                                p2 = &command[2];
                                command[1] = 0xF0101;
                                sCommandPointer = p2;
                            }
                            if (p2 >= sCommandBufferEnd) goto L8E;
                            *p2 = 0x100;
                            p2[1] = 0x20100;
                            p3 = &p2[2];
                        } else {
                            if (command >= commandEnd) goto L8E;
                            *command = 0;
                            p3 = &command[2];
                            command[1] = 0x20100;
                        }
                        sCommandPointer = p3;
                    L8E:;
                        state->mIsBlendEnabled = true;
                        state->mDirtyFlags |= 0x100;
                        return;
                    }
                } else if (capability - 0xBE2 == 16 && (state->mIsColorLogicOpEnabled != 1 || state->mIsUpdateForced)) {
                    if (1 == 0) {
                        if (command >= commandEnd) {
                            p4 = command;
                        } else {
                            if (!state->mIsBlendEnabled) isUpdateForced = (u32*)0x1010000;
                            *command = (s32)isUpdateForced;
                            p4 = &command[2];
                            command[1] = 0xF0101;
                            sCommandPointer = p4;
                        }
                        if (p4 >= sCommandBufferEnd) goto L6C;
                        *p4 = 0x100;
                        p4[1] = 0x20100;
                        p5 = &p4[2];
                    } else {
                        if (command >= commandEnd) goto L6C;
                        *command = 0;
                        p5 = &command[2];
                        command[1] = 0x20100;
                    }
                    sCommandPointer = p5;
                L6C:;
                    state->mIsColorLogicOpEnabled = true;
                    state->mDirtyFlags |= 0x100;
                    return;
                }
            } else {
                isUpdateForced = (u32*)(capability - 0xB44);
                if ((u32)(s32)&isUpdateForced[209] == (u32)0x344) {
                    isUpdateForced = (u32*)state->mIsCullFaceEnabled;
                    if ((u32)(s32)isUpdateForced == (u32)1) {
                        isUpdateForced = (u32*)state->mIsUpdateForced;
                        if (!isUpdateForced) return;
                    }
                    if (1 == 0) {
                        if (command < commandEnd) {
                            *command = 0;
                            isUpdateForced = &command[2];
                            command[1] = 0xF0040;
                            sCommandPointer = isUpdateForced;
                        }
                    } else if (command < commandEnd) {
                        s32 frontFace = state->mFrontFace;
                        s32 isCullFront = state->mCullFaceMode - 0x400 != 4 ? 0 : 1;
                        s32 isFrontCounterClockwise = frontFace - 0x900 != 1 ? 0 : 1;
                        *command = isCullFront == isFrontCounterClockwise ? 1 : 2;
                        isUpdateForced = &command[2];
                        command[1] = 0xF0040;
                        sCommandPointer = isUpdateForced;
                    }
                    state->mIsCullFaceEnabled = true;
                    return;
                }
                if ((u32)(s32)isUpdateForced == (u32)0x2D) {
                    if (state->mIsDepthTestEnabled == 1) {
                        isUpdateForced = (u32*)state->mIsUpdateForced;
                        if (!isUpdateForced) return;
                    }
                    s32 depthTestRegister = sDepthTestRegister;
                    s32 nextDepthTestRegister = 1 == 0 ? depthTestRegister & ~1 : depthTestRegister | 1;
                    sDepthTestRegister = nextDepthTestRegister;
                    if (command < commandEnd) {
                        *command = nextDepthTestRegister;
                        command[1] = 0x10107;
                        sCommandPointer = &command[2];
                    }
                    state->mIsDepthTestEnabled = true;
                    isUpdateForced = (u32*)(state->mDirtyFlags | 0x100);
                    state->mDirtyFlags = (s32)isUpdateForced;
                }
            }
        }
        return;
    }
    if (state->mIsScissorTestEnabled == 1) return;
    state->mIsScissorTestEnabled = true;
    dirtyFlags = state->mDirtyFlags | 0x200;
L5A:;
    state->mDirtyFlags = dirtyFlags;
}

void glCompressedTexImage2D(s32 target, s32 level, s32 internalFormat, s32 width, s32 height, s32 border, s32 imageSize, void* data)
{
    bool isNative;
    s32 format;
    s32 activeTexture2;
    nngx::TextureCube* textureCube;
    nngx::ContextState* state = sContextState;
    nngx::convertNativeFormat(internalFormat, &format, &isNative);
    s32 memoryFlags = (u32)target >> 16 << 16;
    if ((memoryFlags & (s32)0xFF000000) == 0) memoryFlags |= 0x1000000;
    if ((memoryFlags & 0xFF0000) == 0) memoryFlags |= 0x10000;
    s32 v3 = (u16)target - 0x8517;
    if ((u16)target != 0x8517) {
        if ((u16)target > 0x8517) {
            if (v3 != 1 && v3 != 2 && v3 != 3) return;
        } else {
            s32 v4 = (u16)target - 0xDE1;
            if (v4 == 0) {
                s32 activeTexture = state->mActiveTexture;
                void* texture = (state->mTextureBindings2D[activeTexture] != 0 ? sTextureState->mBoundTextures2D[activeTexture] : (nngx::TextureNode*)sTextureState)->mObject;
                nngx::setTexImage((nngx::Texture*)texture, (nngx::TextureImage*)((u8*)texture + 0x34), level == 0 ? 1 : -level, width, height, format, 0x1401, data, imageSize, isNative, memoryFlags);
                goto L45;
            }
            if (v4 - 0x7400 != 0x334 && v4 - 0x7734 != 1) return;
        }
    }
    activeTexture2 = state->mActiveTexture;
    textureCube = state->mTextureBindingsCube[activeTexture2] == 0 ? sTextureState->mDefaultTextureCube : (nngx::TextureCube*)sTextureState->mBoundTexturesCube[activeTexture2]->mObject;
    nngx::setTexImage(textureCube, (nngx::TextureImage*)((u8*)textureCube + (u16)target * 68 - 0x235960), level == 0 ? 1 : -level, width, height, format, 0x1401, data, imageSize, isNative, memoryFlags);
L45:;
    s32 dirtyBit = state->mActiveTexture + 0xA;
    field<s32>(state, ((u32)dirtyBit >> 5) * 4) = field<s32>(state, ((u32)dirtyBit >> 5) * 4) | lsl(1, dirtyBit & 0x1F);
}

void glDeleteBuffers(s32 num, s32* buffers)
{
    void* deallocator;
    s32 nodeId;
    nngx::ContextState* state = sContextState;
    for (s32 i = 0; i < num; i++) {
        s32 id = buffers[i];
        if (id != 0) {
            nngx::BufferState* bufferState = sBufferState;
            nngx::Buffer* prev = NULL;
            nngx::Buffer* node = bufferState->mNodes[(id & 0x1FF)];
            if (node) {
                for (;;) {
                    nodeId = node->mId;
                    if ((u32)nodeId >= (u32)id) break;
                    prev = node;
                    node = node->mNext;
                    if (!node) goto L6A;
                }
                if (node && nodeId == id) {
                    if (state->mVertexStateCollectionBinding == id) {
                        bufferState->mDeletedCollection = (nngx::Buffer*)id;
                    } else {
                        if (state->mArrayBufferBinding == id) {
                            state->mDirtyFlags |= 2;
                            state->mArrayBufferBinding = 0;
                            bufferState->mBoundArrayBuffer = NULL;
                        }
                        if (state->mElementArrayBufferBinding == buffers[i]) {
                            state->mDirtyFlags |= 2;
                            state->mElementArrayBufferBinding = 0;
                            bufferState->mBoundElementArrayBuffer = NULL;
                        }
                        s32 arrayIndex = 0;
                        do {
                            s32 arrayState = (s32)((u8*)state + arrayIndex * 24);
                            if (field<s32>(arrayState, 0x3F8) == buffers[i]) bufferState->mVertexBuffers[arrayIndex] = NULL;
                            nngx::Buffer** p = (nngx::Buffer**)field<s32>(arrayState, 0x410);
                            nngx::Buffer** p2 = p;
                            s32 arrayBufferId = buffers[i];
                            if ((u32)(s32)p2 == (u32)arrayBufferId) p = &bufferState->mNodes[arrayIndex];
                            arrayIndex += 2;
                            if ((u32)(s32)p2 == (u32)arrayBufferId) p[517] = NULL;
                        } while (arrayIndex < 0xC);
                        s32 freeId = buffers[i];
                        if ((u32)freeId < (u32)sNextBufferId) sNextBufferId = freeId;
                        if (prev) {
                            prev->mNext = node->mNext;
                        } else {
                            bufferState->mNodes[(freeId & 0x1FF)] = bufferState->mNodes[(freeId & 0x1FF)]->mNext;
                        }
                        s32 type = node->mType;
                        if (type == 0) {
                            if (node->mStorage) {
                                nngx::freeBufferStorage(node);
                                void* storageDeallocator = sNngxDeallocator;
                                if (!storageDeallocator) goto L6A;
                                ((void (*)(s32, s32, s32, s32))storageDeallocator)(0x10000, 0x100, 0, (s32)node->mStorage);
                            }
                            deallocator = sNngxDeallocator;
                            if (!deallocator) goto L6A;
                        } else {
                            if (type != 1) goto L6A;
                            nngx::BufferStorage* storage = node->mStorage;
                            if (storage) {
                                void* dataDeallocator = sNngxDeallocator;
                                if (!dataDeallocator) goto L6A;
                                ((void (*)(s32, s32, s32, s32))dataDeallocator)(0x10000, 0x100, 0, (s32)storage);
                            }
                            deallocator = sNngxDeallocator;
                            if (!deallocator) goto L6A;
                        }
                        ((void (*)(s32, s32, s32, s32))deallocator)(0x10000, 0x100, 0, (s32)node);
                    }
                }
            }
        }
    L6A:;
    }
}

void glDepthFunc(s32 func)
{
    s32 gasDepthFunc;
    nngx::ContextState* state = sContextState;
    if (state->mDepthFunc == func && !state->mIsUpdateForced) return;
    s32 depthTest = sDepthTestRegister & ~0xFE;
    switch (func - 0x200) {
    case 0:
        sDepthTestRegister = depthTest;
        gasDepthFunc = 0;
        break;
    case 1:
        sDepthTestRegister = depthTest | 64;
        sGasDepthFuncRegister = 0x3000000;
        goto L39;
    case 2:
        sDepthTestRegister = depthTest | 32;
        sGasDepthFuncRegister = 0x3000000;
        goto L39;
    case 3:
        sDepthTestRegister = depthTest | 0x50;
        sGasDepthFuncRegister = 0x3000000;
        goto L39;
    case 4:
        sDepthTestRegister = depthTest | 0x60;
        sGasDepthFuncRegister = 0x2000000;
        goto L39;
    case 5:
        sDepthTestRegister = depthTest | 0x30;
        sGasDepthFuncRegister = 0x3000000;
        goto L39;
    case 6:
        sDepthTestRegister = depthTest | 0x70;
        sGasDepthFuncRegister = 0x2000000;
        goto L39;
    case 7:
        sDepthTestRegister = depthTest | 16;
        gasDepthFunc = 0x1000000;
        break;
    default:
        return;
    }
    sGasDepthFuncRegister = gasDepthFunc;
L39:;
    u32* command = sCommandPointer;
    if (command < sCommandBufferEnd) {
        *command = sDepthTestRegister;
        command[1] = 0x10107;
        command = &command[2];
        sCommandPointer = command;
    }
    if (command < sCommandBufferEnd) {
        *command = sGasDepthFuncRegister;
        command[1] = 0x80126;
        sCommandPointer = &command[2];
    }
    state->mDepthFunc = func;
}

// Without an array buffer the vertices go through drawVertices. The mode 0x6010 is one of the geometry shader's.
void glDrawArrays(s32 mode, s32 first, s32 count)
{
    u32* drawCommand;
    u32* command;
    s32 triangleMode = 4;
    if (mode != triangleMode) {
        triangleMode = 5;
        if (mode != triangleMode) triangleMode = 6;
    }
    nngx::ContextState* state = sContextState;
    if (mode != triangleMode) {
        if (mode - 0x6000 != 16) return;
        state->mDirtyFlags |= 0x80000;
    }
    state->mLastDrawMode = state->mDrawMode;
    state->mDrawMode = mode;
    state->unk18 = 1;
    state->unk19 = 1;
    nngx::updateDirtyStates();
    if ((state->mIsCullFaceEnabled != 1 || state->mCullFaceMode - 0x400 != 8) && count != 0) {
        nngx::updateFragmentOperationMode();
        if (mode == 4) {
            command = sCommandPointer;
            if (command < sCommandBufferEnd) {
                *command = 0;
                command[1] = 0x2025E;
                command = &command[2];
                sCommandPointer = command;
            }
        } else if (mode == 5) {
            command = sCommandPointer;
            if (command < sCommandBufferEnd) {
                *command = 0x100;
                command[1] = 0x2025E;
                command = &command[2];
                sCommandPointer = command;
            }
        } else {
            command = sCommandPointer;
            u32* commandEnd = sCommandBufferEnd;
            if (mode != 6) {
                if (command < commandEnd) {
                    *command = 0x300;
                    command[1] = 0x2025E;
                    command = &command[2];
                    sCommandPointer = command;
                }
            } else if (command < commandEnd) {
                *command = 0x200;
                command[1] = 0x2025E;
                command = &command[2];
                sCommandPointer = command;
            }
        }
        if (command < sCommandBufferEnd) {
            *command = 1;
            command[1] = 0xF025F;
            sCommandPointer = &command[2];
        }
        u32* textureUnitRegister = (u32*)state->mTextureUnitRegister;
        s32 enabledTextures = (s32)textureUnitRegister & 7;
        u32* p = (u32*)enabledTextures;
        u32* p2 = NULL;
        if (p != p2) {
            textureUnitRegister = sCommandPointer;
            p = textureUnitRegister;
            p2 = sCommandBufferEnd;
        }
        if (p < p2) {
            *textureUnitRegister = enabledTextures;
            textureUnitRegister[1] = 0x10080;
            sCommandPointer = &textureUnitRegister[2];
        }
        if (!state->mUsesArrayBuffer) {
            drawCommand = nngx::drawVertices(count, 2, first, false);
        } else {
            if ((state->mExcludedStateMask & 0x200) == 0) {
                s32 vertexBaseAddress = state->mVertexBaseAddress;
                s32 v8 = count > 16 ? (count << 1) - 32 : 0;
                u32* indexCommandEnd = sCommandBufferEnd;
                u32* indexCommand = sCommandPointer;
                if ((u32)(v8 + vertexBaseAddress & 0xFFF) < 0xFE0) {
                    if (indexCommand < indexCommandEnd) {
                        *indexCommand = (s32)(s32)0x80000000;
                        indexCommand[1] = 0xF0227;
                        sCommandPointer = &indexCommand[2];
                    }
                } else if (indexCommand < indexCommandEnd) {
                    *indexCommand = (s32)(s32)0x80000020;
                    indexCommand[1] = 0xF0227;
                    sCommandPointer = &indexCommand[2];
                }
            }
            drawCommand = sCommandPointer;
            if (drawCommand < sCommandBufferEnd) {
                *drawCommand = 1;
                drawCommand[1] = 0x10253;
                drawCommand = &drawCommand[2];
                sCommandPointer = drawCommand;
            }
            if (drawCommand < sCommandBufferEnd) {
                *drawCommand = count;
                drawCommand[1] = 0xF0228;
                drawCommand = &drawCommand[2];
                sCommandPointer = drawCommand;
            }
            if (drawCommand < sCommandBufferEnd) {
                *drawCommand = first;
                drawCommand[1] = 0xF022A;
                drawCommand = &drawCommand[2];
                sCommandPointer = drawCommand;
            }
            if (drawCommand < sCommandBufferEnd) {
                *drawCommand = 0;
                drawCommand[1] = 0x10245;
                drawCommand = &drawCommand[2];
                sCommandPointer = drawCommand;
            }
            if (drawCommand < sCommandBufferEnd) {
                *drawCommand = 1;
                drawCommand[1] = 0xF022E;
                drawCommand = &drawCommand[2];
                sCommandPointer = drawCommand;
            }
            if (drawCommand < sCommandBufferEnd) {
                *drawCommand = 1;
                drawCommand[1] = 0x10245;
                drawCommand = &drawCommand[2];
                sCommandPointer = drawCommand;
            }
            if (drawCommand < sCommandBufferEnd) {
                *drawCommand = 1;
                drawCommand[1] = 0xF0231;
                drawCommand = &drawCommand[2];
                sCommandPointer = drawCommand;
            }
            if (drawCommand < sCommandBufferEnd) {
                *drawCommand = 0;
                drawCommand[1] = 0x8025E;
                drawCommand = &drawCommand[2];
                sCommandPointer = drawCommand;
            }
            if (drawCommand < sCommandBufferEnd) {
                *drawCommand = 0;
                drawCommand[1] = 0x8025E;
                drawCommand = &drawCommand[2];
                sCommandPointer = drawCommand;
            }
            if (drawCommand < sCommandBufferEnd) {
                *drawCommand = 0;
                drawCommand[1] = 0x10253;
                drawCommand = &drawCommand[2];
                sCommandPointer = drawCommand;
            }
            if (drawCommand < sCommandBufferEnd) {
                *drawCommand = 1;
                drawCommand[1] = 0xF0111;
                drawCommand = &drawCommand[2];
                sCommandPointer = drawCommand;
            }
        }
        u32* p3 = (u32*)enabledTextures;
        u32* p4 = NULL;
        if (p3 != p4) {
            drawCommand = sCommandPointer;
            p3 = drawCommand;
            p4 = sCommandBufferEnd;
        }
        if (p3 < p4) {
            *drawCommand = 0;
            drawCommand[1] = 0x10080;
            sCommandPointer = &drawCommand[2];
        }
        u32* endCommand = sCommandPointer;
        if (endCommand < sCommandBufferEnd) {
            *endCommand = 0x7FFF0000;
            endCommand[1] = 0xC02BA;
            sCommandPointer = &endCommand[2];
        }
        if (mode - 0x6000 == 16) {
            u32* geometryEndCommand = sCommandPointer;
            if (geometryEndCommand < sCommandBufferEnd) {
                *geometryEndCommand = 0x7FFF0000;
                geometryEndCommand[1] = 0xC028A;
                sCommandPointer = &geometryEndCommand[2];
            }
        }
        state->unk18 = 0;
        state->unk19 = 0;
        if (state->mInvalidStateMask != 0) state->mInvalidStateMask = 0;
    }
}

void glFrontFace(s32 mode)
{
    s32 cullMode;
    nngx::ContextState* state = sContextState;
    if (state->mFrontFace == mode && !state->mIsUpdateForced) return;
    state->mFrontFace = mode;
    u32* commandEnd = sCommandBufferEnd;
    u32* command = sCommandPointer;
    if (!state->mIsCullFaceEnabled) {
        u32* p = (u32*)state->mIsUpdateForced;
        u32* p2 = NULL;
        if (p != p2) {
            p = command;
            p2 = commandEnd;
        }
        if (p >= p2) return;
        cullMode = 0;
    } else {
        if (command >= commandEnd) return;
        s32 isCullFront = state->mCullFaceMode - 0x400 != 4 ? 0 : 1;
        s32 isFrontCounterClockwise = mode - 0x900 != 1 ? 0 : 1;
        cullMode = isCullFront == isFrontCounterClockwise ? 1 : 2;
    }
    *command = cullMode;
    command[1] = 0xF0040;
    sCommandPointer = &command[2];
}

void glGenBuffers(s32 num, s32* buffers)
{
    s32 buffer;
    s32 nodeIndex;
    nngx::Buffer* node;
    s32 nodeId;
    s32 id;
    nngx::Buffer* next;
    s32 isUsed;
    s32 i = 0;
    if (num > 0) {
    L7:;
        for (;;) {
            void* allocator = sNngxAllocator;
            if (!allocator) {
                buffer = 0;
            } else {
                buffer = ((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 16);
            }
            field<s32>(buffer, 0x0) = 0;
            field<s32>(buffer, 0x4) = 0;
            field<s32>(buffer, 0x8) = 0;
            field<s32>(buffer, 0xC) = 0;
            s32 nextId = sNextBufferId;
            nngx::BufferState* bufferState = sBufferState;
            for (;;) {
                nodeIndex = nextId & 0x1FF;
                node = bufferState->mNodes[nodeIndex];
                if (node) {
                    nodeId = node->mId;
                    id = nextId;
                    if (nodeId != id) {
                        if ((u32)nodeId > (u32)id) {
                            buffers[i] = nextId;
                            field<s32>(buffer, 0x0) = nextId;
                            field<s32>(buffer, 0xC) = (s32)bufferState->mNodes[(nextId & 0x1FF)];
                            goto L2E;
                        }
                        next = node->mNext;
                        isUsed = 0;
                        if (next) {
                            do {
                                s32 nextNodeId = next->mId;
                                s32 wantedId = nextId;
                                if (nextNodeId == wantedId) {
                                    isUsed = 1;
                                    break;
                                }
                                if ((u32)nextNodeId > (u32)wantedId) {
                                    buffers[i] = nextId;
                                    field<s32>(buffer, 0x0) = nextId;
                                    node->mNext = (nngx::Buffer*)buffer;
                                    field<s32>(buffer, 0xC) = (s32)next;
                                    goto L4E;
                                }
                                node = next;
                                next = next->mNext;
                            } while (next);
                            if (0 != 0) goto L4E;
                            if (isUsed != 0) goto L54;
                            break;
                        }
                    L4A:;
                        node->mNext = (nngx::Buffer*)buffer;
                        field<s32>(buffer, 0x0) = nextId;
                        field<s32>(buffer, 0xC) = 0;
                        buffers[i] = nextId;
                        goto L4E;
                    }
                L54:;
                    nextId++;
                    continue;
                }
                buffers[i] = nextId;
                field<s32>(buffer, 0x0) = nextId;
                nodeIndex = nextId & 0x1FF;
                field<s32>(buffer, 0xC) = 0;
            L2E:;
                bufferState->mNodes[nodeIndex] = (nngx::Buffer*)buffer;
            L4E:;
                i++;
                sNextBufferId = nextId + 1;
                if (i < num) goto L7;
                return;
            }
            if (!next) goto L4A;
            buffer = ((s64 (*)())&abort)();
            goto L4A;
        }
    }
}
