#include "System/StaticInitializersPackunFire.hpp"

#include "Boss/BunbunAndPunpunTagObjUpdateBattle.hpp"
#include "Boss/KoopaCameras.hpp"
#include "Demo/DemoStarterParts.hpp"
#include "Enemy/BombHeiTailParts.hpp"
#include "Enemy/BombHeiTailUpdateVelocity.hpp"
#include "Enemy/GhostPlayer.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunFire.hpp"
#include "Enemy/PataKuribo.hpp"
#include "Enemy/Sokuten.hpp"
#include "Enemy/TeresaRail.hpp"
#include "Enemy/Wanwan.hpp"
#include "Enemy/WanwanRoot.hpp"
#include "Enemy/WooGanSand.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/CoinCollectAppearBound.hpp"
#include "Item/CoinCollectParts.hpp"
#include "Item/CountUpCoinParts.hpp"
#include "Item/KinokoOneUpAppear.hpp"
#include "Item/KinokoSuperAppear.hpp"
#include "Layout/ChangeCoverParts.hpp"
#include "Layout/CounterCoinEnd.hpp"
#include "Layout/CounterCoinParts.hpp"
#include "Layout/CounterCoinStartAppear.hpp"
#include "Layout/CourseClearParts.hpp"
#include "Layout/GuideView3D.hpp"
#include "Layout/PaneMovementShake.hpp"
#include "Layout/PaneMovementSquash.hpp"
#include "Layout/TitleMenuDecide.hpp"
#include "Layout/TitleMenuParts.hpp"
#include "Layout/WindowSave.hpp"
#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Eft/EmitterCompactCalc.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BarrelNrvFall.hpp"
#include "Library/Nerve/BarrelNrvMove.hpp"
#include "Library/Nerve/KuriboTailSearchNrvUnused.hpp"
#include "Library/Nerve/NerveAction.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/SaveDataAccessSequenceNrvSaveCompleted.hpp"
#include "Library/Nerve/SpikeStickNrvMoveBack.hpp"
#include "Library/Nerve/SpikeStickNrvMoveSign.hpp"
#include "Library/Nerve/SpikeStickNrvWaitBack.hpp"
#include "Library/Nerve/StageSceneNrvDemo.hpp"
#include "Library/Nerve/StageSceneNrvMiss.hpp"
#include "Library/Nerve/TitleSceneNrvTitleEnd.hpp"
#include "Library/Nerve/TrampolineNrvUnused.hpp"
#include "Library/Nerve/WarpPorterNrvUnused.hpp"
#include "Library/Nn/AppletCommands.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/BinaryStreamFormat.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "MapObj/Candlestand.hpp"
#include "MapObj/KoopaPillar.hpp"
#include "MapObj/KoopaPillarExeBreak.hpp"
#include "MapObj/KoopaSwitchParts.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/NeedleBlock.hpp"
#include "MapObj/NeedleFloor.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "MapObj/PhotoAlbum.hpp"
#include "MapObj/PresentBox.hpp"
#include "MapObj/RestartObj.hpp"
#include "MapObj/SpikeStick.hpp"
#include "MapObj/SwingSpike.hpp"
#include "MapObj/Trampoline.hpp"
#include "MapObj/UpperBlock.hpp"
#include "MapObj/WarpPorter.hpp"
#include "Math/Vector.hpp"
#include "Npc/KinopioTelescope.hpp"
#include "Player/PlayerBindEndParam.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Scene/FileLoader.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/ProductStateTitleNrvTitle.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003A20D0[];
extern u8 data_003A8DF8[];
extern u8 data_003A8E08[];
extern u8 data_003A8E18[];
extern u8 data_003B120C[];
extern u8 data_003B121C[];
extern u8 data_003B122C[];
extern u8 data_003B123C[];
extern u8 data_003B124C[];
extern u8 data_003B1280[];
extern u8 data_003B1290[];
extern u8 data_003B12A0[];
extern u8 data_003B12B0[];
extern u8 data_003B133C[];
extern u8 data_003B134C[];
extern u8 data_003B135C[];
extern u8 data_003B136C[];
extern u8 data_003B137C[];
extern u8 data_003B138C[];
extern u8 data_003B13A8[];
extern u8 data_003B13B8[];
extern u8 data_003B13C8[];
extern u8 data_003B1EC4[];
extern u8 data_003B1ED4[];
extern u8 data_003B1EE4[];
extern u8 data_003B1EF4[];
extern u8 data_003B1F04[];
extern u8 data_003B1F14[];
extern u8 data_003B1F24[];
extern u8 data_003B1F34[];
extern u8 data_003B1F44[];
extern u8 data_003B1F54[];
extern u8 data_003B1F64[];
extern u8 data_003B1F74[];
extern u8 data_003B1F84[];
extern u8 data_003B1F94[];
extern u8 data_003B1FA4[];
extern u8 data_003B1FB4[];
extern u8 data_003B1FC4[];
extern u8 data_003B1FD4[];
extern u8 data_003B2074[];
extern u8 data_003B2084[];
extern u8 data_003B2094[];
extern u8 data_003B20A4[];
extern u8 data_003B20B4[];
extern u8 data_003B20C4[];
extern u8 data_003B20D4[];
extern u8 data_003B20E4[];
extern u8 data_003B20F4[];
extern u8 data_003B2104[];
extern u8 data_003B2114[];
extern u8 data_003B2124[];
extern u8 data_003B23C4[];
extern u8 data_003B23D4[];
extern u8 data_003B23E4[];
extern u8 data_003B23F4[];
extern u8 data_003B2404[];
extern u8 data_003B6E5C[];
extern u8 data_003B6E6C[];
extern u8 data_003B6E7C[];
extern u8 data_003B6E8C[];
extern u8 data_003B6E9C[];
extern u8 data_003B6EAC[];
extern u8 data_003B6EBC[];
extern u8 data_003B6ECC[];
extern u8 data_003B6FE0[];
extern u8 data_003B6FF0[];
extern u8 data_003B7000[];
extern u8 data_003B7010[];
extern u8 data_003B7020[];
extern u8 data_003B7030[];
extern u8 data_003B7040[];
extern u8 data_003B7050[];
extern u8 data_003B71E4[];
extern u8 data_003B71F4[];
extern u8 data_003B7204[];
extern u8 data_003B7214[];
extern u8 data_003B7224[];
extern u8 data_003B7234[];
extern u8 data_003B79BC[];
extern u8 data_003B79CC[];
extern u8 data_003B79DC[];
extern u8 data_003B79F4[];
extern u8 data_003B7A28[];
extern u8 data_003B7A38[];
extern u8 data_003B7A48[];
extern u8 data_003B7A58[];
extern u8 data_003B7C34[];
extern u8 data_003B7C44[];
extern u8 data_003B84D8[];
extern u8 data_003B84E8[];
extern u8 data_003B84F8[];
extern u8 data_003B8508[];
extern u8 data_003B8518[];
extern u8 data_003B8528[];
extern u8 data_003B8538[];
extern u8 data_003B8548[];
extern u8 data_003B99C8[];
extern u8 data_003B99D8[];
extern u8 data_003BA4EC[];
extern u8 data_003BA4FC[];
extern u8 data_003BA50C[];
extern u8 data_003BA51C[];
extern u8 data_003BA7B8[];
extern u8 data_003BA7C8[];
extern u8 data_003BA7D8[];
extern u8 data_003BA7E8[];
extern u8 data_003BA7F8[];
extern u8 data_003BA808[];
extern u8 data_003BA818[];
extern u8 data_003BA828[];
extern u8 data_003BA838[];
extern u8 data_003BBDA4[];
extern u8 data_003BBF64[];
extern u8 data_003BBF74[];
extern u8 data_003BBF84[];
extern u8 data_003BBF94[];
extern u8 data_003BBFA4[];
extern u8 data_003BBFB4[];
extern u8 data_003BC124[];
extern u8 data_003BC134[];
extern u8 data_003BC144[];
extern u8 data_003BC154[];
extern u8 data_003BC164[];
extern u8 data_003BC770[];
extern u8 data_003BC780[];
extern u8 data_003BC790[];
extern u8 data_003BC7A0[];
extern u8 data_003BCCD0[];
extern u8 data_003BCCE0[];
extern u8 data_003BCCF0[];
extern u8 data_003BCD00[];
extern u8 data_003BCD10[];
extern u8 data_003BCD20[];
extern u8 data_003BCD30[];
extern u8 data_003BCD40[];
extern u8 data_003BCD50[];
extern u8 data_003BCD60[];
extern u8 data_003BCD70[];
extern u8 data_003BCD80[];
extern u8 data_003BCD90[];
extern u8 data_003BD35C[];
extern u8 data_003BD36C[];
extern u8 data_003BE524[];
extern u8 data_003BE534[];
extern u8 data_003BE544[];
extern u8 data_003BE588[];
extern u8 data_003BE598[];
extern u8 data_003BE5A8[];
extern u8 data_003BE5B8[];
extern u8 data_003BE5C8[];
extern u8 data_003BE860[];
extern u8 data_003BE870[];
extern u8 data_003BE8C8[];
extern u8 data_003BE8D8[];
extern u8 data_003BE8E8[];
extern u8 data_003BE92C[];
extern u8 data_003BE93C[];
extern u8 data_003BE94C[];
extern u8 data_003BE95C[];
extern u8 data_003BE96C[];
extern u8 data_003BE97C[];
extern u8 data_003BEC24[];
extern u8 data_003BEC34[];
extern u8 data_003BEC44[];
extern u8 data_003BEC54[];
extern u8 data_003BEC64[];
extern u8 data_003BEF34[];
extern u8 data_003BEF44[];
extern u8 data_003BF0CC[];
extern u8 data_003BF0DC[];
extern u8 data_003BF0EC[];
extern u8 data_003BF0FC[];
extern u8 data_003BF10C[];
extern u8 data_003BF11C[];
extern u8 data_003BF12C[];
extern u8 data_003BF3C0[];
extern u8 data_003BF3D4[];
extern u8 data_003BF3E8[];
extern u8 data_003BF3FC[];
extern u8 data_003BF410[];
extern u8 data_003BF424[];
extern u8 data_003BF54C[];
extern u8 data_003BF55C[];
extern u8 data_003BF56C[];
extern u8 data_003BF7B0[];
extern u8 data_003BF858[];
extern u8 data_003BF868[];
extern u8 data_003BF878[];
extern u8 data_003BF994[];
extern u8 data_003BF9A4[];
extern u8 data_003BFCEC[];
extern u8 data_003BFCFC[];
extern u8 data_003BFD0C[];
extern u8 data_003BFD1C[];
extern u8 data_003BFD2C[];
extern u8 data_003BFD3C[];
extern u8 data_003BFD4C[];
extern u8 data_003BFD5C[];
extern u8 data_003C07FC[];
extern u8 data_003C0ED8[];
extern u8 data_003C0EE8[];
extern u8 data_003C11B8[];
extern u8 data_003C11C8[];
extern u8 data_003C2A64[];
extern u8 data_003C2A78[];
extern u8 data_003C2A8C[];
extern u8 data_003C2AA0[];
extern u8 data_003DA114[];
extern s32 sFrameworkThreadPriority;
extern s32 data_003E23D0;
extern s32 data_003E23D8;
extern s32 data_003E23DC;
extern s32 data_003E23E0;
extern s32 data_003E24D0;
extern s32 data_003E24D4;
extern s32 data_003EF1B4;
extern u8 data_003F1068;
extern u8 data_003F1069;
extern u8 data_003F106A;
extern u8 data_003F106B;
extern u8 data_003F106C;
extern u8 data_003F106D;
extern u8 data_003F106E;
extern u8 data_003F106F;
extern f32 data_003F1070;
extern f32 data_003F1074;
extern f32 data_003F1078;
extern f32 data_003F107C;
extern f32 data_003F1080;
extern f32 data_003F1084;
extern f32 data_003F1088;
extern f32 data_003F108C;
extern f32 data_003F1090;
extern f32 data_003F1094;
extern KuriboTailSearchNrvUnused sKuriboTailSearchNrvUnused;
extern SpikeStickNrvWaitBack sSpikeStickNrvWaitBack;
extern SpikeStickNrvMoveSign sSpikeStickNrvMoveSign;
extern SpikeStickNrvMoveBack sSpikeStickNrvMoveBack;
extern TrampolineNrvUnused sTrampolineNrvUnused;
extern WarpPorterNrvUnused sWarpPorterNrvUnused;
extern BarrelNrvFall sBarrelNrvFall;
extern BarrelNrvMove sBarrelNrvMove;
extern s32 data_003F364C;
extern s32 data_003F3650;
extern s32 data_003F3654;
extern s32 data_003F3658;
extern s32 data_003F365C;
extern s32 data_003F3660;
extern s32 data_003F366C;
extern s32 data_003F3670;
extern s32 data_003F3674;
extern s32 data_003F3678;
extern s32 data_003F367C;
extern s32 data_003F3680;
extern s32 data_003F3684;
extern s32 data_003F3688;
extern s32 data_003FA4C0;
extern s32 data_003FA4C4;
extern u8 data_003FA4C8;
extern sead::TextStreamFormat sTextStreamFormat;
extern f32 data_0042F934;
extern f32 data_0042F938;
extern f32 data_0042F93C;
extern f32 data_0042FD70;
extern f32 data_0042FD74;
extern f32 data_0042FD78;
extern f64 data_00430510;
extern f64 data_00430518;
extern f64 data_00430520;
extern f64 data_00430528;
extern f64 data_00430530;
extern f64 data_00430538;
extern f64 data_00430540;
extern f64 data_00430548;
extern f64 data_00430550;
extern f64 data_00430558;
extern f64 data_00430560;
extern f64 data_00430568;
extern f64 data_00430570;
extern f64 data_00430578;
extern f32 data_00430580;
extern f32 data_00430584;
extern f32 data_00430588;
extern f32 data_0043058C;
extern f64 data_00430590;
extern f64 data_00430598;
extern f64 data_004305A0;
extern f64 data_004305A8;
extern f64 data_004305B0;
extern f64 data_004305B8;
extern f64 data_004305C0;
extern s32 data_00430604;
extern s32 data_00430608;
extern s32 data_0043060C;
extern s32 data_00430610;
extern s32 data_00430614;
extern s32 data_00430618;
extern s32 data_0043061C;
extern s32 data_00430620;
extern s32 data_00430624;
extern s32 data_00430628;
extern s32 data_0043062C;
extern s32 data_00430630;
extern s32 data_00430634;
extern s32 data_00430638;
extern s32 data_0043063C;
extern s32 data_00430640;
extern s32 data_00430644;
extern s32 data_00430648;
extern s32 data_0043064C;
extern s32 data_00430650;
extern s32 data_00430654;
extern s32 data_00430658;
extern s32 data_0043065C;
extern s32 data_00430660;
extern s32 data_00430664;
extern s32 data_00430668;
extern s32 data_0043066C;
extern f64 data_00430680;
extern f64 data_00430688;
extern f64 data_00430690;
extern f64 data_00430698;
extern f64 data_004306A0;
extern f64 data_004306A8;
extern f64 data_004306B0;
extern f64 data_004306B8;
extern f64 data_004306C0;
extern f64 data_004306C8;
extern f64 data_004306D0;
extern f64 data_004306D8;
extern f64 data_004306E0;
extern f64 data_004306E8;
extern f64 data_004306F0;
extern f64 data_004306F8;
extern f64 data_00430700;
extern f64 data_00430708;
extern f64 data_00430710;
extern f64 data_00430718;
extern f64 data_00430720;
extern f64 data_00430728;
extern f64 data_00430730;
extern f64 data_00430738;
extern sead::Vector4f sUnitX;
extern sead::Vector4f sUnitY;
extern sead::Vector4f sUnitZ;
extern s32 data_004307A0;
extern s32 data_004307A4;
extern s32 data_004307A8;
extern s32 data_004307AC;
extern s32 data_004307B0;
extern s32 data_004307B4;
extern s32 data_004307B8;
extern s32 data_004307BC;
extern s32 data_004307C0;
extern s32 data_004307C4;
extern s32 data_004307C8;
extern s32 data_004307CC;
extern s32 data_004307D0;
extern s32 data_004307D4;
extern s32 data_004307D8;
extern s32 data_004307DC;
extern s32 data_004307E0;
extern s32 data_004307E4;
extern s32 data_004307E8;
extern s32 data_004307EC;
extern s32 data_004307F0;
extern s32 data_004307F4;
extern s32 data_004307F8;
extern s32 data_004307FC;
extern s32 data_00430800;
extern s32 data_00430804;
extern s32 data_00430808;
extern s32 data_0043080C;
extern s32 data_00430810;
extern s32 data_00430814;
extern s32 data_00430818;
extern s32 data_0043081C;
extern s32 data_00430820;
extern s32 data_00430824;
extern s32 data_00430828;
extern s32 data_0043082C;
extern s32 data_00430830;
extern s32 data_00430834;
extern s32 data_00430838;
extern s32 data_0043083C;
extern s32 data_00430840;
extern s32 data_00430844;
extern s32 data_00430848;
extern s32 data_0043084C;
extern s32 data_00430850;
extern s32 data_00430854;
extern s32 data_00430858;
extern s32 data_0043085C;
extern f64 data_00430860;
extern f64 data_00430868;
extern f64 data_00430870;
extern f64 data_00430878;
extern f64 data_00430880;
extern f64 data_00430888;
extern f64 data_00430890;
extern f64 data_00430898;
extern f32 data_004308A0;
extern f32 data_004308A4;
extern f32 data_004308A8;
extern f32 data_004308AC;
extern f32 data_004308B0;
extern f32 data_004308B4;
extern f32 data_004308B8;
extern f32 data_004308BC;
extern f32 data_004308C0;
extern f32 data_004308C4;
extern f32 data_004308C8;
extern f32 data_004308CC;
extern f32 data_004308D0;
extern f32 data_004308D4;
extern f32 data_004308D8;
extern f32 data_004308DC;
extern f64 data_004308E0;
extern f64 data_004308E8;
extern f64 data_004308F0;
extern f64 data_004308F8;
extern f64 data_00430900;
extern f64 data_00430908;
extern f32 data_00430910;
extern f32 data_00430914;
extern f32 data_00430918;
extern f32 data_0043091C;
extern f64 data_00430920;
extern f64 data_00430928;
extern f64 data_00430930;
extern f64 data_00430938;
extern f64 data_00430940;
extern f64 data_00430948;
extern f32 data_00430950;
extern f32 data_00430954;
extern f32 data_00430958;
extern f32 data_0043095C;
extern f32 data_00430960;
extern f32 data_00430964;
extern f32 data_00430968;
extern f32 data_0043096C;
extern f32 data_00430970;
extern f32 data_00430974;
extern f32 data_00430978;
extern f32 data_0043097C;
extern f32 data_00430980;
extern f32 data_00430984;
extern f32 data_00430988;
extern f32 data_0043098C;
extern f32 data_00430990;
extern f32 data_00430994;
extern f32 data_00430998;
extern f32 data_0043099C;
extern f32 data_004309A0;
extern f32 data_004309A4;
extern f32 data_004309A8;
extern f32 data_004309AC;
extern f32 data_004309B0;
extern f32 data_004309B4;
extern f32 data_004309B8;
extern f32 data_004309BC;
extern f32 data_004309C0;
extern f32 data_004309C4;
extern f32 data_004309C8;
extern f32 data_004309CC;
extern f64 data_004309D0;
extern f64 data_004309D8;
extern f64 data_004309E0;
extern f64 data_004309E8;
extern f64 data_004309F0;
extern f64 data_004309F8;
extern f32 data_00430A00;
extern f32 data_00430A04;
extern f32 data_00430A08;
extern f32 data_00430A0C;
extern f32 data_00430A10;
extern f32 data_00430A14;
extern f32 data_00430A18;
extern f32 data_00430A1C;
extern f32 data_00430A20;
extern f32 data_00430A24;
extern f32 data_00430A28;
extern f32 data_00430A2C;
extern f64 data_00430A30;
extern f64 data_00430A38;
extern f64 data_00430A40;
extern f64 data_00430A48;
extern f64 data_00430A50;
extern f32 data_00430A58;
extern f32 data_00430A5C;
extern f32 data_00430A60;
extern f32 data_00430A64;
extern f32 data_00430A68;
extern f32 data_00430A6C;
extern f32 data_00430A70;
extern f32 data_00430A74;
extern f32 data_00430A78;
extern f32 data_00430A7C;
extern f32 data_00430A80;
extern f32 data_00430A84;
extern f32 data_00430AB8;
extern f32 data_00430ABC;
extern f32 data_00430AC0;
extern f32 data_00430AC4;
extern f32 data_00430AC8;
extern f32 data_00430ACC;
extern f32 data_00430AD0;
extern f32 data_00430AD4;
extern f64 data_00430AD8;
extern f64 data_00430AE0;
extern f64 data_00430AE8;
extern f64 data_00430AF0;
extern f64 data_00430AF8;
extern f64 data_00430B00;
extern f64 data_00430B08;
extern f64 data_00430B10;
extern f64 data_00430B18;
extern f64 data_00430B20;
extern f64 data_00430B28;
extern f64 data_00430B30;
extern f64 data_00430B38;
extern f32 data_00430B40;
extern f32 data_00430B44;
extern f32 data_00430B48;
extern f32 data_00430B4C;
extern f32 data_00430B50;
extern f32 data_00430B54;
extern f32 data_00430B58;
extern f32 data_00430B5C;
extern f32 data_00430B60;
extern f32 data_00430B64;
extern f32 data_00430B68;
extern f32 data_00430B6C;
extern f64 data_00430B70;
extern f64 data_00430B78;
extern f64 data_00430B80;
extern f64 data_00430B88;
extern f64 data_00430B90;
extern f64 data_00430B98;
extern f64 data_00430BA0;
extern f64 data_00430BA8;
extern f64 data_00430BB0;
extern f32 data_00430BB8;
extern f32 data_00430BBC;
extern f32 data_00430BC0;
extern f32 data_00430BC4;
extern f32 data_00430BC8;
extern f32 data_00430BCC;
extern f32 data_00430BD0;
extern f32 data_00430BD4;
extern f32 data_00430BD8;
extern f32 data_00430BDC;
extern f32 data_00430BE0;
extern f32 data_00430BE4;
extern f32 data_00430BE8;
extern f32 data_00430BEC;
extern f32 data_00430BF0;
extern f32 data_00430BF4;

