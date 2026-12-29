#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class BombHeiNrvLand;
class ChorobonNrvWait;
class ChoropuNrvFall;
class ChoropuNrvLand;
class ChoropuNrvTurn;
class EnemyStateBlowDownParam;
class EnemyStatePressDownParam;
class KuriboNrvFall;
namespace NrvTogezo { class TogezoNrvSearch; }
namespace NrvTogezo { class TogezoNrvTurn; }
class PicketNrvPush;
class PicketNrvPushInvincible;
class PunpunNrvDemo;
class PunpunNrvDemoAppear;
class SokutenNrvJump;
class SokutenNrvLand;
class SokutenNrvStop;
class TentenNrvTurn;
class TentenNrvWait;
class TeresaNrvAppear;
class TeresaNrvAttackSuccess;
class TeresaNrvAttackTail;
class WalkerStateChaseParam;
class WalkerStateFindParam;
class WalkerStateWanderParam;
class WooGanNrvMoveSign;
class WooGanNrvSurfaced;
class WoodBoxNrvBreak;
class WoodBoxNrvWait;
namespace alNerveFunction { class NerveActionCollector; }
namespace nngx { class ContextState; }
namespace nngx { class TextureImage; }

namespace nngx { void updateState(nngx::ContextState* context, s32 mask); } // 00377FC8
namespace nngx { void updateFragmentOperationMode(); } // 0037B810
namespace nngx { void updateDrawState(nngx::ContextState* context, s32 mask); } // 0037B8C8
namespace nngx { void setTextureImageInfo(s32 width, s32 height, s32 format, s32 type, s32 levelNum, s32 size, nngx::TextureImage* image); } // 0037F0D8
void initBubbleStatics(); // 0037F5D8
void initBunbunStatics(); // 0037F660
void initBurnerStatics(); // 0037F6E8
void initDossunStatics(); // 0037F770
void initGororiStatics(); // 0037F7F8
void initHoppunStatics(); // 0037F874
void initKameckStatics(); // 0037F980
void initKillerStatics(); // 0037FA8C
void initKuriboStatics(); // 0037FB24
void initPicketStatics(); // 0037FCA8
void initPunpunStatics(); // 0037FCE0
void initTentenStatics(); // 0037FD28
void initTeresaStatics(); // 0037FD90
void initTogezoStatics(); // 0037FEB8
void initUtsuboStatics(); // 00380038
void initWanwanStatics(); // 00380130
void initWooGanStatics(); // 003801B8
void initFsStatics(); // 00380230
void initBombHeiStatics(); // 0038030C
void initChoropuStatics(); // 00380510
void initCoinBoxStatics(); // 003805A8
void initCoinRedStatics(); // 0038062C
void initGuide3DStatics(); // 00380674
void initKabeheiStatics(); // 003806BC
void initKinopioStatics(); // 00380764
void initMeragonStatics(); // 0038080C
void initNutLiftStatics(); // 003808D4
void initPeraObjStatics(); // 003808FC
void initRailDotStatics(); // 00380934
void initSeagullStatics(); // 0038094C
void initSokutenStatics(); // 00380964
void initTriliftStatics(); // 003809DC
void initWoodBoxStatics(); // 00380A20
void initCecAllocatorStatics(); // 00380A48
void initCecSessionStatics(); // 00380A60
void initApplicationIconStatics(); // 00380A74
void initDspStatics(); // 00380AC0
void initErrStatics(); // 00380AF8
void initFogTypeInfo(); // 00380B5C
void initHidDevicesStatics(); // 00380B74
void initMicSharedMemoryStatics(); // 00380BD0
void initSndWakeUpEventStatics(); // 00380C0C
void initSrvStatics(); // 00380C20
void initChorobonStatics(); // 00380CC4
void initCoinRingStatics(); // 00380CFC
void initFireBallStatics(); // 00380D64
void initGarigariStatics(); // 00380D7C
void initGoalDoorStatics(); // 00380DD4
void initBalloonMiiIconStatics(); // 00380E1C
void initCountUpCoinThreeStatics(); // 00380E44
void initNokonokoStatics(); // 00380EB4
void initPatanBoxStatics(); // 00380F4C
void initPoleGoalStatics(); // 00380F94
void initPukupukuStatics(); // 0038103C
void initRailLineStatics(); // 003810A4
void initApplicationQuitStatics(); // 00381110

extern s32 sNextProgramId;
extern s32 sLastHasGeometryShader;
extern s32 sShaderSetupRegisters[24];
extern s32 sVertexShaderConstRegisters[6];
extern s32 sGeometryShaderConstRegisters[6];
extern s32 sFragmentRegisters[157];
extern PunpunNrvDemoAppear sPunpunNrvDemoAppear;
extern PunpunNrvDemo sPunpunNrvDemo;
extern BombHeiNrvLand sBombHeiNrvLand;
extern ChorobonNrvWait sChorobonNrvWait;
extern ChoropuNrvTurn sChoropuNrvTurn;
extern ChoropuNrvFall sChoropuNrvFall;
extern ChoropuNrvLand sChoropuNrvLand;
extern KuriboNrvFall sKuriboNrvFall;
extern SokutenNrvJump sSokutenNrvJump;
extern SokutenNrvLand sSokutenNrvLand;
extern SokutenNrvStop sSokutenNrvStop;
extern TeresaNrvAppear sTeresaNrvAppear;
extern TeresaNrvAttackSuccess sTeresaNrvAttackSuccess;
extern TeresaNrvAttackTail sTeresaNrvAttackTail;
extern NrvTogezo::TogezoNrvTurn sTogezoNrvTurn;
extern NrvTogezo::TogezoNrvSearch sTogezoNrvSearch;
extern WooGanNrvMoveSign sWooGanNrvMoveSign;
extern WooGanNrvSurfaced sWooGanNrvSurfaced;
extern PicketNrvPush sPicketNrvPush;
extern PicketNrvPushInvincible sPicketNrvPushInvincible;
extern WoodBoxNrvWait sWoodBoxNrvWait;
extern WoodBoxNrvBreak sWoodBoxNrvBreak;
extern TentenNrvWait sTentenNrvWait;
extern TentenNrvTurn sTentenNrvTurn;
extern s32 sRegisterAddresses[189];
extern s32 data_004212E8;
extern sead::Vector3f sBombHeiCoinOffset;
extern EnemyStateBlowDownParam sKillerBlowDownParam;
extern EnemyStatePressDownParam sKillerHipDropDownParam;
extern WalkerStateFindParam sKuriboWalkerStateFindParam;
extern WalkerStateChaseParam sKuriboWalkerStateChaseParam;
extern WalkerStateWanderParam sKuriboWalkerStateWanderParam;
extern sead::Vector3f sTeresaTailCoinOffset;
extern alNerveFunction::NerveActionCollector sTriliftNerveActionCollector;
