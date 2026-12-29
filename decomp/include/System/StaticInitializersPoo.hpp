#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class BirdNrvFlyStart;
class BirdNrvFlyWait;
class BugNrvFind;
class BugNrvMoveEnd;
class BugNrvMoveFar;
class BugNrvMoveNear;
class BugNrvTurn;
class CoinNrvAppear;
class DokanNrvAppear;
class DokanNrvIn;
class DokanNrvMoveToExit;
class DokanNrvOut;
class DokanNrvReady;
class EnemyStateBlowDownParam;
class GessoNrvAttackHitCeiling;
class GessoNrvAttackSign;
class GessoNrvChase;
class GessoNrvReaction;
class GessoNrvWait;
class GrassNrvFireReaction;
class GrassNrvReaction;
class IndyNrvPanicEnd;
class IndyNrvTurn;
class IndyNrvWait;
class KaronNrvAttackHit;
class KaronNrvReaction;
class KaronNrvSearch;
class PlayerBindEndParam;
class PooNrvAppear;
class PooNrvAppearFirst;
class PooNrvDisappear;
class PooNrvHide;
class PooNrvPressDown;
class PooNrvThrowWait;
class PooNrvWaitFirst;
struct S_0038E55C;
struct S_0038F020;
class WalkerStateChaseParam;
class WalkerStateParam;
class WalkerStateWanderParam;
namespace nngx { class BufferState; }
namespace nngx { class ContextState; }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x8 bytes, as far as is known
struct S_0038E55C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0038F020
{
    s32 unk0; // 0
};

void func_0038D7D4(); // 0038D7D4
void initParticleMaterialActivatorTypeInfo(); // 0038D840
void initTransformAnimInterpolatorTypeInfo(); // 0038D858
void initPerspectiveProjectionUpdaterTypeInfo(); // 0038D870
void initDriverCommandLockStatics(); // 0038D888
void initBugStatics(); // 0038D8D0
void initPooStatics(); // 0038D978
void initBirdStatics(); // 0038DAA8
void initCoinStatics(); // 0038DAF0
void initIndyStatics(); // 0038DB38
void initPoleStatics(); // 0038DBF0
void initRopeStatics(); // 0038DCCC
void initDokanStatics(); // 0038DEE0
void initGessoStatics(); // 0038DFA0
void initGrassStatics(); // 0038E050
void initKaronStatics(); // 0038E0A8
void initLuigiStatics(); // 0038E25C
void initPeachStatics(); // 0038E2E4
void initPlantStatics(); // 0038E34C
void initTreeAStatics(); // 0038E3A4
namespace nngx { void flushDrawCmdlist(); } // 0038E3FC
namespace nngx { void addBlockImageCopyRequest(u32 dstAddress, u32 srcAddress, s32 size, s32 srcInterval, s32 srcWidth, s32 dstInterval, s32 dstWidth); } // 0038E438
namespace nngx { void updateDirtyStates(); } // 0038E4CC
namespace nngx { u32* drawVertices(s32 num, s32 indexSize, s32 first, bool isUseIndex); } // 0038E55C
void glEnable(s32 capability); // 0038EA58
void glCompressedTexImage2D(s32 target, s32 level, s32 internalFormat, s32 width, s32 height, s32 border, s32 imageSize, void* data); // 0038EE68
void glDeleteBuffers(s32 num, s32* buffers); // 0038F020
void glDepthFunc(s32 func); // 0038F230
void glDrawArrays(s32 mode, s32 first, s32 count); // 0038F390
void glFrontFace(s32 mode); // 0038F7C4
void glGenBuffers(s32 num, s32* buffers); // 0038F888

extern u8 data_003C0000[];
extern u32* sCommandBufferEnd;
extern nngx::ContextState* sContextState;
extern s32 sDepthTestRegister;
extern nngx::BufferState* sBufferState;
extern s32 sNextBufferId;
extern nw::ut::internal::RuntimeTypeInfo sAnimInterpolatorTypeInfo;
extern nw::ut::internal::RuntimeTypeInfo sTransformAnimInterpolatorTypeInfo;
extern BugNrvTurn sBugNrvTurn;
extern BugNrvFind sBugNrvFind;
extern BugNrvMoveFar sBugNrvMoveFar;
extern BugNrvMoveNear sBugNrvMoveNear;
extern BugNrvMoveEnd sBugNrvMoveEnd;
extern GessoNrvWait sGessoNrvWait;
extern GessoNrvChase sGessoNrvChase;
extern GessoNrvAttackSign sGessoNrvAttackSign;
extern GessoNrvAttackHitCeiling sGessoNrvAttackHitCeiling;
extern GessoNrvReaction sGessoNrvReaction;
extern IndyNrvWait sIndyNrvWait;
extern IndyNrvTurn sIndyNrvTurn;
extern IndyNrvPanicEnd sIndyNrvPanicEnd;
extern KaronNrvSearch sKaronNrvSearch;
extern KaronNrvAttackHit sKaronNrvAttackHit;
extern KaronNrvReaction sKaronNrvReaction;
extern PooNrvWaitFirst sPooNrvWaitFirst;
extern PooNrvAppearFirst sPooNrvAppearFirst;
extern PooNrvHide sPooNrvHide;
extern PooNrvAppear sPooNrvAppear;
extern PooNrvThrowWait sPooNrvThrowWait;
extern PooNrvDisappear sPooNrvDisappear;
extern PooNrvPressDown sPooNrvPressDown;
extern BirdNrvFlyStart sBirdNrvFlyStart;
extern BirdNrvFlyWait sBirdNrvFlyWait;
extern CoinNrvAppear sCoinNrvAppear;
extern DokanNrvReady sDokanNrvReady;
extern DokanNrvIn sDokanNrvIn;
extern DokanNrvMoveToExit sDokanNrvMoveToExit;
extern DokanNrvOut sDokanNrvOut;
extern DokanNrvAppear sDokanNrvAppear;
extern GrassNrvReaction sGrassNrvReaction;
extern GrassNrvFireReaction sGrassNrvFireReaction;
extern EnemyStateBlowDownParam sGessoBlowDownParam;
extern sead::Vector3f sKaronCoinOffset;
extern WalkerStateParam sKaronWalkerParam;
extern WalkerStateWanderParam sKaronWanderParam;
extern WalkerStateChaseParam sKaronChaseParam;
extern sead::Vector3f sPooThrowOffset;
extern sead::Vector3f sPooSpannerThrowVelocity;
extern sead::Vector3f sPooCoinThrowVelocity;
extern sead::Vector3f sPooBombHeiThrowVelocity;
extern PlayerBindEndParam sDokanBindEndParam;