void initPackunFireStatics()
{
    sPackunFireHeadOffset.x = 85.0f;
    sPackunFireHeadOffset.y = 0.0f;
    sPackunFireHeadOffset.z = 0.0f;
    (s32&)sPackunFireNrvWait = (s32)data_003BBF64;
    (s32&)sPackunFireNrvTurn = (s32)data_003BBF74;
    (s32&)sPackunFireNrvAttackSign = (s32)data_003BBF84;
    (s32&)sPackunFireNrvAttack = (s32)data_003BBF94;
    (s32&)sPackunFireNrvPressDown = (s32)data_003BBFA4;
    (s32&)sPackunFireNrvBlowDown = (s32)data_003BBFB4;
}

void initPaneMovementShakeStatics()
{
    (s32&)sPaneMovementShakeNrvShake = (s32)data_003B99C8;
}

void initPaneMovementSquashStatics()
{
    (s32&)sPaneMovementSquashNrvSquash = (s32)data_003B99D8;
}

void initPataKuriboStatics()
{
    (s32&)sPataKuriboNrvMove = (s32)data_003BC124;
    (s32&)sPataKuriboNrvTurn = (s32)data_003BC134;
    (s32&)sPataKuriboNrvPressDown = (s32)data_003BC144;
    (s32&)sPataKuriboNrvHipDropDown = (s32)data_003BC154;
    (s32&)sPataKuriboNrvBlowDown = (s32)data_003BC164;
}

void initPatanBoardStatics()
{
    (s32&)sPatanBoardNrvHide = (s32)data_003BEC24;
    (s32&)sPatanBoardNrvOpenStart = (s32)data_003BEC34;
    (s32&)sPatanBoardNrvOpen = (s32)data_003BEC44;
    (s32&)sPatanBoardNrvWait = (s32)data_003BEC54;
    (s32&)sPatanBoardNrvClose = (s32)data_003BEC64;
}

void initPhotoAlbumStatics()
{
    (s32&)sPhotoAlbumNrvAppear = (s32)data_003B71E4;
    (s32&)sPhotoAlbumNrvReaction = (s32)data_003B71F4;
    (s32&)sPhotoAlbumNrvTrampled = (s32)data_003B7204;
    (s32&)sPhotoAlbumNrvWait = (s32)data_003B7214;
    (s32&)sPhotoAlbumNrvOpen = (s32)data_003B7224;
    (s32&)sPhotoAlbumNrvOpenEnd = (s32)data_003B7234;
}

void initPlayerUtilStatics()
{
    sShadowSizeRateOnGround.x = 1.7f;
    sShadowSizeRateOnGround.y = 0.15f;
    sShadowSizeRateOnGround.z = 1.7f;
    sShadowSizeRateInAir.x = 1.0f;
    sShadowSizeRateInAir.y = 4.0f;
    sShadowSizeRateInAir.z = 1.0f;
}

void initPresentBoxStatics()
{
    sPresentBoxMiiIconOffset.x = 60.0f;
    sPresentBoxMiiIconOffset.y = -9.0f;
    sPresentBoxMiiIconOffset.z = -4.0f;
    (s32&)sPresentBoxNrvWait = (s32)data_003BEF34;
    (s32&)sPresentBoxNrvOpen = (s32)data_003BEF44;
}

void initRailDotEndStatics()
{
    (s32&)sRailDotEndNrvWait = (s32)data_003C11B8;
}

void initRailDrawerStatics()
{
    (s32&)sRailDrawerNrvWait = (s32)data_003C11C8;
}

void initRestartObjStatics()
{
    (s32&)sRestartObjNrvBefore = (s32)data_003BF0CC;
    (s32&)sRestartObjNrvShakeBefore = (s32)data_003BF0DC;
    (s32&)sRestartObjNrvGet = (s32)data_003BF0EC;
    (s32&)sRestartObjNrvAfter = (s32)data_003BF0FC;
    (s32&)sRestartObjNrvShake = (s32)data_003BF10C;
    (s32&)sRestartObjNrvShakeEnd = (s32)data_003BF11C;
    (s32&)sRestartObjNrvShakeInterval = (s32)data_003BF12C;
}

void initSpikeStickStatics()
{
    new ((void*)&sSpikeStickNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sSpikeStickNrvWaitOnSwitchA) al::NerveAction();
    (s32&)sSpikeStickNrvWaitOnSwitchA = (s32)data_003BF3C0;
    new ((void*)&sSpikeStickNrvWaitBack) al::NerveAction();
    (s32&)sSpikeStickNrvWaitBack = (s32)data_003BF3D4;
    new ((void*)&sSpikeStickNrvMoveSign) al::NerveAction();
    (s32&)sSpikeStickNrvMoveSign = (s32)data_003BF3E8;
    new ((void*)&sSpikeStickNrvMoveFront) al::NerveAction();
    (s32&)sSpikeStickNrvMoveFront = (s32)data_003BF3FC;
    new ((void*)&sSpikeStickNrvWaitFront) al::NerveAction();
    (s32&)sSpikeStickNrvWaitFront = (s32)data_003BF410;
    new ((void*)&sSpikeStickNrvMoveBack) al::NerveAction();
    (s32&)sSpikeStickNrvMoveBack = (s32)data_003BF424;
    sSpikeStickBodyEndOffset.x = 0.0f;
    sSpikeStickBodyEndOffset.y = 1600.0f;
    sSpikeStickBodyEndOffset.z = 0.0f;
    sSpikeStickStopEffectOffset.x = 0.0f;
    sSpikeStickStopEffectOffset.y = 1900.0f;
    sSpikeStickStopEffectOffset.z = 0.0f;
}

void initStageSceneStatics()
{
    (s32&)sStageSceneNrvOpeningDemo = (s32)data_003B1EC4;
    (s32&)sStageSceneNrvPlay = (s32)data_003B1ED4;
    (s32&)sStageSceneNrvStop = (s32)data_003B1EE4;
    (s32&)sStageSceneNrvPlayerDemo = (s32)data_003B1EF4;
    (s32&)sStageSceneNrvDemo = (s32)data_003B1F04;
    (s32&)sStageSceneNrvPause = (s32)data_003B1F14;
    (s32&)sStageSceneNrvItemStock = (s32)data_003B1F24;
    (s32&)sStageSceneNrvGoal = (s32)data_003B1F34;
    (s32&)sStageSceneNrvClear = (s32)data_003B1F44;
    (s32&)sStageSceneNrvWorldWarp = (s32)data_003B1F54;
    (s32&)sStageSceneNrvKoopaLastDoor = (s32)data_003B1F64;
    (s32&)sStageSceneNrvTimeUp = (s32)data_003B1F74;
    (s32&)sStageSceneNrvMiss = (s32)data_003B1F84;
    (s32&)sStageSceneNrvMissEnd = (s32)data_003B1F94;
    (s32&)sStageSceneNrvGameOver = (s32)data_003B1FA4;
    (s32&)sStageSceneNrvGameOverEnd = (s32)data_003B1FB4;
    (s32&)sStageSceneNrvGoBackCourseSelect = (s32)data_003B1FC4;
    (s32&)sStageSceneNrvGoBackTitle = (s32)data_003B1FD4;
    data_003F1070 = 1.0f;
    data_003F1074 = 1.0f;
    data_003F1068 = 0xF0;
    data_003F1069 = 0x3C;
    data_003F106A = 0x3C;
    data_003F106B = 0xFF;
    data_003F1078 = 35.0f;
    data_003F107C = 200.0f;
    data_003F1080 = 100.0f;
    data_003F1084 = 200.0f;
    data_003F106C = 0xF0;
    data_003F106D = 0x3C;
    data_003F106E = 0x3C;
    data_003F106F = 0xFF;
    data_003F1088 = 3.0f;
    data_003F108C = 150.0f;
    data_003F1090 = 150.0f;
    data_003F1094 = 150.0f;
    sStageSceneMissColor.b = 0.05f;
    sStageSceneMissColor.a = 1.0f;
    sStageSceneMissColor.r = 0.0f;
    sStageSceneMissColor.g = 0.025f;
    sStageSceneMissColor.clamp();
}

void initSwingSpikeStatics()
{
    (s32&)sSwingSpikeNrvWaitSwitch = (s32)data_003BF54C;
    (s32&)sSwingSpikeNrvSwing = (s32)data_003BF55C;
    (s32&)sSwingSpikeNrvBreak = (s32)data_003BF56C;
}

void initTeresaRailStatics()
{
    (s32&)sTeresaRailNrvMove = (s32)data_003BC770;
    (s32&)sTeresaRailNrvReaction = (s32)data_003BC780;
    (s32&)sTeresaRailNrvReactionAppear = (s32)data_003BC790;
    (s32&)sTeresaRailNrvDie = (s32)data_003BC7A0;
    sTeresaRailCoinOffset.x = 0.0f;
    sTeresaRailCoinOffset.y = 150.0f;
    sTeresaRailCoinOffset.z = 0.0f;
}

void initTimerClockStatics()
{
    (s32&)sTimerClockNrvWait = (s32)data_003BF7B0;
}

void initTitleSceneStatics()
{
    (s32&)sTitleSceneNrvLoadSaveData = (s32)data_003B2074;
    (s32&)sTitleSceneNrvStreetPassCheck = (s32)data_003B2084;
    (s32&)sTitleSceneNrvStreetPassConfig = (s32)data_003B2094;
    (s32&)sTitleSceneNrvTitleMenu = (s32)data_003B20A4;
    (s32&)sTitleSceneNrvDemoEndClose = (s32)data_003B20B4;
    (s32&)sTitleSceneNrvDemoEndOpen = (s32)data_003B20C4;
    (s32&)sTitleSceneNrvTitleEnd = (s32)data_003B20D4;
    (s32&)sTitleSceneNrvFileSelect = (s32)data_003B20E4;
    (s32&)sTitleSceneNrvTimeOut = (s32)data_003B20F4;
    (s32&)sTitleSceneNrvFileSelectBack = (s32)data_003B2104;
    (s32&)sTitleSceneNrvTimeOutEnd = (s32)data_003B2114;
    (s32&)sTitleSceneNrvEnd = (s32)data_003B2124;
}

void initTitleMenuStatics()
{
    (s32&)sTitleMenuNrvWaitLoad = (s32)data_003B84D8;
    (s32&)sTitleMenuNrvAppearStart = (s32)data_003B84E8;
    (s32&)sTitleMenuNrvWait = (s32)data_003B84F8;
    (s32&)sTitleMenuNrvDecide = (s32)data_003B8508;
    (s32&)sTitleMenuNrvDecideEnd = (s32)data_003B8518;
    (s32&)sTitleMenuNrvEnd = (s32)data_003B8528;
    (s32&)sTitleMenuNrvStart = (s32)data_003B8538;
    (s32&)sTitleMenuNrvBegin = (s32)data_003B8548;
}

void initTrampolineStatics()
{
    (s32&)sTrampolineNrvWait = (s32)data_003BF858;
    (s32&)sTrampolineNrvReaction = (s32)data_003BF868;
    (s32&)sTrampolineNrvUnused = (s32)data_003BF878;
}

void initUpperBlockStatics()
{
    (s32&)sUpperBlockNrvWait = (s32)data_003BF994;
    (s32&)sUpperBlockNrvReaction = (s32)data_003BF9A4;
}

void initWanwanRootStatics()
{
    (s32&)sWanwanRootNrvWait = (s32)data_003C0ED8;
    (s32&)sWanwanRootNrvPressDown = (s32)data_003C0EE8;
}

void initWarpPorterStatics()
{
    (s32&)sWarpPorterNrvWait = (s32)data_003BFCEC;
    (s32&)sWarpPorterNrvIn = (s32)data_003BFCFC;
    (s32&)sWarpPorterNrvWarp = (s32)data_003BFD0C;
    (s32&)sWarpPorterNrvArrive = (s32)data_003BFD1C;
    (s32&)sWarpPorterNrvCountDown = (s32)data_003BFD2C;
    (s32&)sWarpPorterNrvReturn = (s32)data_003BFD3C;
    (s32&)sWarpPorterNrvOut = (s32)data_003BFD4C;
    (s32&)sWarpPorterNrvUnused = (s32)data_003BFD5C;
    sWarpPorterBindEndParam.mAnimName = NULL;
    sWarpPorterBindEndParam.mFallAnimName = NULL;
    sWarpPorterBindEndParam.mSwimAnimName = NULL;
    sWarpPorterBindEndParam.mIsUseInput = false;
    sWarpPorterBindEndParam.mIgnoreInputFrame = 0;
    sWarpPorterBindEndParam.mIsValidSideMove = true;
    sWarpPorterBindEndParam.mIsValidTurn = true;
    sWarpPorterBindEndParam.mIsValidBackMove = true;
    sWarpPorterBindEndParam.mGravityAccel = -1.0f;
}

void initWindowSaveStatics()
{
    (s32&)sWindowSaveNrvAppear = (s32)data_003A8DF8;
    (s32&)sWindowSaveNrvWait = (s32)data_003A8E08;
    (s32&)sWindowSaveNrvEnd = (s32)data_003A8E18;
}

void initWooGanSandStatics()
{
    (s32&)sWooGanSandNrvHide = (s32)data_003BCCD0;
    (s32&)sWooGanSandNrvDisappear = (s32)data_003BCCE0;
    (s32&)sWooGanSandNrvWait = (s32)data_003BCCF0;
    (s32&)sWooGanSandNrvMoveStart = (s32)data_003BCD00;
    (s32&)sWooGanSandNrvMoveRestart = (s32)data_003BCD10;
    (s32&)sWooGanSandNrvMove = (s32)data_003BCD20;
    (s32&)sWooGanSandNrvAttackStart = (s32)data_003BCD30;
    (s32&)sWooGanSandNrvAttackWait = (s32)data_003BCD40;
    (s32&)sWooGanSandNrvAttack = (s32)data_003BCD50;
    (s32&)sWooGanSandNrvSink = (s32)data_003BCD60;
    (s32&)sWooGanSandNrvPressDown = (s32)data_003BCD70;
    (s32&)sWooGanSandNrvBlowDown = (s32)data_003BCD80;
    (s32&)sWooGanSandNrvDeath = (s32)data_003BCD90;
}

void initColliderStatics()
{
    sDefaultGroundNormal.x = 0.0f;
    sDefaultGroundNormal.y = 1.0f;
    sDefaultGroundNormal.z = 0.0f;
}

void initDirectoryEntriesStatics()
{
    constructArray((void*)sDirectoryEntries, (void*)&func_002DD2E4, 0x110, 0x200);
    __aeabi_atexit();
}

void initAppletStatics()
{
    sAptParameterEvent = 0;
    sAptMutex = 0;
    sAptNotificationEvent = 0;
    sAptThreadExitEvent = 0;
    sRetryIntervalLow = (s32)((s64)((u64)(u32)0xF4240 * (u32)0xA));
    sRetryIntervalHigh = 0xF4240 * 0 + (s32)(((s64)((u64)(u32)0xF4240 * (u32)0xA)) >> 32);
    sTerminateHandler.mLink.mPrev = NULL;
    sTerminateHandler.mLink.mNext = NULL;
    sTerminateHandler.unk0 = (nn::srv::NotificationHandler*)data_003A20D0;
    sTerminateHandler.mNotificationId = 0;
    sNoHandle = 0;
    sInfiniteTimeoutLow = -1;
    sInfiniteTimeoutHigh = -1;
    sNoWaitLow = 0;
    sNoWaitHigh = 0;
    sAptParameterReceivedEvent.mState = 0;
    sAptNotificationThread.mHandle = 0;
    sAptNotificationThread.mCanFinalize = true;
    data_003E24D0 = 0;
    data_003E24D4 = 0;
}

void initAptSessionStatics()
{
    sAptSession = 0;
}

void initCecSystemSessionStatics()
{
    sCecSystemSession = 0;
}

void initCameraTypeInfo()
{
    sCameraTypeInfo.mParent = &sTransformNodeTypeInfo;
}

void initWindowTypeInfo()
{
    sWindowTypeInfo.mParent = &sPaneTypeInfo;
}

// An object with an empty table and two words that nothing uses.
void func_0038344C()
{
    data_003FA4C0 = (s32)data_003A20F4;
    data_003FA4C4 = 0;
    data_003FA4C8 = 0;
    __aeabi_atexit();
}

void initEndianStatics()
{
    sHostEndian = false ? 0 : 1;
}

// The identity matrices of sead and the constants of its headers.
void initMatrixStatics()
{
    data_004308A0 = 0.0f;
    data_004308A4 = 0.0f;
    data_004308A8 = 0.0f;
    data_004308AC = 0.0f;
    data_004308B0 = 1.0f;
    data_004308B4 = 0.0f;
    data_004308B8 = 0.0f;
    data_004308BC = 1.0f;
    data_00430950 = 0.0f;
    data_00430954 = 0.0f;
    data_00430958 = 0.0f;
    data_0043095C = 0.0f;
    data_00430960 = 0.0f;
    data_00430964 = 0.0f;
    data_00430968 = 0.0f;
    data_0043096C = 0.0f;
    data_00430970 = 0.0f;
    data_00430974 = 1.0f;
    data_00430978 = 0.0f;
    data_0043097C = 0.0f;
    data_00430980 = 0.0f;
    data_00430984 = 1.0f;
    data_00430988 = 0.0f;
    data_0043098C = 0.0f;
    data_00430990 = 0.0f;
    data_00430994 = 1.0f;
    data_00430A58 = 0.0f;
    data_00430A5C = 0.0f;
    data_00430A60 = 0.0f;
    data_00430A64 = 0.0f;
    data_00430A68 = 0.0f;
    data_00430A6C = 0.0f;
    data_00430A70 = 0.0f;
    data_00430A74 = 0.0f;
    data_00430A78 = 0.0f;
    data_00430A7C = 0.0f;
    data_00430A80 = 0.0f;
    data_00430A84 = 0.0f;
    sIdentityMatrix34.m[0][0] = 1.0f;
    sIdentityMatrix34.m[0][1] = 0.0f;
    sIdentityMatrix34.m[0][2] = 0.0f;
    sIdentityMatrix34.m[0][3] = 0.0f;
    sIdentityMatrix34.m[1][0] = 0.0f;
    sIdentityMatrix34.m[1][1] = 1.0f;
    sIdentityMatrix34.m[1][2] = 0.0f;
    sIdentityMatrix34.m[1][3] = 0.0f;
    sIdentityMatrix34.m[2][0] = 0.0f;
    sIdentityMatrix34.m[2][1] = 0.0f;
    sIdentityMatrix34.m[2][2] = 1.0f;
    sIdentityMatrix34.m[2][3] = 0.0f;
    data_00430BB8 = 0.0f;
    data_00430BBC = 0.0f;
    data_00430BC0 = 0.0f;
    data_00430BC4 = 0.0f;
    data_00430BC8 = 0.0f;
    data_00430BCC = 0.0f;
    data_00430BD0 = 0.0f;
    data_00430BD4 = 0.0f;
    data_00430BD8 = 0.0f;
    data_00430BDC = 0.0f;
    data_00430BE0 = 0.0f;
    data_00430BE4 = 0.0f;
    data_00430BE8 = 0.0f;
    data_00430BEC = 0.0f;
    data_00430BF0 = 0.0f;
    data_00430BF4 = 0.0f;
    sIdentityMatrix44.m[0] = 1.0f;
    sIdentityMatrix44.m[1] = 0.0f;
    sIdentityMatrix44.m[2] = 0.0f;
    sIdentityMatrix44.m[3] = 0.0f;
    sIdentityMatrix44.m[4] = 0.0f;
    sIdentityMatrix44.m[5] = 1.0f;
    sIdentityMatrix44.m[6] = 0.0f;
    sIdentityMatrix44.m[7] = 0.0f;
    sIdentityMatrix44.m[8] = 0.0f;
    sIdentityMatrix44.m[9] = 0.0f;
    sIdentityMatrix44.m[10] = 1.0f;
    sIdentityMatrix44.m[11] = 0.0f;
    sIdentityMatrix44.m[12] = 0.0f;
    sIdentityMatrix44.m[13] = 0.0f;
    sIdentityMatrix44.m[14] = 0.0f;
    sIdentityMatrix44.m[15] = 1.0f;
    data_00430860 = 0.0;
    data_00430868 = 0.0;
    data_00430870 = 0.0;
    data_00430878 = 0.0;
    data_00430880 = 1.0;
    data_00430888 = 0.0;
    data_00430890 = 0.0;
    data_00430898 = 1.0;
    data_004308C0 = 0.0f;
    data_004308C4 = 0.0f;
    data_004308C8 = 0.0f;
    data_004308CC = 0.0f;
    data_004308D0 = 0.0f;
    data_004308D4 = 0.0f;
    data_004308D8 = 0.0f;
    data_004308DC = 0.0f;
    data_004308E0 = 0.0;
    data_004308E8 = 0.0;
    data_004308F0 = 0.0;
    data_004308F8 = 0.0;
    data_00430900 = 0.0;
    data_00430908 = 1.0;
    data_00430910 = 0.0f;
    data_00430914 = 0.0f;
    data_00430918 = 0.0f;
    data_0043091C = 0.0f;
    data_00430920 = 0.0;
    data_00430928 = 1.0;
    data_00430930 = 0.0;
    data_00430938 = 0.0;
    data_00430940 = 0.0;
    data_00430948 = 1.0;
    data_00430998 = 0.0f;
    data_0043099C = 0.0f;
    data_004309A0 = 0.0f;
    data_004309A4 = 0.0f;
    data_004309A8 = 0.0f;
    data_004309AC = 0.0f;
    data_004309B0 = 0.0f;
    data_004309B4 = 0.0f;
    data_004309D0 = 0.0;
    data_004309D8 = 0.0;
    data_004309E0 = 0.0;
    data_004309E8 = 0.0;
    data_004309F0 = 0.0;
    data_004309B8 = 0.0f;
    data_004309BC = 0.0f;
    data_004309C0 = 0.0f;
    data_004309C4 = 0.0f;
    data_004309C8 = 0.0f;
    data_004309CC = 0.0f;
    data_004309F8 = 1.0;
    data_00430A00 = 0.0f;
    data_00430A04 = 0.0f;
    data_00430A08 = 0.0f;
    data_00430A0C = 0.0f;
    data_00430A10 = 0.0f;
    data_00430A14 = 0.0f;
    data_00430A18 = 0.0f;
    data_00430A1C = 0.0f;
    data_00430A30 = 0.0;
    data_00430A38 = 0.0;
    data_00430A40 = 0.0;
    data_00430A48 = 1.0;
    data_00430A50 = 0.0;
    data_00430A20 = 0.0f;
    data_00430A24 = 1.875f;
    data_00430A28 = 0.0f;
    data_00430A2C = 0.0f;
    data_00430AB8 = 0.0f;
    data_00430ABC = 0.0f;
    data_00430AC0 = 0.0f;
    data_00430AC4 = 0.0f;
    data_00430AC8 = 0.0f;
    data_00430ACC = 0.0f;
    data_00430AD0 = 0.0f;
    data_00430AD4 = 0.0f;
    data_00430AD8 = 0.0;
    data_00430AE0 = 0.0;
    data_00430AE8 = 0.0;
    data_00430AF0 = 0.0;
    data_00430AF8 = 0.0;
    data_00430B00 = 0.0;
    data_00430B08 = 0.0;
    data_00430B10 = 0.0;
    data_00430B18 = 0.0;
    data_00430B20 = 0.0;
    data_00430B28 = 0.0;
    data_00430B30 = 0.0;
    data_00430B38 = 1.0;
    data_00430B40 = 0.0f;
    data_00430B44 = 0.0f;
    data_00430B48 = 0.0f;
    data_00430B4C = 0.0f;
    data_00430B50 = 0.0f;
    data_00430B54 = 0.0f;
    data_00430B58 = 0.0f;
    data_00430B5C = 0.0f;
    data_00430B70 = 0.0;
    data_00430B78 = 0.0;
    data_00430B80 = 0.0;
    data_00430B88 = 1.0;
    data_00430B90 = 0.0;
    data_00430B98 = 0.0;
    data_00430BA0 = 0.0;
    data_00430BA8 = 0.0;
    data_00430BB0 = 1.0;
    data_00430B60 = 0.0f;
    data_00430B64 = 1.875f;
    data_00430B68 = 0.0f;
    data_00430B6C = 0.0f;
}

void initStreamFormats()
{
    data_003EF1B4 = (s32)data_003DA114;
    new ((void*)&sTextStreamFormat) sead::TextStreamFormat();
    __aeabi_atexit();
}

// The unit vectors, identity matrices and grid positions of sead's headers, and what nw::eft and other files have at the top.
void initVectorStatics()
{
    sSokutenGridPosZero.mX = 0;
    sSokutenGridPosZero.mZ = 0;
    data_003F364C = 1;
    data_003F3650 = 0;
    data_003F3654 = 0;
    data_003F3658 = 1;
    data_003F365C = 1;
    data_003F3660 = 1;
    data_00430634 = 0;
    data_00430638 = 0;
    data_0043063C = 0;
    data_00430604 = 1;
    data_00430608 = 0;
    data_0043060C = 0;
    data_00430610 = 0;
    data_00430614 = 1;
    data_00430618 = 0;
    data_0043061C = 0;
    data_00430620 = 0;
    data_00430624 = 1;
    data_00430628 = 1;
    data_0043062C = 1;
    data_00430630 = 1;
    data_004307F0 = 0;
    data_004307F4 = 0;
    data_004307F8 = 0;
    data_004307FC = 0;
    data_004307B0 = 1;
    data_004307B4 = 0;
    data_004307B8 = 0;
    data_004307BC = 0;
    data_004307C0 = 0;
    data_004307C4 = 1;
    data_004307C8 = 0;
    data_004307CC = 0;
    data_004307D0 = 0;
    data_004307D4 = 0;
    data_004307D8 = 1;
    data_004307DC = 0;
    data_004307A0 = 0;
    data_004307A4 = 0;
    data_004307A8 = 0;
    data_004307AC = 1;
    data_004307E0 = 1;
    data_004307E4 = 1;
    data_004307E8 = 1;
    data_004307EC = 1;
    data_003F3684 = 0;
    data_003F3688 = 0;
    data_003F366C = 1;
    data_003F3670 = 0;
    data_003F3674 = 0;
    data_003F3678 = 1;
    data_003F367C = 1;
    data_003F3680 = 1;
    data_00430670 = 0;
    data_00430674 = 0;
    data_00430678 = 0;
    data_00430640 = 1;
    data_00430644 = 0;
    data_00430648 = 0;
    data_0043064C = 0;
    data_00430650 = 1;
    data_00430654 = 0;
    data_00430658 = 0;
    data_0043065C = 0;
    data_00430660 = 1;
    data_00430664 = 1;
    data_00430668 = 1;
    data_0043066C = 1;
    data_00430850 = 0;
    data_00430854 = 0;
    data_00430858 = 0;
    data_0043085C = 0;
    data_00430810 = 1;
    data_00430814 = 0;
    data_00430818 = 0;
    data_0043081C = 0;
    data_00430820 = 0;
    data_00430824 = 1;
    data_00430828 = 0;
    data_0043082C = 0;
    data_00430830 = 0;
    data_00430834 = 0;
    data_00430838 = 1;
    data_0043083C = 0;
    data_00430800 = 0;
    data_00430804 = 0;
    data_00430808 = 0;
    data_0043080C = 1;
    data_00430840 = 1;
    data_00430844 = 1;
    data_00430848 = 1;
    data_0043084C = 1;
    sead::Vector2f::zero.x = 0.0f;
    sead::Vector2f::zero.y = 0.0f;
    sead::Vector2f::ex.x = 1.0f;
    sead::Vector2f::ex.y = 0.0f;
    sead::Vector2f::ey.x = 0.0f;
    sead::Vector2f::ey.y = 1.0f;
    sead::Vector2f::ones.x = 1.0f;
    sead::Vector2f::ones.y = 1.0f;
    ((sead::Vector3f&)sead::Vector3f::zero).x = 0.0f;
    ((sead::Vector3f&)sead::Vector3f::zero).y = 0.0f;
    ((sead::Vector3f&)sead::Vector3f::zero).z = 0.0f;
    sead::Vector3f::ex.x = 1.0f;
    sead::Vector3f::ex.y = 0.0f;
    sead::Vector3f::ex.z = 0.0f;
    sead::Vector3f::ey.x = 0.0f;
    (f32&)data_004305D8 = 1.0f;
    data_004305DC = 0.0f;
    sead::Vector3f::ez.x = 0.0f;
    sead::Vector3f::ez.y = 0.0f;
    sead::Vector3f::ez.z = 1.0f;
    sead::Vector3f::ones.x = 1.0f;
    sead::Vector3f::ones.y = 1.0f;
    sead::Vector3f::ones.z = 1.0f;
    sDefaultUvSource.x = 0.0f;
    sDefaultUvSource.y = 0.0f;
    sDefaultUvSource.z = 0.0f;
    sDefaultUvSource.w = 0.0f;
    sUnitX.x = 1.0f;
    sUnitX.y = 0.0f;
    sUnitX.z = 0.0f;
    sUnitX.w = 0.0f;
    sUnitY.x = 0.0f;
    sUnitY.y = 1.0f;
    sUnitY.z = 0.0f;
    sUnitY.w = 0.0f;
    sUnitZ.x = 0.0f;
    sUnitZ.y = 0.0f;
    sUnitZ.z = 1.0f;
    sUnitZ.w = 0.0f;
    sUnitW.x = 0.0f;
    sUnitW.y = 0.0f;
    sUnitW.z = 0.0f;
    sUnitW.w = 1.0f;
    sDefaultUvSize.x = 1.0f;
    sDefaultUvSize.y = 1.0f;
    sDefaultUvSize.z = 1.0f;
    sDefaultUvSize.w = 1.0f;
    data_00430540 = 0.0;
    data_00430548 = 0.0;
    data_00430510 = 1.0;
    data_00430518 = 0.0;
    data_00430520 = 0.0;
    data_00430528 = 1.0;
    data_00430530 = 1.0;
    data_00430538 = 1.0;
    data_004305B0 = 0.0;
    data_004305B8 = 0.0;
    data_004305C0 = 0.0;
    data_00430550 = 1.0;
    data_00430558 = 0.0;
    data_00430560 = 0.0;
    data_00430568 = 0.0;
    data_00430570 = 1.0;
    data_00430578 = 0.0;
    data_00430590 = 1.0;
    data_00430580 = 0.0f;
    data_00430584 = 0.0f;
    data_00430588 = 0.0f;
    data_0043058C = 0.0f;
    data_00430598 = 1.0;
    data_004305A0 = 1.0;
    data_004305A8 = 1.0;
    data_00430720 = 0.0;
    data_00430728 = 0.0;
    data_00430730 = 0.0;
    data_00430738 = 0.0;
    data_004306A0 = 1.0;
    data_004306A8 = 0.0;
    data_004306B0 = 0.0;
    data_004306B8 = 0.0;
    data_004306C0 = 0.0;
    data_004306C8 = 1.0;
    data_004306D0 = 0.0;
    data_004306D8 = 0.0;
    data_004306E0 = 0.0;
    data_004306E8 = 0.0;
    data_004306F0 = 1.0;
    data_004306F8 = 0.0;
    data_00430680 = 0.0;
    data_00430688 = 0.0;
    data_00430690 = 0.0;
    data_00430698 = 1.0;
    data_00430700 = 1.0;
    data_00430708 = 1.0;
    data_00430710 = 1.0;
    data_00430718 = 1.0;
}

void initDspInterfaceStatics()
{
    sDspInterface.mInterruptEvent = 0;
    sDspInterface.mSemaphoreEvent = 0;
    sDspInterface.mLock.mLock = 0;
    sDspInterface.mLock.mOwner = 0;
    sDspInterface.mLock.mLockCount = -1;
    sDspInterface.mIsInitialized = false;
    __aeabi_atexit();
}

// The priorities of the threads that load and save, counted from the main thread's: every file that includes them has its own copy.
void initializeStaticThreadPriorities()
{
    s32 mainPriority = sMainThreadPriority;
    sFrameworkThreadPriority = mainPriority;
    sFileLoaderThreadPriority = mainPriority + 1;
    data_003E23D0 = mainPriority - 1;
    data_003E23D8 = mainPriority + 1;
    data_003E23DC = mainPriority + 2;
    data_003E23E0 = mainPriority + 2;
    sSaveDataThreadPriority = mainPriority + 3;
}

void initBombHeiTailStatics()
{
    (s32&)sBombHeiTailNrvLaunchFall = (s32)data_003BA7B8;
    (s32&)sBombHeiTailNrvRailFall = (s32)data_003BA7C8;
    (s32&)sBombHeiTailNrvFall = (s32)data_003BA7D8;
    (s32&)sBombHeiTailNrvLand = (s32)data_003BA7E8;
    (s32&)sBombHeiTailNrvExplosion = (s32)data_003BA7F8;
    (s32&)sBombHeiTailNrvFireBallHit = (s32)data_003BA808;
    (s32&)sBombHeiTailNrvBlowDown = (s32)data_003BA818;
    (s32&)sBombHeiTailNrvReaction = (s32)data_003BA828;
    (s32&)sBombHeiTailNrvWait = (s32)data_003BA838;
    sBombHeiTailCoinOffset.x = 0.0f;
    sBombHeiTailCoinOffset.y = 150.0f;
    sBombHeiTailCoinOffset.z = 0.0f;
}

void initCandlestandStatics()
{
    (s32&)sCandlestandNrvOff = (s32)data_003BD35C;
    (s32&)sCandlestandNrvBurn = (s32)data_003BD36C;
}

void initChangeCoverStatics()
{
    (s32&)sChangeCoverNrvAppear = (s32)data_003B79BC;
    (s32&)sChangeCoverNrvEnd = (s32)data_003B79CC;
    (s32&)sChangeCoverNrvWait = (s32)data_003B79DC;
}

void initCoinChargerStatics()
{
    (s32&)sCoinChargerNrvWait = (s32)data_003B1280;
    (s32&)sCoinChargerNrvStart = (s32)data_003B1290;
    (s32&)sCoinChargerNrvAdd = (s32)data_003B12A0;
    (s32&)sCoinChargerNrvEnd = (s32)data_003B12B0;
}

void initCoinCollectStatics()
{
    (s32&)sCoinCollectNrvWait = (s32)data_003B133C;
    (s32&)sCoinCollectNrvMove = (s32)data_003B134C;
    (s32&)sCoinCollectNrvStop = (s32)data_003B135C;
    (s32&)sCoinCollectNrvThrow = (s32)data_003B136C;
    (s32&)sCoinCollectNrvAppearFromEnemy = (s32)data_003B137C;
    (s32&)sCoinCollectNrvBound = (s32)data_003B138C;
}

void initCountUpCoinStatics()
{
    (s32&)sCountUpCoinNrvDelay = (s32)data_003B13A8;
    (s32&)sCountUpCoinNrvAppear = (s32)data_003B13B8;
    (s32&)sCountUpCoinNrvCountUp = (s32)data_003B13C8;
}

void initGameCountUpStatics()
{
    (s32&)sGameCountUpNrvAppear = (s32)data_003B79F4;
}

void initCounterCoinStatics()
{
    (s32&)sCounterCoinNrvAppear = (s32)data_003B7A28;
    (s32&)sCounterCoinNrvWait = (s32)data_003B7A38;
    (s32&)sCounterCoinNrvFlash = (s32)data_003B7A48;
    (s32&)sCounterCoinNrvEnd = (s32)data_003B7A58;
}

void initCourseClearStatics()
{
    (s32&)sCourseClearNrvAppear = (s32)data_003B7C34;
    (s32&)sCourseClearNrvWait = (s32)data_003B7C44;
}

void initDemoStarterStatics()
{
    (s32&)sDemoStarterNrvStart = (s32)data_003BA4EC;
    (s32&)sDemoStarterNrvPlay = (s32)data_003BA4FC;
    (s32&)sDemoStarterNrvWipe = (s32)data_003BA50C;
    (s32&)sDemoStarterNrvEnd = (s32)data_003BA51C;
}

void initDossunTraceStatics()
{
    (s32&)sDossunTraceNrvAppear = (s32)data_003C07FC;
}

void initGhostPlayerStatics()
{
    (s32&)sGhostPlayerNrvAppear = (s32)data_003B120C;
    (s32&)sGhostPlayerNrvBegin = (s32)data_003B121C;
    (s32&)sGhostPlayerNrvDisappear = (s32)data_003B122C;
    (s32&)sGhostPlayerNrvWait = (s32)data_003B123C;
    (s32&)sGhostPlayerNrvNrv5 = (s32)data_003B124C;
}

void initGuideView3DStatics()
{
    (s32&)sGuideView3DNrvInvalid = (s32)data_003B23C4;
    (s32&)sGuideView3DNrvHide = (s32)data_003B23D4;
    (s32&)sGuideView3DNrvAppear = (s32)data_003B23E4;
    (s32&)sGuideView3DNrvWait = (s32)data_003B23F4;
    (s32&)sGuideView3DNrvEnd = (s32)data_003B2404;
}

void initKinokoOneUpStatics()
{
    (s32&)sKinokoOneUpNrvWait = (s32)data_003B6E5C;
    (s32&)sKinokoOneUpNrvWaitFreeze = (s32)data_003B6E6C;
    (s32&)sKinokoOneUpNrvLand = (s32)data_003B6E7C;
    (s32&)sKinokoOneUpNrvAppearOnSpot = (s32)data_003B6E8C;
    (s32&)sKinokoOneUpNrvPopUpAbove = (s32)data_003B6E9C;
    (s32&)sKinokoOneUpNrvPopUpFront = (s32)data_003B6EAC;
    (s32&)sKinokoOneUpNrvPopUpStop = (s32)data_003B6EBC;
    (s32&)sKinokoOneUpNrvMove = (s32)data_003B6ECC;
}

void initKinokoSuperStatics()
{
    (s32&)sKinokoSuperNrvWait = (s32)data_003B6FE0;
    (s32&)sKinokoSuperNrvLand = (s32)data_003B6FF0;
    (s32&)sKinokoSuperNrvAppearOnSpot = (s32)data_003B7000;
    (s32&)sKinokoSuperNrvPopUpAbove = (s32)data_003B7010;
    (s32&)sKinokoSuperNrvPopUpFront = (s32)data_003B7020;
    (s32&)sKinokoSuperNrvPopUpStop = (s32)data_003B7030;
    (s32&)sKinokoSuperNrvTakeOut = (s32)data_003B7040;
    (s32&)sKinokoSuperNrvMove = (s32)data_003B7050;
}

void initBarrelStatics()
{
    new ((void*)&sBarrelNerveActionCollector) alNerveFunction::NerveActionCollector();
    new ((void*)&sBarrelNrvWait) al::NerveAction();
    (s32&)sBarrelNrvWait = (s32)data_003C2A64;
    new ((void*)&sBarrelNrvFallFirst) al::NerveAction();
    (s32&)sBarrelNrvFallFirst = (s32)data_003C2A78;
    new ((void*)&sBarrelNrvFall) al::NerveAction();
    (s32&)sBarrelNrvFall = (s32)data_003C2A8C;
    new ((void*)&sBarrelNrvMove) al::NerveAction();
    (s32&)sBarrelNrvMove = (s32)data_003C2AA0;
    sBarrelHoldRotateDegree.x = -20.0f;
    sBarrelHoldRotateDegree.y = 90.0f;
    sBarrelHoldRotateDegree.z = 0.0f;
}

void initKoopaPillarStatics()
{
    (s32&)sKoopaPillarNrvWait = (s32)data_003BE524;
    (s32&)sKoopaPillarNrvBreak = (s32)data_003BE534;
    (s32&)sKoopaPillarNrvEnd = (s32)data_003BE544;
}

void initKoopaSwitchStatics()
{
    (s32&)sKoopaSwitchNrvWait = (s32)data_003BE588;
    (s32&)sKoopaSwitchNrvPress = (s32)data_003BE598;
    (s32&)sKoopaSwitchNrvPressHipDrop = (s32)data_003BE5A8;
    (s32&)sKoopaSwitchNrvTurn = (s32)data_003BE5B8;
    (s32&)sKoopaSwitchNrvEnd = (s32)data_003BE5C8;
}

void initKuriboTowerStatics()
{
    (s32&)sKuriboTailSearchNrvUnused = (s32)data_003BBDA4;
    data_0042F934 = 0.0f;
    data_0042F938 = 0.0f;
    data_0042F93C = 0.0f;
}

void initMarinePlantStatics()
{
    (s32&)sMarinePlantNrvWait = (s32)data_003BE860;
    (s32&)sMarinePlantNrvReaction = (s32)data_003BE870;
    data_0042FD70 = 0.0f;
    data_0042FD74 = 150.0f;
    data_0042FD78 = 0.0f;
}

void initNeedleBlockStatics()
{
    (s32&)sNeedleBlockNrvWait = (s32)data_003BE8C8;
    (s32&)sNeedleBlockNrvMove = (s32)data_003BE8D8;
    (s32&)sNeedleBlockNrvStop = (s32)data_003BE8E8;
}

void initNeedleFloorStatics()
{
    (s32&)sNeedleFloorNrvStop = (s32)data_003BE92C;
    (s32&)sNeedleFloorNrvDelay = (s32)data_003BE93C;
    (s32&)sNeedleFloorNrvWait = (s32)data_003BE94C;
    (s32&)sNeedleFloorNrvSign = (s32)data_003BE95C;
    (s32&)sNeedleFloorNrvAttack = (s32)data_003BE96C;
    (s32&)sNeedleFloorNrvEnd = (s32)data_003BE97C;
}
